import random
import struct
import unittest

import blob_audio
import blob_data
import blob_gfx
import blob_images
import blob_index
import blob_lzari
import blobs


def command(word0, word1):
    return struct.pack(">II", word0, word1)


def claimed(kind, data, args=None, start=0x1000):
    return blobs.verify((kind, start, data, args))[1]


class LzariTests(unittest.TestCase):
    def test_streams_round_trip(self):
        noise = random.Random(1)
        samples = [
            b"A",
            b" " * 500,
            b"battle tank " * 400,
            bytes(noise.randrange(256) for _ in range(9000)),
            bytes(noise.randrange(4) for _ in range(40000)),
        ]
        for plain in samples:
            packed = blob_lzari.encode(plain)
            self.assertEqual(blob_lzari.decode(packed), plain)
            self.assertEqual(claimed("lzari", packed), [[0x1000, 0x1000 + len(packed)]])

    def test_a_changed_byte_stops_the_run(self):
        packed = blob_lzari.encode(b"battle tank " * 40)
        with self.assertRaises(ValueError):
            claimed("lzari", packed + b"\0")


class DisplayListTests(unittest.TestCase):
    def block(self, junk=bytes(8)):
        vertex = struct.pack(">hhhHhh4B", 1, -2, 3, 0, 4, -5, 6, 7, 8, 9)
        listing = command(0x04000000 | (1 << 10) | 15, 24) + command(0xBF000000, 0) + command(0xB8000000, 0)
        return listing + vertex + junk

    def test_geometry_round_trips_and_leaves_unaddressed_bytes_out(self):
        self.assertEqual(claimed("display_list", self.block()), [[0x1000, 0x1028]])
        self.assertEqual(claimed("display_list", self.block(b"leftover")), [[0x1000, 0x1028]])

    def test_texture_takes_its_format_from_the_render_tile(self):
        listing = b"".join([
            command(0xFD100000, 48), command(0xF5100000, 0x07000000), command(0xF3000000, 0x07003000),
            command(0xF5400000, 0), command(0xB8000000, 0),
        ])
        data = listing.ljust(48, b"\0") + bytes(range(8))
        commands, regions = blob_gfx.decode_block(data)
        self.assertEqual(commands[-1][0], "end")
        self.assertEqual(regions[0][1], (2, 0))
        self.assertEqual(claimed("material", data), [[0x1000, 0x1028], [0x1030, 0x1038]])

    def test_tile_states_after_the_end_and_the_palette_record_are_written(self):
        listing = b"".join([
            command(0xFD100000, 48), command(0xF0000000, 0x0703C000), command(0xB8000000, 0),
            command(0xF5400000, 0x00100000), command(0xF2000000, 0x000FC0FC),
        ])
        data = listing.ljust(48, b"\0") + bytes(range(32)) + struct.pack(">II", 0, 16)
        self.assertEqual(claimed("material", data), [[0x1000, 0x1028], [0x1030, 0x1058]])
        self.assertEqual(claimed("material", data[:-1] + b"\x11"), [[0x1000, 0x1028], [0x1030, 0x1050]])

    def test_a_chain_of_blocks_is_written_whole(self):
        chain = self.block(b"") * 2
        self.assertEqual(claimed("chain", chain), [[0x1000, 0x1000 + len(chain)]])
        with self.assertRaises(ValueError):
            claimed("chain", chain + bytes(8))

    def test_a_copy_across_two_blocks_decodes_as_they_do(self):
        block = self.block(b"")
        copy = (block * 2)[16:-8]
        blocks = [("material", 0x100, block, None), ("material", 0x100 + len(block), block, None)]
        jobs = blobs.remnant_jobs(copy, [[0, len(copy), 0x110]], blocks)
        self.assertEqual(blobs.verify(jobs[0])[1], [[0, len(copy)]])
        with self.assertRaises(ValueError):
            blobs.verify(("remnant", 0, bytes([copy[0] ^ 1]) + copy[1:], jobs[0][3]))
        with self.assertRaises(ValueError):
            blobs.remnant_jobs(copy, [[0, len(copy), 0x900]], blocks)

    def test_unknown_opcodes_reserved_bits_and_missing_end_are_refused(self):
        for data in (command(0x99000000, 0), command(0xB8000000, 1), command(0xBF000000, 0)):
            with self.assertRaises(ValueError):
                claimed("display_list", data)

    def test_viewports_round_trip(self):
        self.assertEqual(claimed("viewport", struct.pack(">8h", 640, 480, 511, 0, 640, 480, 511, 0)),
                         [[0x1000, 0x1010]])


class ImageTests(unittest.TestCase):
    def test_every_texel_format_round_trips(self):
        data = bytes(range(64))
        for texel in blob_gfx.TEXELS:
            self.assertEqual(blob_gfx.encode_texels(blob_gfx.decode_texels(data, texel), texel), data)

    def test_images_containers_and_fonts(self):
        palette = bytes(range(32))
        image = palette + bytes([0x12, 0x34])
        self.assertEqual(claimed("image", image + b"\x55" * 30, blob_images.CI4), [[0x1000, 0x1040]])
        container = struct.pack(">III", 2, 12, 12 + len(image)) + image + image
        whole = [[0x1000, 0x1000 + len(container)]]
        self.assertEqual(claimed("container", container, ([blob_images.CI4] * 2,)), whole)
        short = struct.pack(">III", 2, 8, 8 + len(image)) + image + image
        self.assertEqual(claimed("container", short, ([blob_images.CI4] * 2, 4)), whole)
        with self.assertRaises(ValueError):
            claimed("container", short, ([blob_images.CI4] * 2,))
        sheet = 0xA0
        font = struct.pack(">6i", 1, 2, 0, 4, 2, sheet) + bytes(128) + bytes(4) + bytes(sheet - 0x9C) + bytes(range(8))
        fonts = struct.pack(">II", 1, 8) + font
        self.assertEqual(claimed("font", fonts), [[0x1000, 0x10A4], [0x10A8, 0x1000 + len(fonts)]])


class IndexTests(unittest.TestCase):
    FILES = blob_index.Files(0xCE, (164,))

    def words(self, start=0xF00):
        """A cut off page, a page whose last list runs into the next one, and that page."""
        entries = [blob_index.Entry(8, b"A\0", 0, self.FILES)]
        rest = blob_index.PAGE - 6
        filler = []
        while rest > 40:
            filler.append(blob_index.Entry(0 if not filler else 2, b"B\0" * 8, 5, self.FILES))
            rest -= len(blob_index.encode_entry(filler[-1]))
        filler.append(blob_index.Entry(2, b"C\0", 0, blob_index.Files(0xDE, tuple([40000, 1]))))
        filler.append(blob_index.Entry(2, b"D\0", 0, blob_index.Files(0xDF, tuple(range(60)))))
        last = [blob_index.Entry(0, bytes(7) + b"\1", 2, self.FILES)]
        return start, self.FILES, [(None, entries), (87, filler), (88, last)]

    def test_file_lists_round_trip_in_every_code(self):
        noise = random.Random(2)
        for lead in range(blob_index.CODED, blob_index.CODED_END):
            for size in (2, 3, 4, 5, 9, 40):
                files = blob_index.Files(lead, tuple(noise.randrange(1 << noise.randrange(1, 12)) for _ in range(size)))
                stored = blob_index.encode_files(files)
                self.assertEqual(blob_index.decode_files(stored, 0), (files, len(stored)))
        for lead, size in ((0xC8, 1), (0xD2, 2), (0xD3, 3), (0xD3, 4), (0xCF, 5), (0xCF, 20)):
            files = blob_index.Files(lead, tuple(noise.randrange(16) for _ in range(size)))
            stored = blob_index.encode_files(files)
            self.assertEqual(blob_index.decode_files(stored, 0), (files, len(stored)))

    def test_known_file_lists(self):
        self.assertEqual(blob_index.encode_files(blob_index.Files(0xCE, (0b10101010,))), bytes([0xCE, 0x55, 0]))
        self.assertEqual(blob_index.encode_files(blob_index.Files(0xA0, (0, 1))), bytes([0xA0, 0b00100000]))
        for stored in (bytes([0x90, 0]), bytes([0xCE, 0x55, 1]), bytes([0xA0, *b"\xFF" * 8])):
            with self.assertRaises(ValueError):
                blob_index.decode_files(stored, 0)

    def test_words_run_over_a_page_and_the_header_counts_them(self):
        words = self.words()
        data = blob_index.encode_words(words)[0][1]
        self.assertEqual(len(data), 0x100 + 2 * blob_index.PAGE)
        self.assertGreater(struct.unpack_from("<H", data, 0x100 + blob_index.PAGE + 4)[0], 2)
        self.assertEqual(blob_index.decode_words(data, 0xF00), words)
        self.assertEqual(claimed("index_words", data, 0xF00), [[0x1000, 0x1000 + len(data)]])
        wrong = bytearray(data)
        wrong[0x100 + blob_index.PAGE + 4] += 1
        with self.assertRaises(ValueError):
            claimed("index_words", bytes(wrong), 0xF00)

    def test_values_documents_and_names_round_trip(self):
        values = ((2 * blob_index.PAGE, 2, 1, *([0] * 1021)), [[(0, b"a\0\0\0"), (2, b"b\0")]])
        data = blob_index.encode_values(values)[0][1]
        self.assertEqual(blob_index.decode_values(data), values)
        self.assertEqual(claimed("index_values", data), [[0x1000, 0x3000]])
        documents = [[(0, b"a\0\0\0", (6, (1, 2))), (2, b"b\0\0\0", (0x80000001, (3, 4)))], []]
        data = blob_index.encode_documents(documents)[0][1]
        self.assertEqual(blob_index.decode_documents(data), documents)
        self.assertEqual(claimed("index_documents", data), [[0x1000, 0x3000]])
        names = (64, [(0x4000, "A.TXT\0"), (0x5000, "B.TXT\0")])
        data = blob_index.encode_names(names)[0][1]
        self.assertEqual(blob_index.decode_names(data), names)
        self.assertEqual(claimed("index_names", data), [[0x1000, 0x1040]])

    def test_broken_index_pages_are_refused(self):
        for kind, data in (
            ("index_values", bytes(blob_index.PAGE)),
            ("index_values", bytes(100)),
            ("index_documents", struct.pack("<2H", 4, 2).ljust(blob_index.PAGE, b"\xFF")),
            ("index_names", struct.pack("<HI", 4, 5) + b"a\0\0\0"),
        ):
            with self.assertRaises(ValueError):
                claimed(kind, data)


class AudioTests(unittest.TestCase):
    BOOK = (2, 1, *([0] * 16))

    def test_frames_round_trip_through_saturation(self):
        frame = bytes([0x20]) + bytes(range(8))
        self.assertEqual(claimed("vadpcm", frame * 2, self.BOOK), [[0x1000, 0x1012]])
        loud = (2, 1, *([0] * 8), *([32767] * 8))
        clipping = bytes([0xC0]) + b"\x77" * 8
        self.assertEqual(claimed("vadpcm", clipping * 2, loud), [[0x1000, 0x1012]])
        headers, samples = blob_audio.decode_wave(clipping, loud)
        self.assertGreater(max(samples), 32767)
        with self.assertRaises(ValueError):
            blob_audio.encode_wave(headers, [samples[0] + 1, *samples[1:]], loud)

    def test_bank_round_trips(self):
        records = {
            0: ("file", [0x4231, 1, 8]),
            8: ("bank", [1, 0, 0, 22050, 0, 24]),
            24: ("instrument", [127, 64, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 200, 0]),
        }
        data = bytearray(40)
        for at, part in blob_audio.encode_bank(records):
            data[at:at + len(part)] = part
        self.assertEqual(blob_audio.decode_bank(bytes(data)), records)


class DataTests(unittest.TestCase):
    def test_midi_keeps_running_status(self):
        track = bytes([0, 0x90, 60, 100, 0x81, 0, 60, 0, 0, 0xFF, 0x2F, 0])
        song = struct.pack(">4sIHHH4sI", b"MThd", 6, 0, 1, 96, b"MTrk", len(track)) + track
        self.assertEqual(claimed("midi", song), [[0x1000, 0x1000 + len(song)]])

    def test_demo_keeps_a_signalling_nan(self):
        floats = struct.pack(">12f", *range(12))[:-4] + bytes.fromhex("7f8b9df2")
        demo = struct.pack(">6i", 1, 0, 0, 1, 0, 0) + floats + struct.pack(">hBBii", 1, 3, 2, -4, 5)
        self.assertEqual(claimed("demo", demo), [[0x1000, 0x1000 + len(demo)]])
        self.assertEqual(blob_data.decode_demo(demo)[1][0][-1], blob_data.NaN(0x7F8B9DF2))

    def test_text_and_fill(self):
        self.assertEqual(claimed("text", b"hello\0\0\0"), [[0x1000, 0x1008]])
        self.assertEqual(claimed("fill", b"\xFF" * 20), [[0x1000, 0x1014]])
        with self.assertRaises(ValueError):
            claimed("fill", b"\xFF\0")


class TableTests(unittest.TestCase):
    def document(self, lzari):
        table = {key: [] for key in blobs.KEYS}
        table["lzari"] = lzari
        return {"schema": blobs.SCHEMA, "us": table}

    def test_the_old_schema_overlaps_and_unknown_keys_are_refused(self):
        self.assertEqual(blobs.read_table(self.document([[0, 8]]), 64)["lzari"], [[0, 8]])
        for document in (
            {"schema": 1, "lzari": {"us": [[0, 8]]}},
            self.document([[0, 8], [4, 12]]),
            {**self.document([]), "extra": 1},
        ):
            with self.assertRaises(ValueError):
                blobs.read_table(document, 64)

    def test_only_short_aligned_zero_runs_are_padding(self):
        rom = bytes(8) + b"\1" * 8 + bytes(40)
        spans = [("image", [[0, 4], [8, 12], [16, 20], [40, 44], [48, 52]])]
        self.assertEqual(blobs.padding(rom, spans), ("padding", [[4, 8], [44, 48]]))

    def test_overlapping_results_are_refused_and_neighbours_join(self):
        rows = blobs.entries([("image", [[0, 8]]), ("image", [[8, 12]]), ("fill", [[12, 16]])])
        self.assertEqual([(r["start"], r["end"], r["kind"]) for r in rows], [(0, 12, "image"), (12, 16, "fill")])
        with self.assertRaises(ValueError):
            blobs.entries([("image", [[0, 8]]), ("fill", [[4, 16]])])


if __name__ == "__main__":
    unittest.main()

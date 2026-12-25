import random
import unittest

import blob_lzari
import blobs


class BlobTests(unittest.TestCase):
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
            self.assertEqual(blobs.verify((0x100, packed))["end"], 0x100 + len(packed))
            self.assertIs(blobs.verify((0x100, packed))["exact"], True)

    def test_a_changed_byte_stops_the_run(self):
        packed = blob_lzari.encode(b"battle tank " * 40)
        with self.assertRaises(ValueError):
            blobs.verify((0, packed + b"\0"))

    def test_overlapping_spans_are_refused(self):
        with self.assertRaises(ValueError):
            blobs.read_spans({"schema": 1, "lzari": {"us": [[0, 8], [4, 12]]}}, 64)


if __name__ == "__main__":
    unittest.main()

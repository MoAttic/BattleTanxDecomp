"""The document search index of a development PC that the cartridge image was mastered over.

No game code reads it. It has four parts, each made of 4 KB pages filled up with 0xFF:

- Words: sorted keys, UTF-16 words and then 8 byte numbers, each with a field number and the files that hold it.
  A key gives the bytes it shares with the key before and its own. The first entry of a page shares none. A list of
  files that does not fit its page runs on after the header of the next one.
- Values: sorted property values, coded the same way with halfword lengths.
- Documents: the name of each file and its properties, one word for each bit set in a mask.
- Names: the last name of each document page and the offset of that page.

A file list holds gaps less one. It is either of fixed width or in a variable code with a parameter. The encoder
works out the page headers, the runs over a page end and the fill from the entries.
"""
import struct
from dataclasses import dataclass

PAGE = 0x1000
FILL = b"\xff"
WORD_HEADER = "<IH"
# The first entry offset counts from its own halfword.
OFFSET_BASE = 4
FIXED, CODED, LEAD_END = 0xC0, 0xA0, 0xE0
CODED_END = CODED + 8
MOST_ONES = 24


@dataclass(frozen=True)
class Files:
    """A file list: its lead byte, which names the code, and its numbers."""
    lead: int
    numbers: tuple


@dataclass(frozen=True)
class Entry:
    shared: int
    own: bytes
    field: int
    files: Files


class Reader:
    def __init__(self, data, at):
        self.data, self.at = data, 8 * at

    def bits(self, count):
        value = 0
        for _ in range(count):
            value = (value << 1) | ((self.data[self.at >> 3] >> (7 - (self.at & 7))) & 1)
            self.at += 1
        return value

    def ones(self):
        count = 0
        while self.bits(1):
            count += 1
            if count > MOST_ONES:
                raise ValueError("file list code runs on")
        return count

    def count(self, k):
        ones = self.ones()
        return (((1 << ones) - 1) << k) + self.bits(ones + k)

    def number(self, k):
        ones = self.ones()
        return self.bits(k) if not ones else (1 << (k + ones - 1)) + self.bits(k + ones - 1)

    def end(self):
        if self.bits(-self.at % 8):
            raise ValueError("file list padding is not zero")
        return self.at >> 3


def _bits(value, width):
    if not 0 <= value < 1 << width:
        raise ValueError("file number does not fit its width")
    return f"{value:0{width}b}" if width else ""


def _count(value, k):
    ones = ((value >> k) + 1).bit_length() - 1
    return "1" * ones + "0" + _bits(value - (((1 << ones) - 1) << k), ones + k)


def _number(value, k):
    if value < 1 << k:
        return "0" + _bits(value, k)
    ones = value.bit_length() - k
    return "1" * ones + "0" + _bits(value - (1 << (k + ones - 1)), k + ones - 1)


def decode_files(data, at):
    """(file list, the offset after it)."""
    lead, reader = data[at], Reader(data, at + 1)
    if CODED <= lead < CODED_END:
        count = reader.count(0) + 2
        numbers = [reader.number(lead - CODED) for _ in range(count)]
    elif FIXED <= lead < LEAD_END:
        width = (lead - FIXED) // 2 + 1
        count = reader.count(1) + 3 if lead & 1 else reader.bits(1) + 1
        numbers = [reader.bits(width) for _ in range(count)]
    else:
        raise ValueError(f"unknown file list code 0x{lead:02X}")
    return Files(lead, tuple(numbers)), reader.end()


def encode_files(files):
    lead, numbers = files.lead, files.numbers
    if CODED <= lead < CODED_END:
        text = _count(len(numbers) - 2, 0) + "".join(_number(n, lead - CODED) for n in numbers)
    else:
        width = (lead - FIXED) // 2 + 1
        text = _count(len(numbers) - 3, 1) if lead & 1 else _bits(len(numbers) - 1, 1)
        text += "".join(_bits(n, width) for n in numbers)
    text += "0" * (-len(text) % 8)
    return bytes([lead]) + int(text, 2).to_bytes(len(text) // 8, "big")


def decode_entry(data, at):
    if data[at] & 0x80:
        shared, size, at = (data[at] >> 4) & 7, data[at] & 15, at + 1
    else:
        shared, size, at = data[at], data[at + 1], at + 2
    own, field = data[at:at + size], data[at + size]
    files, after = decode_files(data, at + size + 1)
    return Entry(shared, own, field, files), after


def encode_entry(entry):
    shared, size = entry.shared, len(entry.own)
    head = bytes([0x80 | (shared << 4) | size]) if shared < 8 and size < 16 else bytes([shared, size])
    return head + entry.own + bytes([entry.field]) + encode_files(entry.files)


def _filled(data, at):
    return not data[at:].strip(FILL)


def decode_words(data, start):
    """(place of the first byte in its page, the file list cut off before it, [(page number, entries)]).

    `data` begins inside a page whose header is lost, right at a file list, and ends with a page.
    """
    if (start + len(data)) % PAGE:
        raise ValueError("word pages do not end with a page")
    head = struct.calcsize(WORD_HEADER)
    bodies, numbers, firsts = [data[:PAGE - start]], [None], [None]
    for at in range(PAGE - start, len(data), PAGE):
        number, first = struct.unpack_from(WORD_HEADER, data, at)
        bodies.append(data[at + head:at + PAGE])
        numbers.append(number)
        firsts.append(first - (head - OFFSET_BASE))
    lost, at = decode_files(bodies[0], 0)
    pages = []
    for index, body in enumerate(bodies):
        entries = []
        following = bodies[index + 1] if index + 1 < len(bodies) else b""
        if index and at != firsts[index]:
            raise ValueError("a word page does not start its entries where its header says")
        while at < len(body) and not _filled(body, at):
            entry, at = decode_entry(body + following, at)
            if index and not entries and entry.shared:
                raise ValueError("the first word of a page shares bytes with another page")
            entries.append(entry)
        at = max(0, at - len(body))
        pages.append((numbers[index], entries))
    if at:
        raise ValueError("a word entry runs past the last page")
    return start, lost, pages


def encode_words(words):
    start, lost, pages = words
    head = struct.calcsize(WORD_HEADER)
    out, over = bytearray(), encode_files(lost)
    for index, (number, entries) in enumerate(pages):
        room = PAGE - head if index else PAGE - start
        if index:
            out += struct.pack(WORD_HEADER, number, len(over) + head - OFFSET_BASE)
        body = over + b"".join(encode_entry(entry) for entry in entries)
        out += body[:room].ljust(room, FILL)
        over = body[room:]
    return [(0, bytes(out))]


def _keys(data, at, each):
    """The (shared, own, extra) entries of a page from `at` up to its fill. `each` reads what follows a key."""
    entries, key = [], b""
    while not _filled(data, at):
        shared, size = struct.unpack_from("<2H", data, at)
        at += 4 + size
        if shared > len(key) or at > len(data):
            raise ValueError("an index key is broken")
        own = data[at - size:at]
        key = key[:shared] + own
        extra, at = each(data, at)
        entries.append((shared, own, extra))
    return entries


def _pages(data):
    if len(data) % PAGE:
        raise ValueError("index pages are cut short")
    return [data[at:at + PAGE] for at in range(0, len(data), PAGE)]


def _join(pages):
    if any(len(page) > PAGE for page in pages):
        raise ValueError("index page is too long")
    return [(0, b"".join(page.ljust(PAGE, FILL) for page in pages))]


def decode_values(data):
    """(directory words, pages of (shared, own) values)."""
    first, *rest = _pages(data)
    directory = struct.unpack(f"<{PAGE // 4}I", first)
    if directory[0] % PAGE or directory[1] * PAGE != len(data):
        raise ValueError("the directory does not describe its value pages")
    return directory, [[(shared, own) for shared, own, _ in _keys(page, 0, lambda _, at: (None, at))] for page in rest]


def encode_values(values):
    directory, pages = values
    return _join([struct.pack(f"<{len(directory)}I", *directory),
                  *(b"".join(struct.pack("<2H", shared, len(own)) + own for shared, own in page) for page in pages)])


def _properties(data, at):
    mask = struct.unpack_from("<I", data, at)[0]
    count = mask.bit_count()
    return (mask, struct.unpack_from(f"<{count}I", data, at + 4)), at + 4 + 4 * count


def decode_documents(data):
    """Pages of (shared, own, (property mask, one word per property))."""
    return [_keys(page, 0, _properties) for page in _pages(data)]


def encode_documents(pages):
    return _join([b"".join(struct.pack("<2H", shared, len(own)) + own
                           + struct.pack(f"<{1 + len(words)}I", mask, *words)
                           for shared, own, (mask, words) in page) for page in pages])


def decode_names(data):
    """(size, [(page offset, name)]) of the names up to the fill."""
    names, at = [], 0
    while not _filled(data, at):
        size, offset = struct.unpack_from("<HI", data, at)
        at += 6 + size
        name = data[at - size:at].decode("utf-16-le")
        if at > len(data) or offset % PAGE or not name.endswith("\0") or not name[:-1].isprintable():
            raise ValueError("a document page name is broken")
        names.append((offset, name))
    return len(data), names


def encode_names(value):
    size, names = value
    out = b""
    for offset, name in names:
        text = name.encode("utf-16-le")
        out += struct.pack("<HI", len(text), offset) + text
    return [(0, out.ljust(size, FILL))]

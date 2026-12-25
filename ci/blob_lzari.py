"""LZARI (LZSS with adaptive arithmetic coding) as the cartridge stores its packed assets.

`decode` mirrors arithDecompressBlock: a big-endian length, then the bit stream. `encode` is the classic LZARI
encoder (binary tree match finder, 4096 byte window filled with spaces, matches of 3 to 60 bytes). A packed asset
counts as decoded only when `encode(decode(x)) == x`.
"""

N = 4096
F = 60
THRESHOLD = 2
Q1 = 1 << 15
Q2, Q3, Q4 = 2 * Q1, 3 * Q1, 4 * Q1
MAX_CUM = Q1 - 1
N_CHAR = 256 - THRESHOLD + F
NIL = N


class _Model:
    def __init__(self):
        self.char_to_sym = [0] * N_CHAR
        self.sym_to_char = [0] * (N_CHAR + 1)
        self.sym_freq = [1] * (N_CHAR + 1)
        self.sym_freq[0] = 0
        self.sym_cum = [N_CHAR - i for i in range(N_CHAR + 1)]
        for sym in range(1, N_CHAR + 1):
            self.char_to_sym[sym - 1] = sym
            self.sym_to_char[sym] = sym - 1
        self.position_cum = [0] * (N + 1)
        for i in range(N, 0, -1):
            self.position_cum[i - 1] = self.position_cum[i] + 10000 // (i + 200)

    def update(self, sym):
        freq, cum = self.sym_freq, self.sym_cum
        if cum[0] >= MAX_CUM:
            total = 0
            for i in range(N_CHAR, 0, -1):
                cum[i] = total
                freq[i] = (freq[i] + 1) >> 1
                total += freq[i]
            cum[0] = total
        i = sym
        while freq[i] == freq[i - 1]:
            i -= 1
        if i < sym:
            a, b = self.sym_to_char[i], self.sym_to_char[sym]
            self.sym_to_char[i], self.sym_to_char[sym] = b, a
            self.char_to_sym[a], self.char_to_sym[b] = sym, i
        freq[i] += 1
        cum[:i] = [c + 1 for c in cum[:i]]


def decode(data):
    """The plain bytes of one packed stream. Raises ValueError on a stream that cannot be one."""
    if len(data) < 5:
        raise ValueError("stream too short")
    size = int.from_bytes(data[:4], "big")
    if not 0 < size <= 0x400000:
        raise ValueError(f"implausible plain size {size}")
    model = _Model()
    cum, position_cum = model.sym_cum, model.position_cum
    pos, limit = 32, 8 * len(data)

    def bit():
        nonlocal pos
        value = (data[pos >> 3] >> (7 - (pos & 7))) & 1 if pos < limit else 0
        pos += 1
        if pos > limit + 64:
            raise ValueError("stream ran out")
        return value

    low, high, value = 0, Q4, 0
    for _ in range(17):
        value = 2 * value + bit()

    def narrow():
        nonlocal low, high, value
        while True:
            if low >= Q2:
                value -= Q2
                low -= Q2
                high -= Q2
            elif low >= Q1 and high <= Q3:
                value -= Q1
                low -= Q1
                high -= Q1
            elif high > Q2:
                return
            low += low
            high += high
            value = 2 * value + bit()

    def search(table, x, top):
        i, j = 1, top
        while i < j:
            k = (i + j) // 2
            if table[k] > x:
                i = k + 1
            else:
                j = k
        return i

    out = bytearray()
    window = bytearray(b" " * N)
    r = N - F
    while len(out) < size:
        span = high - low
        sym = search(cum, ((value - low + 1) * cum[0] - 1) // span, N_CHAR)
        high = low + (span * cum[sym - 1]) // cum[0]
        low += (span * cum[sym]) // cum[0]
        narrow()
        char = model.sym_to_char[sym]
        model.update(sym)
        if char < 256:
            out.append(char)
            window[r] = char
            r = (r + 1) & (N - 1)
            continue
        span = high - low
        x = ((value - low + 1) * position_cum[0] - 1) // span
        position = search(position_cum, x, N) - 1
        high = low + (span * position_cum[position]) // position_cum[0]
        low += (span * position_cum[position + 1]) // position_cum[0]
        narrow()
        start = (r - position - 1) & (N - 1)
        for k in range(char - 255 + THRESHOLD):
            c = window[(start + k) & (N - 1)]
            out.append(c)
            window[r] = c
            r = (r + 1) & (N - 1)
    if len(out) != size:
        raise ValueError("last match overruns the plain size")
    return bytes(out)


class _Writer:
    def __init__(self, model):
        self.model = model
        self.out = bytearray()
        self.byte = 0
        self.mask = 128
        self.low = 0
        self.high = Q4
        self.shifts = 0

    def put(self, bit):
        if bit:
            self.byte |= self.mask
        self.mask >>= 1
        if not self.mask:
            self.out.append(self.byte)
            self.byte, self.mask = 0, 128

    def emit(self, bit):
        self.put(bit)
        while self.shifts:
            self.put(not bit)
            self.shifts -= 1

    def narrow(self):
        low, high = self.low, self.high
        while True:
            if high <= Q2:
                self.emit(0)
            elif low >= Q2:
                self.emit(1)
                low -= Q2
                high -= Q2
            elif low >= Q1 and high <= Q3:
                self.shifts += 1
                low -= Q1
                high -= Q1
            else:
                break
            low += low
            high += high
        self.low, self.high = low, high

    def char(self, ch):
        model = self.model
        sym = model.char_to_sym[ch]
        cum = model.sym_cum
        span = self.high - self.low
        self.high = self.low + (span * cum[sym - 1]) // cum[0]
        self.low += (span * cum[sym]) // cum[0]
        self.narrow()
        model.update(sym)

    def position(self, position):
        cum = self.model.position_cum
        span = self.high - self.low
        self.high = self.low + (span * cum[position]) // cum[0]
        self.low += (span * cum[position + 1]) // cum[0]
        self.narrow()

    def finish(self):
        self.shifts += 1
        self.emit(0 if self.low < Q1 else 1)
        for _ in range(7):
            self.put(0)


class _Tree:
    """The LZARI match finder: one binary search tree of window strings per first byte."""

    def __init__(self):
        self.text = bytearray(N + F - 1)
        self.lson = [NIL] * (N + 1)
        self.rson = [NIL] * (N + 257)
        self.dad = [NIL] * (N + 1)
        self.match_position = 0
        self.match_length = 0

    def insert(self, r):
        text, lson, rson, dad = self.text, self.lson, self.rson, self.dad
        key = bytes(text[r:r + F])
        cmp = 1
        p = N + 1 + key[0]
        rson[r] = lson[r] = NIL
        best = 0
        best_position = self.match_position
        while True:
            side = rson if cmp >= 0 else lson
            if side[p] == NIL:
                side[p] = r
                dad[r] = p
                self.match_length, self.match_position = best, best_position
                return
            p = side[p]
            other = text[p:p + F]
            i = 1
            while i < F and key[i] == other[i]:
                i += 1
            if i < F:
                cmp = key[i] - other[i]
            else:
                cmp = 0
            if i > THRESHOLD:
                if i > best:
                    best_position = (r - p) & (N - 1)
                    best = i
                    if best >= F:
                        break
                elif i == best:
                    distance = (r - p) & (N - 1)
                    if distance < best_position:
                        best_position = distance
        self.match_length, self.match_position = best, best_position
        dad[r] = dad[p]
        lson[r] = lson[p]
        rson[r] = rson[p]
        dad[lson[p]] = r
        dad[rson[p]] = r
        if rson[dad[p]] == p:
            rson[dad[p]] = r
        else:
            lson[dad[p]] = r
        dad[p] = NIL

    def delete(self, p):
        lson, rson, dad = self.lson, self.rson, self.dad
        if dad[p] == NIL:
            return
        if rson[p] == NIL:
            q = lson[p]
        elif lson[p] == NIL:
            q = rson[p]
        else:
            q = lson[p]
            if rson[q] != NIL:
                while rson[q] != NIL:
                    q = rson[q]
                rson[dad[q]] = lson[q]
                dad[lson[q]] = dad[q]
                lson[q] = lson[p]
                dad[lson[p]] = q
            rson[q] = rson[p]
            dad[rson[p]] = q
        dad[q] = dad[p]
        if rson[dad[p]] == p:
            rson[dad[p]] = q
        else:
            lson[dad[p]] = q
        dad[p] = NIL


def encode(plain):
    """The packed stream of `plain`."""
    if not plain:
        raise ValueError("nothing to encode")
    writer = _Writer(_Model())
    tree = _Tree()
    text = tree.text
    s, r = 0, N - F
    text[:r] = b" " * r
    length = min(F, len(plain))
    text[r:r + length] = plain[:length]
    read = length
    for i in range(1, F + 1):
        tree.insert(r - i)
    tree.insert(r)
    while length > 0:
        match = min(tree.match_length, length)
        if match <= THRESHOLD:
            match = 1
            writer.char(text[r])
        else:
            writer.char(255 - THRESHOLD + match)
            writer.position(tree.match_position - 1)
        i = 0
        while i < match and read < len(plain):
            tree.delete(s)
            c = plain[read]
            read += 1
            text[s] = c
            if s < F - 1:
                text[s + N] = c
            s = (s + 1) & (N - 1)
            r = (r + 1) & (N - 1)
            tree.insert(r)
            i += 1
        while i < match:
            tree.delete(s)
            s = (s + 1) & (N - 1)
            r = (r + 1) & (N - 1)
            length -= 1
            if length:
                tree.insert(r)
            i += 1
    writer.finish()
    return len(plain).to_bytes(4, "big") + bytes(writer.out)

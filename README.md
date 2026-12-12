# Data Compressing Tool

A small Huffman compression tool written in C. It takes any file, compresses
it into a `.huf` archive, and can restore the original file later without
losing a single byte.

## Build

```bash
make          # build the compressor
make clean    # remove build files and old logs/output
```

The executable ends up at `build/compressor`.

## Usage

```bash
# compress
./build/compressor compress notes.txt notes.huf

# decompress
./build/compressor decompress notes.huf notes.txt
```

That's it. The restored file is identical to the original.

## How it works

### Compressing

1. **Count the bytes.** The tool reads the whole file and counts how often each
   of the 256 possible byte values appears.
2. **Build a priority queue.** Those bytes go into a queue ordered by how often
   they occur, rarest first.
3. **Build the Huffman tree.** The two least frequent items are merged into a
   small tree, then put back into the queue. This repeats until one tree is
   left. Frequent bytes end up near the top with short codes; rare bytes end up
   deeper with long codes.
4. **Write the tree as TLV.** The tree is saved as a series of tag-length-value
   records, so the decompressor can rebuild the exact same tree.
5. **Encode the data.** Every input byte is replaced by its Huffman code, and
   those bits are packed into bytes.
6. **Write the archive.** The file gets a small header (magic, version, original
   size, tree size, payload size), then the tree, then the packed data.

### Decompressing

1. Read the archive header and check it.
2. Parse the TLV records and rebuild the Huffman tree.
3. Read the packed bits one at a time: `0` goes left, `1` goes right.
4. Whenever a leaf is reached, output that byte and start again from the root.
5. Stop after the original file size is reached, then write the restored file.

In short: compress counts bytes, builds a frequency-ordered tree, writes that
tree plus the bit-packed data; decompress rebuilds the tree from the TLV and
walks it bit by bit to get the original bytes back.

## Requirements

- A C compiler (GCC or Clang)
- `make`
# Huffman Compression (C++)

A lossless file compressor and decompressor based on Huffman coding.

## How it works
1. Count how many times each of the 256 byte values occurs in the input file.
2. Build the Huffman tree: repeatedly merge the two least frequent nodes (nodes are kept in an array sorted by frequency).
3. Walk the tree recursively to get a prefix code for every byte (left = 0, right = 1).
4. Write the frequency table (256 integers) and then the encoded data as a bit stream, using the bit-level classes `ofbit` and `ifbit` from `iofbit.h`.
5. To decompress, read the table, rebuild the same tree and decode the bit stream by walking the tree until a leaf is reached.

The program also prints the compression ratio and the code of every symbol.

## Files
| File | Purpose |
|------|---------|
| `t36hufp.cpp` | entry point: compresses a file, prints the ratio, decompresses it back |
| `huf.h` | `huf` struct: frequency counting, tree building, `Compress`, `Decompress` |
| `iofbit.h` | bit-level output (`ofbit`) and input (`ifbit`) on top of `std::fstream` |
| `a.txt` | small sample input |

## Run
Build as a Visual Studio C++ console project. The input and output file names are set at the top of `main` in `t36hufp.cpp`; put the input file next to the executable (or in the project's working directory). The default run compresses `a.txt` to `Orwell.huf` and restores it to `orwell.res`.

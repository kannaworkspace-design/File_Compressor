# Huffman File Compressor

A file compressor built from scratch in C++ that compresses text using Huffman Coding and decompresses it back to the original without losing a single character.

This is a pure C++ project — no frameworks, no libraries, just core algorithm and file I/O.

---

## What makes this interesting

Huffman Coding is a greedy algorithm that assigns shorter binary codes to characters that appear more frequently and longer codes to characters that appear less — so the overall encoded output takes fewer bits than the original text.

The program counts character frequencies, builds an optimal prefix tree using a min heap where the two lowest frequency nodes are merged repeatedly until one tree remains, traverses the tree to generate unique binary codes for each character, then writes actual bits to a binary file — not text, real binary.

The compressed file also stores header metadata containing the frequency table so the tree can be perfectly rebuilt during decompression without any extra input from the user.

Time complexity of building the tree is O(N log K) where N is the length of the input and K is the number of unique characters.

---

## Features

- Compresses any text input and saves it as compressed.bin
- Shows the Huffman code generated for each character
- Shows original size vs compressed file size on disk
- Option to view raw bytes inside the compressed binary file
- Decompresses compressed.bin back to decompressed.txt perfectly
- Lossless — recovered text is always identical to the original input

---

## Tech

C++, File I/O, Bit Manipulation, Min Heap, Binary Tree

---

## How to run

```bash
g++ huffman.cpp -o huffman
./huffman
```
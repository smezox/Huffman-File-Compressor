# Huffman File Compressor

A lossless file compression and decompression application implemented in C using Huffman Coding.

## Features
- Calculates byte frequencies using a 256-entry frequency table.
- Uses a Binary Min Heap to construct the Huffman Tree.
- Applies a greedy algorithm to generate variable-length prefix codes.
- Compresses files into a custom `.huf` format.
- Decompresses files to recover the original data.
- Provides a browser-based interface through a local HTTP server.

## Technologies Used
- C
- HTML
- CSS
- JavaScript
- GCC compiler
- Windows Winsock

## Data Structures and Algorithms
- Binary Tree
- Binary Min Heap
- Greedy Algorithm
- Recursion
- Bit Manipulation

## How to Run
1. Clone or download this repository.
2. Run `build_windows.bat`.
3. Run `run_windows.bat`.
4. Open `http://localhost:8080` in your browser.

## Project Structure
```text
backend/
frontend/
data/
build/
build_windows.bat
run_windows.bat
README.md
REPORT.md
SYLLABUS_MAPPING.md
```

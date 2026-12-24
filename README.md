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

## Main DSA concepts
- Frequency array — counts all 256 possible byte values.
- Min Heap — repeatedly selects the two lowest-frequency nodes.
- Greedy algorithm — combines the two smallest nodes at every step.
- Binary Tree — represents the final Huffman code structure.
- Recursion — generates codes and supports tree traversal.
- Bit manipulation — packs binary codes into output bytes.
- File I/O — reads and writes real binary files.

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

## Demo workflow
1. Choose a large `.txt`, `.csv`, `.c`, `.cpp`, `.html`, `.json`, or other byte-based file.
2. Click **Compress File**.
3. Read the live algorithm trace below the result.
4. Inspect the frequency table, merge sequence, tree, codes, and encoded bits.
5. Download the `.huf` file.
6. Upload it in **Decompress**.
7. The original filename and extension are restored from the HUF2 header.

## Recommended demonstration
Use `data/sample/cinema_large_sample.txt` included with this project. It is a large, highly compressible text file and is suitable for demonstrating the DSA process.

## Important note about already-compressed formats
The program operates on bytes, so it can technically process arbitrary files. However, JPEG, PNG, MP3, MP4, FLAC, ZIP and similar formats are already compressed and generally will not become smaller with a second Huffman pass. The project is intended primarily to demonstrate lossless Huffman compression on data with exploitable frequency redundancy.

## Limitations
- Educational HTTP server; not production-grade.
- Maximum upload size is 32 MB.
- HUF2 stores a 256-entry frequency table, so tiny files can grow.
- Huffman is not always the best compressor for every data type.
- No authentication, encryption, multithreaded server, or streaming upload.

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

## Syllabus mapping

This project is designed as a practical application of the course topics shown in the supplied Advanced Data Structures and Algorithms syllabus:

| Unit | Course topic | Project implementation |
|---|---|---|
| Unit 1 | Binary trees | Huffman binary tree, internal/leaf nodes, recursive traversal |
| Unit 2 | Binary Heap | Min Heap, heap insertion, minimum extraction and priority selection |
| Unit 4 | Greedy technique | Repeatedly combine the two least-frequent nodes |
| Unit 4 | Algorithmic efficiency | Big-O analysis and compression-ratio experiments |

Huffman coding itself is a classical application; the project does not claim it as a newly invented algorithm. The academic contribution is the explicit implementation and visualization of these syllabus concepts in a complete C-based application.

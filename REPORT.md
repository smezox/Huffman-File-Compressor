# HUFFMAN COMPRESSION LAB
## A DSA-Based Lossless File Compression and Decompression System

**Mini Project Report — Advanced Data Structures and Algorithms**

---

## Abstract

Huffman Compression Lab is a practical lossless file compression and decompression system implemented in C with a browser-based interface. The project demonstrates how classical data structures and algorithms can be integrated into a real file-processing application. The compressor reads an input file as bytes, calculates the frequency of each byte value, inserts the occurring symbols into a Min Heap, and repeatedly combines the two least-frequent nodes using the greedy Huffman strategy. The resulting Binary Tree is traversed to generate prefix-free variable-length codes. These codes are then packed at the bit level and stored in a custom `.huf` file together with the information required for exact reconstruction.

The project goes beyond simply performing compression. The web interface exposes the actual algorithmic process to the user: frequency analysis, Min Heap/greedy merge sequence, Huffman tree visualization, generated codes, encoded bit preview, compression statistics, and asymptotic complexity. The decompressor rebuilds the same tree from the stored frequency table and recovers the original bytes without loss. In a demonstration using a 90,927-byte cinema text file, the generated HUF2 file was 52,908 bytes, giving 41.81% space saving. The restored file was verified byte-for-byte against the original.

---

## 1. Introduction

Data compression is the process of representing information using fewer bits while preserving the required information. Compression is useful because storage devices, networks, and data-processing systems all benefit when redundant information is represented more efficiently. Compression methods are broadly classified as lossy and lossless. Lossy methods sacrifice some information to achieve higher reduction, whereas lossless methods allow the original data to be reconstructed exactly.

Huffman coding is a classical lossless compression technique based on variable-length prefix codes. The central observation is that symbols that occur frequently can be represented using shorter codes, while less frequent symbols can use longer codes. The code structure is produced by repeatedly joining the two least-frequent nodes, making Huffman coding a standard example of a greedy algorithm.

This project implements Huffman coding from the underlying data-structure level instead of hiding the algorithm behind a library. A frequency array represents the input statistics, a Min Heap implements the priority queue required by the greedy procedure, and a Binary Tree represents the final prefix-code structure. Recursive traversal generates the codes, while bit manipulation packs the resulting 0/1 stream into bytes.

The system also includes a small C HTTP server and a web frontend. The frontend is not the compression engine; it is an interface for interacting with the C implementation and visualizing the DSA operations.

---

## 2. Problem Statement

A user needs a simple application that can reduce the size of suitable files using a lossless compression algorithm and later restore the original data exactly. A basic command-line implementation can demonstrate the algorithm, but it does not make the intermediate DSA operations visible to a learner.

The problem addressed by this project is therefore twofold:

1. Implement a complete Huffman-based lossless compression and decompression pipeline in C.
2. Make the internal DSA process observable through a user-friendly interface, including frequency analysis, greedy Min Heap merges, Huffman tree construction, codes, and encoded bits.

The implementation should also preserve the original filename in the compressed representation so that decompression can restore the appropriate file extension.

---

## 3. Objectives

1. Calculate byte frequencies from a real input file.
2. Implement a Min Heap for efficient selection of the two smallest frequencies.
3. Construct the Huffman Binary Tree using the greedy algorithm.
4. Generate prefix-free variable-length Huffman codes recursively.
5. Encode the original file at the bit level.
6. Store the compressed representation in a custom `.huf` format.
7. Rebuild the Huffman tree and decode the bitstream without data loss.
8. Display the actual compression process in a browser interface.
9. Visualize the Huffman tree and show the generated codes.
10. Measure compression ratio and percentage of space saved.
11. Explain the time complexity of each major DSA operation.

---

## 4. Practical Significance

The project demonstrates a real use of DSA rather than presenting isolated data-structure examples. File compression is a practical problem in storage and data transmission. Huffman coding is especially useful when the input contains statistical redundancy that can be exploited by assigning shorter representations to frequent symbols.

The implementation is intentionally educational. It operates on bytes, so it can process text and binary data. However, already-compressed formats such as JPEG, PNG, MP3, MP4, FLAC, and ZIP generally have little additional redundancy for a second Huffman pass and may even become larger because of the `.huf` header.

The application therefore serves two purposes: it is a usable demonstration of lossless file transformation and a visual laboratory for understanding Min Heaps, greedy algorithms, binary trees, recursion, and bit manipulation.

---

## 5. Literature and Background

David A. Huffman introduced the Huffman coding method in 1952 as an efficient method for constructing minimum-redundancy prefix codes. The method became an important example of greedy algorithm design and has influenced practical compression systems.

A prefix code has the property that no valid codeword is a prefix of another valid codeword. This makes decoding unambiguous. Huffman coding constructs such a code based on symbol frequencies.

The standard construction is:

1. Count the frequency of every symbol.
2. Create one leaf node for every symbol that occurs.
3. Insert the nodes into a Min Heap ordered by frequency.
4. Remove the two minimum-frequency nodes.
5. Create a new parent node whose frequency is the sum of the two children.
6. Insert the new node back into the heap.
7. Repeat until only one node remains.
8. Traverse the tree, assigning 0 to one branch and 1 to the other.

The resulting codes are optimal among binary prefix codes for the given frequency distribution.

---

## 6. DSA Used in the Project

| DSA concept | Role in the system |
|---|---|
| Frequency array | Counts all 256 possible byte values |
| Min Heap | Retrieves the two least-frequent nodes efficiently |
| Greedy algorithm | Repeatedly merges the two smallest nodes |
| Binary Tree | Stores the Huffman prefix-code structure |
| Recursion | Traverses the tree to generate codes and decode data |
| Bit manipulation | Packs variable-length 0/1 codes into bytes |
| File I/O | Reads input and writes `.huf` and restored files |

The project is coherent because each DSA component directly supports a step of the compression problem.

---

## 7. System Architecture

```text
+-------------------------+
|       Web Browser       |
| HTML / CSS / JavaScript |
+------------+------------+
             |
             | HTTP upload / result
             v
+-------------------------+
|       C HTTP Server     |
+------------+------------+
             |
             v
+-------------------------+
|   Huffman Compression   |
|         Engine          |
+-------------------------+
| Frequency Array         |
| Min Heap                |
| Greedy Merge            |
| Huffman Binary Tree     |
| Prefix Code Generation  |
| Bit-Level Encoding      |
| File I/O                |
+-------------------------+
             |
             v
       +-----------+
       |  .huf     |
       |  file     |
       +-----------+
             |
             v
       Huffman Decode
             |
             v
       Original File
```

The core algorithm is implemented in `backend/huffman.c`. The server in `backend/server.c` handles uploads, downloads, and communication with the frontend. The interface is implemented in `frontend/index.html`, `frontend/style.css`, and `frontend/app.js`.

---

## 8. Methodology

### 8.1 Frequency Analysis

The input is opened in binary mode. Every byte is read and used as an index into a 256-element frequency array. Thus the implementation works with arbitrary byte values rather than assuming that the file contains only ASCII characters.

For a file containing `n` bytes, frequency analysis requires O(n) time.

### 8.2 Min Heap Construction

Each byte with a non-zero frequency becomes a leaf node. These nodes are inserted into a binary Min Heap. The heap is ordered primarily by frequency, with a deterministic secondary ordering to make the demonstration reproducible.

### 8.3 Greedy Huffman Construction

The two nodes at the top of the Min Heap are removed. A new internal node is created with frequency equal to their sum. The new node is inserted back into the heap. This continues until the heap contains one node, which becomes the root of the Huffman tree.

### 8.4 Prefix Code Generation

The tree is traversed recursively. Moving left appends `0`; moving right appends `1`. When a leaf is reached, the accumulated bit sequence becomes that symbol's Huffman code. The single-symbol case is handled by assigning the code `0`.

### 8.5 Bit-Level Encoding

The original input is read again. Each byte is replaced by its Huffman code. The resulting bits are packed into groups of eight before being written to the compressed file.

### 8.6 HUF2 File Format

The project stores:

- `HUF2` magic identifier
- original file size
- original filename and extension
- 256-entry frequency table
- encoded bitstream

The filename information allows decompression to produce a restored file with the appropriate extension. Older HUF1 files are also accepted by the decompressor; because HUF1 does not store a filename, those older files fall back to `.bin`.

### 8.7 Decompression

The decompressor reads the header and frequency table, rebuilds the exact Huffman tree, and scans the encoded bits. A `0` follows the left child and a `1` follows the right child. Whenever a leaf is reached, the corresponding original byte is written to the restored file. The stored original size determines when decoding should stop, so padding bits at the end of the final byte are ignored.

---

## 9. Actual Compression Process Display

The enhanced frontend exposes the actual data generated during compression.

### Step 1 — Frequency Table

The interface displays the most frequent byte values, their counts, generated codes, and code lengths. It also reports the number of distinct byte values found in the file.

### Step 2–3 — Min Heap and Greedy Merges

The interface displays the exact merge sequence. Each row shows the two nodes selected from the priority queue and their combined frequency. This makes the greedy algorithm observable instead of presenting only the final result.

### Step 4 — Huffman Tree

The browser renders the actual tree returned by the C backend. Leaf nodes represent byte symbols, internal nodes represent merged frequencies, and edge labels show `0` for left branches and `1` for right branches.

### Step 5 — Prefix Codes

The generated codes are displayed beside their frequencies. The code length demonstrates why frequently occurring symbols can use fewer bits.

### Step 6 — Encoded Bits

The interface shows the first 256 bits of the actual encoded stream and reports the total number of encoded payload bits. This connects the abstract Huffman codes directly to the compressed binary representation.

---

## 10. Illustrative Huffman Example

Consider four symbols:

| Symbol | Frequency |
|---|---:|
| A | 5 |
| B | 3 |
| C | 2 |
| D | 1 |

Initial Min Heap:

`1, 2, 3, 5`

Greedy merges:

`1 + 2 = 3`

`3 + 3 = 6`

`5 + 6 = 11`

The final node with frequency 11 is the root. Traversing the resulting tree produces a prefix-free code for each symbol. The exact codes depend on deterministic tie handling, but the high-frequency symbol receives a shorter representation than the low-frequency symbol.

---

## 11. Implementation Setup

### Source tree

```text
huffman_file_compressor/
├── backend/
│   ├── main.c
│   ├── server.c
│   ├── server.h
│   ├── huffman.c
│   └── huffman.h
├── frontend/
│   ├── index.html
│   ├── style.css
│   └── app.js
├── data/
│   └── sample/
│       └── cinema_large_sample.txt
├── build/
├── build_windows.bat
├── run_windows.bat
├── README.md
└── REPORT.md
```

### Windows / MSYS2 GCC

```powershell
gcc -std=c11 -Wall -Wextra -O2 backend\main.c backend\server.c backend\huffman.c -o huffman_server.exe -lws2_32
```

Run:

```powershell
.\huffman_server.exe
```

Then open:

`http://localhost:8080`

---

## 12. Experimental Results

The included cinema sample file was compressed using the completed implementation.

| Test file | Original | Compressed | Stored size | Space saved |
|---|---:|---:|---:|---:|
| `cinema_large_sample.txt` | 90,927 bytes | 52,908 bytes | 58.19% | 41.81% |
| `repetitive.txt` | 234,000 bytes | 118,326 bytes | 50.57% | 49.43% |
| `random.bin` | 20,000 bytes | 22,072 bytes | 110.36% | 0.00% |

The results illustrate an important property of Huffman coding. Files with repeated or statistically uneven symbols can benefit from compression. Random-looking data may not compress and can become larger because the custom format includes metadata such as the frequency table.

The decompression path was also tested with the cinema sample. The restored file was 90,927 bytes and was verified byte-for-byte against the original input.

---

## 13. Complexity Analysis

Let `n` be the number of bytes in the input and `k` be the number of distinct byte values, where `k ≤ 256`.

| Operation | Time complexity | Explanation |
|---|---|---|
| Frequency counting | O(n) | Every input byte is read once |
| Heap insertion | O(log k) | Binary heap adjustment |
| Heap extraction | O(log k) | Remove minimum and restore heap |
| Huffman tree construction | O(k log k) | At most k−1 greedy merges |
| Code generation | O(k) | Tree has O(k) nodes |
| Encoding | O(n) plus code lengths | Every input byte is converted to its code |
| Decoding | O(n) | Encoded bits are traversed through the tree |

Space complexity is O(k) for the Huffman tree and heap, plus O(n) for the input/output data handled by the web upload layer.

---

## 14. Applications

Huffman coding is useful as an entropy-coding component when data contains exploitable frequency redundancy. The project demonstrates the principle behind lossless compression systems used in storage and communication technologies.

Potential educational and practical uses of this implementation include:

- compressing large text files;
- compressing source-code collections;
- reducing redundant structured text;
- demonstrating entropy coding in a data-structures laboratory;
- comparing compression behavior across different datasets;
- teaching greedy algorithms through a real file-processing problem.

The implementation can process binary files too, but already-compressed formats normally do not provide useful additional compression.

---

## 15. Limitations

1. Huffman coding is not guaranteed to reduce every file.
2. The 256-entry frequency table creates noticeable overhead for small files.
3. Already-compressed formats such as JPEG, PNG, MP3, MP4, FLAC, and ZIP generally do not benefit from a second Huffman pass.
4. The web server is an educational single-process HTTP server, not a production service.
5. The current upload limit is 32 MB.
6. There is no authentication, encryption, multi-user management, or streaming upload.
7. The implementation uses a custom HUF2 format rather than interoperating with standard `.zip` or `.gz` files.

---

## 16. Novelty

The project does not claim to invent Huffman coding; the algorithm is a classical and well-established technique. The novelty is in the integration and presentation of the algorithm as a complete DSA application.

The implementation combines:

- frequency analysis;
- a manually implemented Min Heap;
- greedy tree construction;
- recursive prefix-code generation;
- bit-level encoding;
- a custom lossless file format;
- exact decompression;
- compression statistics;
- live visualization of the actual Huffman tree;
- an observable greedy merge trace; and
- a browser interface backed by C.

This makes the project both a working utility and a visual demonstration of the DSA concepts used internally.

---

## 17. Future Work

Possible extensions include:

1. Adaptive Huffman coding so the frequency table does not need to be stored in advance.
2. Canonical Huffman codes for more compact metadata and easier code representation.
3. Streaming compression for files larger than the current upload limit.
4. Folder and batch compression.
5. Comparison of Huffman coding with Run-Length Encoding and LZW.
6. Graphs comparing compression ratio for different datasets.
7. Timing instrumentation to experimentally compare theoretical and observed performance.
8. Encryption as a separate security layer for compressed files.
9. A more advanced HUF file format with checksums and corruption detection.
10. Desktop integration or a command-line utility alongside the web interface.

---

## 18. Conclusion

Huffman Compression Lab demonstrates how data structures and algorithms can be used to solve a practical computing problem. The project implements the complete Huffman workflow in C: byte-frequency analysis, Min Heap construction, greedy merging, Binary Tree generation, recursive code generation, bit-level encoding, file storage, and lossless decoding.

The enhanced interface makes the internal algorithm visible. Instead of only reporting that a file became smaller, it shows the frequency table, actual greedy merge sequence, generated codes, Huffman tree, and encoded bit preview. This directly connects the application's behavior to the DSA syllabus.

Experimental testing demonstrated meaningful compression on redundant text and showed why random or already-compressed data may not benefit from another compression pass. The project therefore provides both a practical file-processing application and a clear laboratory for understanding Min Heaps, greedy algorithms, binary trees, recursion, and bit manipulation.

---

## 19. Viva Questions and Short Answers

### Why is Huffman greedy?
At every step it chooses the two least-frequent nodes, which is the local optimal choice used to build an optimal binary prefix code for the given frequencies.

### Why a Min Heap?
The algorithm repeatedly needs the two smallest frequencies. A Min Heap retrieves them efficiently in O(log k) per extraction.

### Why is the project lossless?
The compressed file stores enough information to reconstruct the same Huffman tree and decode every original byte exactly.

### Why can a JPG become larger?
JPEG is already compressed and has little useful redundancy left for a second Huffman pass. The added HUF metadata can make the result larger.

### What is novel?
The novelty is the complete C implementation and visualization of the Huffman DSA pipeline as a working file-compression application, not the invention of the Huffman algorithm itself.

### What is the practical implementation?
A user selects a real file, the C backend compresses it into `.huf`, and the same system later restores the original file without loss.

### Why C?
C exposes pointers, structures, memory, heaps, trees, binary operations, and file I/O directly, making it suitable for demonstrating the underlying DSA implementation.

---

## References

1. D. A. Huffman, “A Method for the Construction of Minimum-Redundancy Codes,” Proceedings of the IRE, vol. 40, no. 9, pp. 1098–1101, 1952.
2. T. H. Cormen, C. E. Leiserson, R. L. Rivest, and C. Stein, *Introduction to Algorithms*, MIT Press.
3. R. L. Rivest et al., standard algorithmic treatments of priority queues, greedy algorithms, and binary trees.
4. Course materials for Advanced Data Structures and Algorithms.

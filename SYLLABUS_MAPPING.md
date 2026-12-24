# Huffman Compression Lab — Syllabus Mapping

## Unit 1 — Binary Trees
- Huffman tree is a binary tree.
- Leaf nodes represent byte symbols.
- Internal nodes store merged frequencies.
- Recursive traversal generates codes and supports decoding.

## Unit 2 — Binary Heap
- A binary Min Heap is used as the priority queue.
- Insert all non-zero-frequency symbols.
- Repeatedly extract the two minimum-frequency nodes.
- Reinsert the merged node.

## Unit 4 — Analysis and Greedy Technique
- Huffman construction is a greedy method: choose the two least-frequent nodes at every step.
- Frequency counting is O(n).
- Heap operations are O(log k).
- Tree construction is O(k log k).
- Encoding/decoding are linear in the input/encoded stream (with code traversal details).

## Viva wording
> Huffman coding is not explicitly named in the syllabus, but the implementation directly applies the syllabus concepts of binary trees, binary heaps, greedy techniques, and algorithmic efficiency. The project demonstrates those concepts through a practical lossless file-compression application.

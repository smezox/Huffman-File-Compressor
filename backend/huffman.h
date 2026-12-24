#ifndef HUFFMAN_H
#define HUFFMAN_H
#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint64_t original_size, compressed_size;
    double ratio, saved;
} HStats;

/* JSON containing the actual Huffman construction process for the web UI. */
char *huff_build_process_json(const char *infile);
void huff_free_process_json(char *p);

/* HUF2 stores the original filename so decompression can restore its extension. */
int huff_compress(const char*, const char*, const char*, HStats*);
int huff_decompress(const char*, const char*, HStats*);
int huff_original_filename(const char*, char*, size_t);
const char* huff_error(void);
#endif

#ifndef HUFFMAN_TREE_H
#define HUFFMAN_TREE_H
#include "types.h"
/**
 * Creates a Huffman tree from the given count queue.
 *
 * @param tree: A pointer to the root of the Huffman tree.
 * @param queue: queue that contain counts of every caracter.
 * @return A status indicating whether the creation was successful.
 */
errorId_t createHuffmanTree(huffmanTree* tree, periorityQueue* queue);

/**
 * Builds a codeword table by walking the Huffman tree (left = 0, right = 1).
 *
 * @param tree: Root of the Huffman tree.
 * @param table: Output codeword table, indexed by byte value.
 * @return A status indicating whether the operation was successful.
 */
errorId_t createCodewordTable(huffmanTree tree, codeTable* table);

/**
 * Recursively frees a Huffman tree and its nodes.
 *
 * @param tree: Root of the tree to free (NULL is allowed).
 */
void freeHuffmanTree(huffmanTree tree);
#endif

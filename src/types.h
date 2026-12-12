#ifndef TYPES_H
#define TYPES_H

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
typedef uint8_t  uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;

typedef enum {
    SUCCESS = 0,
    FILE_OPENING_ERROR = 1,
    NULL_POINTER_ERROR = 2,
    NOT_IMPLEMENTED = 3,
    UNABLE_TO_OPEN_FILE = 4,
    INVALID_TAG_ERROR = 5,
    EMPTY_FILE_ERROR = 6,
    INVALID_FORMAT_ERROR = 7,
} errorId_t;

/* Huffman Tree */
typedef struct huffmanNode huffmanNode;
typedef huffmanNode* huffmanTree;

struct huffmanNode{
    uint32 count;
    char* ascii;
    huffmanNode* leftChild;
    huffmanNode* rightChild;     
};

/* Bit writer: packs bits MSB-first into a growable byte buffer */
typedef struct bitWriter bitWriter;
struct bitWriter {
    uint8* buffer;
    uint32 bufferSize;  /* allocated bytes */
    uint32 bytePos;     /* current byte index */
    uint8 bitPos;       /* next bit position within current byte (0..7) */
    uint32 bitCount;    /* total bits written */
};

/* Bit reader: unpacks bits MSB-first from an existing byte buffer */
typedef struct bitReader bitReader;
struct bitReader {
    const uint8* buffer;
    uint32 byteLen;  /* number of available payload bytes */
    uint32 bitPos;   /* absolute bit position (0-based) */
};

/* Huffman codeword table: one code per byte value */
typedef struct huffmanCode huffmanCode;
struct huffmanCode {
    char bits[256];   /* bit string of '0'/'1', max depth 255 */
    uint16 length;    /* number of valid bits */
};

typedef struct codeTable codeTable;
struct codeTable {
    huffmanCode symbols[256];
};

/* periority Queue */
typedef struct queueNode queueNode;
typedef queueNode* periorityQueue;
struct queueNode{
    huffmanNode* val;
    queueNode* next;
};

typedef struct mapNode mapNode;

struct mapNode{
    char key;
    uint32 val;
};

typedef mapNode* map;

typedef struct byteBuffer byteBuffer;

struct byteBuffer {
    uint8* array_;
    uint32 bufferMaxSize;
    uint32 bufferSize;
};

typedef struct stackNode stackNode_t;

struct stackNode {
    huffmanNode* val;
    stackNode_t* next;
};

typedef struct stack stack_t;

struct stack {
    stackNode_t* head;
    size_t size;
};

#endif
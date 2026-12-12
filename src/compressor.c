#include "compressor.h"
#include "utils.h"
#include "huffmantree.h"
#include "serializer.h"
#include "bitwriter.h"
#include "bitreader.h"
#include "periorityqueue.h"
#include "logger.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAGIC          "HUFF"
#define FORMAT_VERSION 1
#define HEADER_SIZE    17U  /* 4 magic + 1 version + 3 * 4 fields */

static uint32 readUint32(const uint8* in) {
    return ((uint32) in[0] << 24) | ((uint32) in[1] << 16) |
           ((uint32) in[2] << 8) | (uint32) in[3];
}

static void writeUint32(uint8* out, uint32 value) {
    out[0] = (uint8)((value >> 24) & 0xFF);
    out[1] = (uint8)((value >> 16) & 0xFF);
    out[2] = (uint8)((value >> 8) & 0xFF);
    out[3] = (uint8)(value & 0xFF);
}

static errorId_t readFileBytes(const char* path, uint8** data, uint32* size) {
    errorId_t status = SUCCESS;
    FILE* file = NULL;
    long fileSize = -1;
    uint8* buffer = NULL;
    file = fopen(path, "rb");
    if (file == NULL) {
        status = FILE_OPENING_ERROR;
    }
    if (status == SUCCESS) {
        if ((fseek(file, 0L, SEEK_END) != 0) || ((fileSize = ftell(file)) < 0)) {
            status = FILE_OPENING_ERROR;
        }
        rewind(file);
    }
    if (status == SUCCESS) {
        buffer = (uint8*) malloc((fileSize > 0) ? (size_t) fileSize : 1U);
        if (buffer == NULL) {
            status = NULL_POINTER_ERROR;
        }
    }
    if (status == SUCCESS && fileSize > 0) {
        if (fread(buffer, 1, (size_t) fileSize, file) != (size_t) fileSize) {
            status = FILE_OPENING_ERROR;
        }
    }
    if (file != NULL) {
        fclose(file);
    }
    if (status == SUCCESS) {
        *data = buffer;
        *size = (uint32) fileSize;
    } else {
        free(buffer);
    }
    return status;
}

errorId_t compressFile(const char* inputPath, const char* outputPath) {
    const char fName[] = "compressFile";
    errorId_t status = SUCCESS;
    huffmanTree tree = NULL;
    codeTable table;
    uint8* input = NULL;
    uint32 inputSize = 0;
    byteBuffer treeBuffer = {0};
    bitWriter writer = {0};
    FILE* out = NULL;
    logEnter(fName);

    status = readFileBytes(inputPath, &input, &inputSize);
    if ((status == SUCCESS) && (inputSize > 0)) {
        status = encode(&tree, inputPath);
        if (status == SUCCESS) {
            status = createCodewordTable(tree, &table);
        }
        if (status == SUCCESS) {
            status = byteBufferCreate(&treeBuffer, 256);
        }
        if (status == SUCCESS) {
            status = tlvSerialize(tree, &treeBuffer);
        }
        if (status == SUCCESS) {
            status = bitWriterCreate(&writer, inputSize);
        }
        if (status == SUCCESS) {
            for (uint32 i = 0; (i < inputSize) && (status == SUCCESS); i++) {
                uint8 symbol = input[i];
                status = bitWriterWriteCode(&writer, table.symbols[symbol].bits,
                                            table.symbols[symbol].length);
            }
        }
        if (status == SUCCESS) {
            status = bitWriterFlush(&writer);
        }
    }
    /* An empty input is a valid archive: zero size, no tree, no payload. */
    if (status == SUCCESS) {
        out = fopen(outputPath, "wb");
        if (out == NULL) {
            status = UNABLE_TO_OPEN_FILE;
        }
    }
    if (status == SUCCESS) {
        uint8 header[HEADER_SIZE] = {0};
        memcpy(header, MAGIC, 4);
        header[4] = FORMAT_VERSION;
        writeUint32(header + 5, inputSize);
        writeUint32(header + 9, treeBuffer.bufferSize);
        writeUint32(header + 13, writer.bytePos);
        if (fwrite(header, 1, HEADER_SIZE, out) != HEADER_SIZE) {
            status = UNABLE_TO_OPEN_FILE;
        }
        if ((status == SUCCESS) && (treeBuffer.bufferSize > 0) &&
            (fwrite(treeBuffer.array_, 1, treeBuffer.bufferSize, out) != treeBuffer.bufferSize)) {
            status = UNABLE_TO_OPEN_FILE;
        }
        if ((status == SUCCESS) && (writer.bytePos > 0) &&
            (fwrite(writer.buffer, 1, writer.bytePos, out) != writer.bytePos)) {
            status = UNABLE_TO_OPEN_FILE;
        }
    }
    if (out != NULL) {
        fclose(out);
    }
    if (writer.buffer != NULL) {
        bitWriterDestroy(&writer);
    }
    if (treeBuffer.array_ != NULL) {
        byteBufferDestroy(&treeBuffer);
    }
    free(input);
    if (tree != NULL) {
        freeHuffmanTree(tree);
    }
    logLeave(fName);
    return status;
}

errorId_t decompressFile(const char* inputPath, const char* outputPath) {
    const char fName[] = "decompressFile";
    errorId_t status = SUCCESS;
    uint8* archive = NULL;
    uint32 archiveSize = 0;
    byteBuffer treeBuffer = {0};
    periorityQueue queue = NULL;
    huffmanTree tree = NULL;
    uint8* output = NULL;
    uint32 originalSize = 0;
    uint32 treeLen = 0;
    uint32 payloadLen = 0;
    FILE* out = NULL;
    logEnter(fName);

    status = readFileBytes(inputPath, &archive, &archiveSize);
    if ((status == SUCCESS) &&
        ((archiveSize < HEADER_SIZE) || (memcmp(archive, MAGIC, 4) != 0) ||
         (archive[4] != FORMAT_VERSION))) {
        status = INVALID_FORMAT_ERROR;
    }
    if (status == SUCCESS) {
        originalSize = readUint32(archive + 5);
        treeLen = readUint32(archive + 9);
        payloadLen = readUint32(archive + 13);
        if ((treeLen > archiveSize - HEADER_SIZE) ||
            (payloadLen > archiveSize - HEADER_SIZE - treeLen)) {
            status = INVALID_FORMAT_ERROR;
        }
    }
    if ((status == SUCCESS) && (originalSize > 0)) {
        status = byteBufferCreate(&treeBuffer, (treeLen > 0) ? treeLen : 1U);
    }
    if ((status == SUCCESS) && (originalSize > 0) && (treeLen > 0)) {
        memcpy(treeBuffer.array_, archive + HEADER_SIZE, treeLen);
        treeBuffer.bufferSize = treeLen;
    }
    if ((status == SUCCESS) && (originalSize > 0)) {
        status = parseTlvTreeData(&treeBuffer, &queue);
    }
    if ((status == SUCCESS) && (originalSize > 0) && (queue == NULL)) {
        status = INVALID_FORMAT_ERROR;
    }
    if ((status == SUCCESS) && (originalSize > 0)) {
        status = createHuffmanTreeFromStoredBuffer(&tree, &queue);
    }
    if ((status == SUCCESS) && (originalSize > 0) && (tree == NULL)) {
        status = INVALID_FORMAT_ERROR;
    }
    if (status == SUCCESS) {
        output = (uint8*) malloc((originalSize > 0) ? originalSize : 1U);
        if (output == NULL) {
            status = NULL_POINTER_ERROR;
        }
    }
    if ((status == SUCCESS) && (originalSize > 0)) {
        const uint8* payload = archive + HEADER_SIZE + treeLen;
        bitReader reader;
        status = bitReaderCreate(&reader, payload, payloadLen);
        uint32 produced = 0;
        while ((status == SUCCESS) && (produced < originalSize)) {
            huffmanNode* node = tree;
            if (node->ascii == NULL) {
                while ((node != NULL) && (node->ascii == NULL)) {
                    uint8 bit = 0;
                    status = bitReaderReadBit(&reader, &bit);
                    if (status != SUCCESS) {
                        break;
                    }
                    node = (bit != 0) ? node->rightChild : node->leftChild;
                }
            }
            if (status == SUCCESS) {
                if ((node == NULL) || (node->ascii == NULL)) {
                    status = INVALID_FORMAT_ERROR;
                } else {
                    output[produced] = (uint8) *node->ascii;
                    produced += 1;
                }
            }
        }
    }
    if (status == SUCCESS) {
        out = fopen(outputPath, "wb");
        if (out == NULL) {
            status = UNABLE_TO_OPEN_FILE;
        }
    }
    if ((status == SUCCESS) && (originalSize > 0) &&
        (fwrite(output, 1, originalSize, out) != originalSize)) {
        status = UNABLE_TO_OPEN_FILE;
    }
    if (out != NULL) {
        fclose(out);
    }
    free(output);
    free(archive);
    freeQueue(&queue);
    if (tree != NULL) {
        freeHuffmanTree(tree);
    }
    if (treeBuffer.array_ != NULL) {
        byteBufferDestroy(&treeBuffer);
    }
    logLeave(fName);
    return status;
}

#include "bitwriter.h"
#include "logger.h"
#include <stdlib.h>
#include <string.h>

#define BITWRITER_GROW_STEP 64

static errorId_t ensureCapacity(bitWriter* bw) {
    errorId_t status = SUCCESS;
    if (bw->bytePos >= bw->bufferSize) {
        uint32 newSize = bw->bufferSize + BITWRITER_GROW_STEP;
        uint8* newBuffer = (uint8*) realloc(bw->buffer, newSize * sizeof(uint8));
        if (newBuffer == NULL) {
            status = NULL_POINTER_ERROR;
            logError(status, "error growing bit writer buffer, bitwriter.c");
        } else {
            bw->buffer = newBuffer;
            bw->bufferSize = newSize;
        }
    }
    return status;
}

errorId_t bitWriterCreate(bitWriter* bw, uint32 initialSize) {
    errorId_t status = SUCCESS;
    if (bw == NULL) {
        status = NULL_POINTER_ERROR;
    }
    if (status == SUCCESS) {
        bw->buffer = (uint8*) malloc(initialSize * sizeof(uint8));
        if (bw->buffer == NULL) {
            status = NULL_POINTER_ERROR;
        } else {
            bw->bufferSize = initialSize;
            bw->bytePos = 0;
            bw->bitPos = 0;
            bw->bitCount = 0;
        }
    }
    return status;
}

errorId_t bitWriterWriteBit(bitWriter* bw, uint8 bit) {
    errorId_t status = SUCCESS;
    if (bw == NULL) {
        return NULL_POINTER_ERROR;
    }
    if (bw->bitPos == 0) {
        status = ensureCapacity(bw);
        if (status == SUCCESS) {
            bw->buffer[bw->bytePos] = 0;
        }
    }
    if (status == SUCCESS) {
        if (bit & 1U) {
            bw->buffer[bw->bytePos] |= (uint8)(1U << (7U - bw->bitPos));
        }
        bw->bitCount += 1;
        bw->bitPos += 1;
        if (bw->bitPos == 8) {
            bw->bitPos = 0;
            bw->bytePos += 1;
        }
    }
    return status;
}

errorId_t bitWriterWriteCode(bitWriter* bw, const char* code, uint16 length) {
    errorId_t status = SUCCESS;
    if ((bw == NULL) || (code == NULL)) {
        return NULL_POINTER_ERROR;
    }
    for (uint16 i = 0; (i < length) && (status == SUCCESS); i++) {
        if ((code[i] != '0') && (code[i] != '1')) {
            status = INVALID_TAG_ERROR;
        } else {
            status = bitWriterWriteBit(bw, (uint8)(code[i] - '0'));
        }
    }
    return status;
}

errorId_t bitWriterFlush(bitWriter* bw) {
    errorId_t status = SUCCESS;
    if (bw == NULL) {
        return NULL_POINTER_ERROR;
    }
    /* The current partial byte was zero-initialized on its first bit,
       so any unwritten trailing bits are already 0. */
    if (bw->bitPos != 0) {
        bw->bitPos = 0;
        bw->bytePos += 1;
    }
    return status;
}

void bitWriterDestroy(bitWriter* bw) {
    if (bw == NULL) {
        return;
    }
    free(bw->buffer);
    bw->buffer = NULL;
    bw->bufferSize = 0;
    bw->bytePos = 0;
    bw->bitPos = 0;
    bw->bitCount = 0;
}

#include "bitreader.h"
#include "logger.h"

errorId_t bitReaderCreate(bitReader* br, const uint8* buffer, uint32 byteLen) {
    errorId_t status = SUCCESS;
    if ((br == NULL) || ((buffer == NULL) && (byteLen > 0))) {
        status = NULL_POINTER_ERROR;
    }
    if (status == SUCCESS) {
        br->buffer = buffer;
        br->byteLen = byteLen;
        br->bitPos = 0;
    }
    return status;
}

errorId_t bitReaderReadBit(bitReader* br, uint8* bit) {
    errorId_t status = SUCCESS;
    if ((br == NULL) || (bit == NULL)) {
        return NULL_POINTER_ERROR;
    }
    if (br->bitPos >= (br->byteLen * 8U)) {
        status = INVALID_FORMAT_ERROR;  /* payload exhausted */
    }
    if (status == SUCCESS) {
        uint32 byteIndex = br->bitPos / 8U;
        uint8 bitIndex = (uint8)(7U - (br->bitPos % 8U));
        *bit = (uint8)((br->buffer[byteIndex] >> bitIndex) & 1U);
        br->bitPos += 1;
    }
    return status;
}

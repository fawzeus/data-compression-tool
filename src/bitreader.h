#ifndef BITREADER_H
#define BITREADER_H

#include "types.h"

/**
 * @brief Initialize a bit reader over an existing byte buffer.
 *
 * @param br: Bit reader to initialize.
 * @param buffer: Payload bytes (not owned by the reader).
 * @param byteLen: Number of payload bytes.
 * @return errorId_t: Status code indicating success or error.
 */
errorId_t bitReaderCreate(bitReader* br, const uint8* buffer, uint32 byteLen);

/**
 * @brief Read a single bit, MSB-first within each byte.
 *
 * @param br: Bit reader to read from.
 * @param bit: Output bit value (0 or 1).
 * @return errorId_t: Status code indicating success or error (invalid on exhaustion).
 */
errorId_t bitReaderReadBit(bitReader* br, uint8* bit);

#endif // BITREADER_H

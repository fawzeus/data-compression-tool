#ifndef BITWRITER_H
#define BITWRITER_H

#include "types.h"

/**
 * @brief Initialize a bit writer with an initial byte capacity.
 *
 * @param bw: Bit writer to initialize.
 * @param initialSize: Initial number of bytes to allocate.
 * @return errorId_t: Status code indicating success or error.
 */
errorId_t bitWriterCreate(bitWriter* bw, uint32 initialSize);

/**
 * @brief Append a single bit (0 or 1), MSB-first within each byte.
 *
 * @param bw: Bit writer to write to.
 * @param bit: Bit value; only the least significant bit is used.
 * @return errorId_t: Status code indicating success or error.
 */
errorId_t bitWriterWriteBit(bitWriter* bw, uint8 bit);

/**
 * @brief Append a codeword given as a string of '0'/'1' characters.
 *
 * @param bw: Bit writer to write to.
 * @param code: Codeword bit string.
 * @param length: Number of bits in the codeword.
 * @return errorId_t: Status code indicating success or error.
 */
errorId_t bitWriterWriteCode(bitWriter* bw, const char* code, uint16 length);

/**
 * @brief Finish writing: the current partial byte is zero-padded.
 *
 * @param bw: Bit writer to flush.
 * @return errorId_t: Status code indicating success or error.
 */
errorId_t bitWriterFlush(bitWriter* bw);

/**
 * @brief Free the memory associated with the bit writer.
 *
 * @param bw: Bit writer to destroy.
 */
void bitWriterDestroy(bitWriter* bw);

#endif // BITWRITER_H

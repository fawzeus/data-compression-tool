#ifndef COMPRESSOR_H
#define COMPRESSOR_H

#include "types.h"

/**
 * @brief Compress a file into the tool's on-disk archive format.
 *
 * Format: [magic "HUFF"][version u8][originalSize u32 BE]
 *         [treeLen u32 BE][tree TLV][payloadLen u32 BE][payload bits]
 *
 * @param inputPath: Path of the file to compress.
 * @param outputPath: Path of the compressed archive to write.
 * @return errorId_t: Status code indicating success or error.
 */
errorId_t compressFile(const char* inputPath, const char* outputPath);

/**
 * @brief Decompress a file produced by compressFile().
 *
 * @param inputPath: Path of the compressed archive.
 * @param outputPath: Path of the restored file to write.
 * @return errorId_t: Status code indicating success or error.
 */
errorId_t decompressFile(const char* inputPath, const char* outputPath);

#endif // COMPRESSOR_H

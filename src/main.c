#include "compressor.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Print command-line usage to stderr.
 *
 * @param prog: Program name (argv[0]).
 */
static void usage(const char* prog) {
    fprintf(stderr,
            "Usage: %s <command> <input> <output>\n"
            "\n"
            "Commands:\n"
            "  compress    <input> <output>   Compress <input> into an archive\n"
            "  decompress  <input> <output>   Restore an archive into <output>\n"
            "\n"
            "Examples:\n"
            "  %s compress notes.txt notes.huf\n"
            "  %s decompress notes.huf notes.txt\n",
            prog, prog, prog);
}

/**
 * @brief Map an errorId_t value to a human-readable message.
 *
 * @param status: Status code to describe.
 * @return const char*: Static description of the status.
 */
static const char* errorMessage(errorId_t status) {
    switch (status) {
        case SUCCESS:
            return "success";
        case FILE_OPENING_ERROR:
            return "could not open the input file";
        case NULL_POINTER_ERROR:
            return "out of memory";
        case NOT_IMPLEMENTED:
            return "operation not implemented";
        case UNABLE_TO_OPEN_FILE:
            return "could not write the output file";
        case INVALID_TAG_ERROR:
            return "invalid tag in archive";
        case EMPTY_FILE_ERROR:
            return "empty input file";
        case INVALID_FORMAT_ERROR:
            return "invalid or corrupt archive";
        default:
            return "unknown error";
    }
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        usage(argv[0]);
        return EXIT_FAILURE;
    }

    const char* command = argv[1];
    const char* inputPath = argv[2];
    const char* outputPath = argv[3];
    errorId_t status = SUCCESS;

    if (strcmp(command, "compress") == 0) {
        status = compressFile(inputPath, outputPath);
    } else if (strcmp(command, "decompress") == 0) {
        status = decompressFile(inputPath, outputPath);
    } else {
        fprintf(stderr, "Unknown command: %s\n\n", command);
        usage(argv[0]);
        return EXIT_FAILURE;
    }

    if (status != SUCCESS) {
        fprintf(stderr, "error: %s\n", errorMessage(status));
        return (int) status;
    }

    printf("%s: %s -> %s\n", command, inputPath, outputPath);
    return EXIT_SUCCESS;
}

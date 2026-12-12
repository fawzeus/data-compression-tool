#include "utils.h"
#include "periorityqueue.h"
#include "logger.h"
#include "huffmantree.h"

/* size of map */
#define MAP_LENGTH  256U

errorId_t createQueue(periorityQueue* queue, char* str, size_t len) {
    const char fName[] = "createQueue";
    errorId_t err = SUCCESS;
    mapNode* count[MAP_LENGTH] = {NULL};
    logEnter(fName);
    for (size_t i = 0; i < len; i++) {
        uint8 symbol = (uint8) str[i];
        if (count[symbol] == NULL){
            count[symbol] = (mapNode*) malloc(sizeof(mapNode));
            count[symbol]->key = (char) symbol;
            count[symbol]->val = 1;
        }
        else {
            count[symbol]->val++;
        }
    }
    createPeriorityQueue(queue, count);
    for (size_t i = 0; i < MAP_LENGTH; i++){
        if(count[i] != NULL) {
            free(count[i]);
        }
    }
    logLeave(fName);
    return err;
}

errorId_t encode(huffmanTree* tree, const char* filePath){
    const char fName[] = "encode";
    errorId_t status = SUCCESS;
    FILE *filePtr = NULL;
    size_t fileSize = 0;
    char* str = NULL;
    periorityQueue queue = NULL;
    logEnter(fName);
    /* binary mode: this tool works on raw bytes, not text lines */
    filePtr = fopen(filePath, "rb");
    if (filePtr == NULL) {
        status = FILE_OPENING_ERROR;
    }
    /* determine the size of file */
    if (status == SUCCESS) {
        long size = -1;
        if (fseek(filePtr, 0L, SEEK_END) != 0) {
            status = FILE_OPENING_ERROR;
        } else {
            size = ftell(filePtr);
            if (size < 0) {
                status = FILE_OPENING_ERROR;
            }
        }
        if (status == SUCCESS) {
            fileSize = (size_t) size;
        }
        rewind(filePtr);
    }
    if (status == SUCCESS) {
        if (fileSize == 0) {
            status = EMPTY_FILE_ERROR;
        } else {
            str = (char*) malloc((fileSize + 1) * sizeof(char));
            if (str == NULL) {
                status = NULL_POINTER_ERROR;
            }
        }
    }
    /* copy file content into str */
    if (status == SUCCESS) {
        int ch = 0;          /* int: getc() returns EOF or an unsigned char */
        size_t index = 0;
        while ((ch = getc(filePtr)) != EOF) {
            str[index++] = (char) ch;
        }
        /* add end of string char */
        str[index] = '\0';
    }
    if (filePtr != NULL) {
        fclose(filePtr);
    }
    if (status == SUCCESS) {
        status = createQueue(&queue, str, fileSize);
    }
    free(str);
    /* create the huffman encoding tree */
    if (status == SUCCESS) {
        status = createHuffmanTree(tree, &queue);
    }
    freeQueue(&queue);
    logLeave(fName);
    return status;
}

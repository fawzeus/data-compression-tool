#include "huffmantree.h"
#include "periorityqueue.h"
#include "logger.h"
#include <string.h>
/*********************************** Static Functions  ***********************************/
static void assignCodes(huffmanNode* node, char* prefix, uint16 depth, codeTable* table) {
    if (node == NULL || depth >= 256) {
        return;
    }
    if (node->ascii != NULL) {
        uint8 symbol = (uint8) *node->ascii;
        memcpy(table->symbols[symbol].bits, prefix, depth);
        table->symbols[symbol].length = depth;
        return;
    }
    prefix[depth] = '0';
    assignCodes(node->leftChild, prefix, depth + 1, table);
    prefix[depth] = '1';
    assignCodes(node->rightChild, prefix, depth + 1, table);
}

/*********************************** Public Functions  ***********************************/
errorId_t createHuffmanTree(huffmanTree* tree, periorityQueue* queue){
    const char fName[] = "createHuffmanTree";
    errorId_t status = SUCCESS;
    uint32 queueSize = 0;
    logEnter(fName);
    status = getQueueSize(*queue, &queueSize);
    while ((status == SUCCESS) && (queueSize > 1)) {
        huffmanNode* node1 = NULL;
        huffmanNode* node2 = NULL;
        huffmanNode* newNode = NULL;
        status = pop(queue,&node1);
        if(status == SUCCESS) {
            status = pop(queue,&node2);
        }
        newNode = (huffmanNode*) malloc(sizeof(huffmanNode));
        if ((status == SUCCESS) && (newNode == NULL)) {
            status = NULL_POINTER_ERROR;
        }
        if (status == SUCCESS) {
            newNode->ascii = NULL;
            newNode->count = node1->count + node2->count;
            newNode->leftChild = node1;
            newNode->rightChild = node2;
        }
        if (status == SUCCESS) {
            status = push(queue, newNode, true);
        }
        if (status == SUCCESS) {
            status = getQueueSize(*queue, &queueSize);
        }
    }
    if (status == SUCCESS) {
        status = top(*queue,tree);
    }
    logLeave(fName);
    return status;
}

void freeHuffmanTree(huffmanTree tree) {
    if (tree == NULL) {
        return;
    }
    freeHuffmanTree(tree->leftChild);
    freeHuffmanTree(tree->rightChild);
    free(tree->ascii);
    free(tree);
}

errorId_t createCodewordTable(huffmanTree tree, codeTable* table) {
    const char fName[] = "createCodewordTable";
    errorId_t status = SUCCESS;
    char prefix[256] = {0};
    logEnter(fName);
    if ((tree == NULL) || (table == NULL)) {
        status = NULL_POINTER_ERROR;
    }
    if (status == SUCCESS) {
        memset(table, 0, sizeof(codeTable));
        /* Degenerate tree: a single symbol. Give it the code "0". */
        if (tree->ascii != NULL) {
            table->symbols[(uint8) *tree->ascii].bits[0] = '0';
            table->symbols[(uint8) *tree->ascii].length = 1;
        } else {
            assignCodes(tree, prefix, 0, table);
        }
    }
    logLeave(fName);
    return status;
}

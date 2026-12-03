//For assignment 5 added header guard 
//This is done to prevent multiple inclusions of the same header file

#ifndef FS_INDEXED_H
#define FS_INDEXED_H

// LAB 5 Header File
// Also used for Assignment 5
// Aryan Minhas - 

// specs as macros
#define BLOCK_SIZE 1024
#define TOTAL_BLOCKS 64
#define MAX_FILES 10

//------------------Structures---------------------------

//block structure (given in task sheet)
//has the data and the block number
typedef struct Block {
    unsigned char data[BLOCK_SIZE];
    int blockNumber;
} Block;

//FIB structure
// 1. ID as int
// 2. Name as char array of size 256
// 3. Size as int
// 4. Number of bliocks
// 5. pointer to the index block (pointer to Block)
typedef struct FIB {
    int fileID;
    char fileName[256];
    int fileSize;
    int blockCount;
    Block *indexBlock;
} FIB;

//------------Linked list node structure for free blocks

// Block that is free in linked list
// Has the pointer to the block and the next node in the list
typedef struct FreeBlockNode {
    Block *block;
    struct FreeBlockNode *next;
} FreeBlockNode;

// Structure for the entire linked list
// Has pointers to the head and tail of the list
typedef struct FreeBlockList {
    FreeBlockNode *head;
    FreeBlockNode *tail;
} FreeBlockList;

//----------------------VCB----------------------------

// VCB
// 1. Linked list of free blocks
// 2. Array of all blocks on the disk (bounded by the total blocks macro)
// 3. Array of file IDs (bounded by the max files macro)
// 4. Array of file status (bounded by the max files macro)
// 5. Array of FIBs (bounded by the max files macro)
typedef struct VCB {
    FreeBlockList freeBlocks;
    Block diskBlocks[TOTAL_BLOCKS];
    int fileIDs[MAX_FILES];
    int fileStatus[MAX_FILES];
    FIB files[MAX_FILES];
    int fileCount;
} VCB;

// ------------------File system structure----------------
// This would just have the VCB
typedef struct FileSystem {
    VCB volumectrl;
} FileSystem;

//------------------Function Declarations----------------

//Functions to declare
void initFS(void);
// creates filename and the size
void createFile(char *filename, int size);
//deleted the file
void deleteFile(char *filename);
void listFiles(void);

// Utility functions
Block *allocateFreeBlock(void);
// returns the block to be freed takes in the block to be freed
void returnFreeBlock(Block *block);
void printFreeBlocks(void);

//Helper function for createFile
int getFileInformationBlockID(void);

#endif

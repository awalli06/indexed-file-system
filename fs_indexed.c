//Assignment 5 
//We implement all the functions for the file system
//Aryan Minhas -

//------------------Includes---------------------------
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fs_indexed.h"

//here we declare the filesystem globally
FileSystem fs;

//--------------initFS--------------------

//This function initalizes the file system
//We set the file count to 0
//We initialize the linked list of free blocks to NULL
//We create the file IDs for each of the 10 files
//We initialize the file status to 0 (not used)
//We initialize the disk blocks with their block numbers


void initFS(void) {

    //set the file count to 0
    fs.volumectrl.fileCount = 0;

    //initialize the linked list of free blocks to NULL
    fs.volumectrl.freeBlocks.head = NULL;
    fs.volumectrl.freeBlocks.tail = NULL;

    //for each file
    for (int i = 0; i < MAX_FILES; i++) {
        //create file ID
        fs.volumectrl.fileIDs[i] = i;
        //initialize file status to 0 (not used)
        fs.volumectrl.fileStatus[i] = 0;
    }

    //for each block assign the block number 
    for (int i = 0; i < TOTAL_BLOCKS; i++) {
        fs.volumectrl.diskBlocks[i].blockNumber = i;

        //for each block we add it to the linked list of free blocks
        //This is done by using returnFreeBlock
        //Therefore we are creating a linked list of all the free blocks in the disk
        returnFreeBlock(&fs.volumectrl.diskBlocks[i]);

        //error check
        //we check if the tail of the linked list is NULL (this would be from malloc failiung)
        //this means the linked list is empty and we have an error
        //we also check of the block of the tail (in linked list) matches the block we just added to the linked list
        if (fs.volumectrl.freeBlocks.tail == NULL ||
            fs.volumectrl.freeBlocks.tail->block != &fs.volumectrl.diskBlocks[i]) {

            printf("Error: File system initialization failed.\n");
            return;
        }

    }

    //success message with number of blocks and the block size (from macro)
    printf("Filesystem initialized with %d blocks of %d bytes each.\n",TOTAL_BLOCKS, BLOCK_SIZE);
}

//---------All linked list Functions----------------

//This functions adds a free block to tail of linked list
void returnFreeBlock(Block *block) {

    //allocare memory to the new node
    FreeBlockNode *newNode = malloc(sizeof(FreeBlockNode));

    //we check if the new node is NULL
    //if it is we print an error message and return
    if (newNode == NULL) {
        printf("Memory allocation failed\n");
        return;
    }

    //set the block of the new node to the pointer to the block given in function
    newNode->block = block;
    //since we add to the tail of the linked list there is no next node
    newNode->next = NULL;

    //if the head of the linked list is NULL (this means its empty)
    if (fs.volumectrl.freeBlocks.head == NULL) {
        //we set both the head and tail of the linked list to this new node as its the first
        fs.volumectrl.freeBlocks.head = newNode;
        fs.volumectrl.freeBlocks.tail = newNode;
    } else {
        //this means there is at least one node in the linked list
        //Set the next pointer of the tail block to the new node
        //Set the tail of the linked list to the new node
        fs.volumectrl.freeBlocks.tail->next = newNode;
        fs.volumectrl.freeBlocks.tail = newNode;
    }

}

//this function allocates a free block from the linked list of free blocks
Block *allocateFreeBlock(void) {

    //if the linked list is empty (head and tail == NULL), this means all blocks are allocated
    if (fs.volumectrl.freeBlocks.head == NULL && fs.volumectrl.freeBlocks.tail == NULL) {
        printf("No free blocks available.\n");
        return NULL;
    }

    //if it passes error that means there is at least one free block in the linked list

    //we save the head of the current linked list to variable nodetoassign
    FreeBlockNode *nodetoassign = fs.volumectrl.freeBlocks.head;

    //we take the address of the block to pointer allocatedBlock
    Block *allocatedBlock = nodetoassign->block;

    //we set the head of the linked list to the next node in the linked list
    fs.volumectrl.freeBlocks.head = nodetoassign->next;

    //case if the list is empty now that we have removed a free blocl
    //if it is empty we set the tail to NULL as well
    if (fs.volumectrl.freeBlocks.head == NULL) {
        fs.volumectrl.freeBlocks.tail = NULL;
    }

    //here we free memory of the node we removed
    free(nodetoassign);

    //returns the pointer to the block that was allocated
    return allocatedBlock;


}

//function to print all blocks in the linked list of free blocks
void printFreeBlocks(void) {
  
    //create a pointer current to traverse the linked list of free blocks
    FreeBlockNode *current = fs.volumectrl.freeBlocks.head;

    //counter for number of free blocks
    int freeblocks = 0;

    //keep on repeating until the current pointer is NULL (this means we have reached the end of the linked list)
    while (current != NULL) {
        //increament the number of freeblocks counter and move the current pointer to next node in list
        freeblocks ++;
        current = current->next;

    }
    
    printf("Free Blocks (%d): ", freeblocks);

    //reset the pointer to head
    current = fs.volumectrl.freeBlocks.head; 

    //go through all the blocks again
    //for each block we print the block number with an arrow to show the link to next block
    //update the pointer to move onto the next node in the linked list
    while (current != NULL) {
        printf("[%d] -> ", current->block->blockNumber);
        current = current->next;
    }

    printf("NULL\n");

}

//----------------Create File and Helper Function-------------------

//This is a helper function needed for create file
//As told in task sheet this function finds a file ID thats free and we can use for a new file
int getFileInformationBlockID(void) {

    //go through all the file status using the file status array in VCB
    for (int i = 0; i < MAX_FILES; i++) {

        //get the file ID from the fileIDs array in VCB
        int fileID = fs.volumectrl.fileIDs[i];

        //if the file status is 0 (not used) we return the file ID to be used for a new file
        if (fs.volumectrl.fileStatus[fileID] == 0) {
            return fileID;
        }

    }
    //if all file ids are used we return -1 to tell that there are no free file IDs
    return -1; 

}

//create file function
void createFile (char *filename, int size) {

    //1. Check that the total number of files does not exceed the maximum allowed

    //check if the filename is less than 256 characters (this is the max size of the filename in FIB)
    //use strlen here
    if (filename == NULL || strlen(filename) >= 256) {
        printf("Error: Filename exceeds maximum length of 255 characters.\n");
        return;
    }

    //check for duplicate filenames
    //we go through all the files and check if they are used or not
    //then we check if the file name matches the name given and if so we print error
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs.volumectrl.fileStatus[i] == 1) {
            if(strcmp(fs.volumectrl.files[i].fileName, filename) == 0) {
                printf("Error: A file with the name '%s' already exists.\n", filename);
                return;
            }
        }
    }

    //use the filecount variable and macro MAX_FILES to check this
    if (fs.volumectrl.fileCount >= MAX_FILES)   {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    //2.1 Verify that the number of blocks required for the new file is ≤ the free blocks available.
    //First check if the size is negative
    if (size < 0)  { 
        printf("Error: File size cannot be negative.\n");
        return;
    }

    //calculate the number of blocks needed
    //this will only give us an integer of full blocks
    int numberofblocks = size / BLOCK_SIZE;

    //check if there is a remainder when dividing the size by the block size
    //if there is a remainder we can add one more block
    if (size % BLOCK_SIZE != 0) {
        numberofblocks++;
    }

    //we can add one more block for the index block as well
    numberofblocks = numberofblocks + 1;

    //create counter for number of free blocks in the linked list
    int numberoffreeblocks = 0;
    //create a pointer to traverse the linked list of free blocks
    FreeBlockNode *current = fs.volumectrl.freeBlocks.head;
    //go through all the nodes in the linked list and count the number of free blocks
    while (current != NULL) {
        numberoffreeblocks++;
        current = current->next;
    }
    //check if the number of blocks needed is more than the number of free blocks
    if (numberofblocks > numberoffreeblocks) {
        printf("Error: Not enough free blocks available for the new file.\n");
        return;
    }

    //4. Allocate a file ID
    //This is above point 2 because we need to allocate a file ID before we can allocate the index block and data blocks
    //use the helper function getFileInformationBlockID to get a free file ID

    int fileID = getFileInformationBlockID();

    if (fileID == -1) {
        printf("Error: No available FIB IDs.\n");
        return;
    }

    //2.2 Allocate a index block 

    //allocate a free block for index block
    Block *indexBlock = allocateFreeBlock();
    //check if block is NULL (this means there are no free blocks available)
    if (indexBlock == NULL) {
        printf("Error: Failed to allocate index block.\n");
        return;
    }

    //3 Allocate data blocks and store their pointers in index block

    //for all the blocks needed for this file we allocate a free block
    for (int i = 0; i < numberofblocks - 1; i++) {
        Block *dataBlock = allocateFreeBlock();
        //check if the data block is NULL (this means there are no free blocks available)
        if (dataBlock == NULL) {
            printf("Error: Failed to allocate data block.\n");
            return;
        }
        //here we use memcpy to copy the pointer to the data block into the index block
        //we store the pointer in the index block's data array at the correct offset (i * sizeof(Block *))
        //we copy the pointer from &dataBlock to the index block's data array
        //and we use sizeof(Block *) to copy the correct number of bytes for the pointer
        memcpy(&indexBlock->data[i * sizeof(Block *)], &dataBlock, sizeof(Block *));
    }

    //5. Update FIB with file info

    //Update the fileID, size, number of blocks, index block pointer
    fs.volumectrl.files[fileID].fileID = fileID;
    fs.volumectrl.files[fileID].fileSize = size;
    fs.volumectrl.files[fileID].blockCount = numberofblocks - 1;
    fs.volumectrl.files[fileID].indexBlock = indexBlock;

    //Update the filename. We use strcpy here because we cant use assignment operator for char arrays in C
    strcpy(fs.volumectrl.files[fileID].fileName, filename);

    //update the filestatus
    fs.volumectrl.fileStatus[fileID] = 1; 

    //increment the filecount
    fs.volumectrl.fileCount++;

    //6. print success message
    printf("File '%s' created with %d data blocks + 1 index block.\n",filename, numberofblocks - 1);
}

//-----------------------Delete File Function -----------------

//delete file function
void deleteFile (char *filename) {

    //1. Locate File ID for the file to be deleted

    //error check if the name is NULL
    //if the name is NULL it will mess up the strcmp function later on
    if(filename == NULL) {
        printf("Error: Filename is NULL.\n");
        return;
    }
    
    //initialize file ID
    int fileID = -1;

    //go through all the files and check if they are used or not
    for (int i = 0; i < MAX_FILES; i++) {

        //check if the files are in use using filestatus
        if (fs.volumectrl.fileStatus[i] == 1) {

            //if the file is in use
            //compare the name of the file with inputted file name
            //if match then set fileID and break loop
           if(strcmp(fs.volumectrl.files[i].fileName, filename) == 0) {
                fileID = i;
                break;
            }

        }

    }
    //case if no matches for fileid found and print error message
    if (fileID == -1) {
        printf("Error: File '%s' not found.\n", filename);
        return;
    }

    //2. Free the index block and data blocks

    //get the index block from FIB
    Block *indexBlock = fs.volumectrl.files[fileID].indexBlock;
    //get the number of blocks from FIB
    int numberofblocks = fs.volumectrl.files[fileID].blockCount;

    //go through all data blocks
    for (int i = 0; i < numberofblocks; i++) {

        //initialize a pointer to the data block
        Block *dataBlock;

        //use memcpy to retrieve the pointer to the data block from index block
        //we are copying to the initailzed pointer datablock
        //we are copying from the index block's data array at the correct offset (i * sizeof(Block *))
        //we copy the correct number of bytes for the pointer using sizeof(Block *)
        memcpy(&dataBlock, &indexBlock->data[i * sizeof(Block *)], sizeof(Block *));

        //return the data block to the linked list of free blocks using returnFreeBlock
        returnFreeBlock(dataBlock);
    }

    //return the index block to the linked list of free blocks using returnFreeBlock
    returnFreeBlock(indexBlock);

    //3. Return and Update FIB

    //first mark the file as not used
    fs.volumectrl.fileStatus[fileID] = 0; 
    //decrement the file counter
    fs.volumectrl.fileCount--;

    //This part of the code is to keep the order of the file IDs in the fileIDs array in VCB
    //This helps match the code in output.txt and makes it easier to read the output
    //Find the file ID
    for (int i = 0; i < MAX_FILES; i++) {

        if (fs.volumectrl.fileIDs[i] == fileID) {

            //We now shift all the file IDs after the deleted file ID to the left
            for (int j = i; j < MAX_FILES - 1; j++) {
                fs.volumectrl.fileIDs[j] = fs.volumectrl.fileIDs[j + 1];
            }

            //Place the released file ID at the end
            fs.volumectrl.fileIDs[MAX_FILES - 1] = fileID;

            break;
        }
    }

    //Clear the FIB
    //Here `\0` is the null terminator for strings in C
    fs.volumectrl.files[fileID].fileName[0] = '\0';
    fs.volumectrl.files[fileID].fileSize = 0;
    fs.volumectrl.files[fileID].blockCount = 0;
    fs.volumectrl.files[fileID].indexBlock = NULL;

    //4. Print success message
    printf("File '%s' deleted.\n", filename);
}

//-------------------------------List Files Function-----------------

void listFiles(void) {

    //print root directory with number of files (same as output.txt)
    printf("\nRoot Directory Listing (%d files):\n", fs.volumectrl.fileCount);

    //Go through all the files
    for (int i = 0; i < MAX_FILES; i++) {

        //Check if the file is in use
        if (fs.volumectrl.fileStatus[i] == 1) {

            //Print relevant infornmation in same format as output.txt
            printf("  %-10s | %6d bytes | %2d data blocks | FIBID=%d\n", fs.volumectrl.files[i].fileName, fs.volumectrl.files[i].fileSize, fs.volumectrl.files[i].blockCount, fs.volumectrl.files[i].fileID);
        }
    }
    printf("\n");

}

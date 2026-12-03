#include <stdio.h>
#include "fs_indexed.h"

int main(void) {

    //test case to match output.txt
    //initialize the file system
    initFS();

    //Create alpha.txt and list files and print free blocks
    createFile("alpha.txt", 3072);
    listFiles();
    printFreeBlocks();

    //Create beta.txt and list files and print free blocks
    createFile("beta.txt", 5120);
    listFiles();
    printFreeBlocks();

    //Delete alpha.txt and list files and print free blocks
    deleteFile("alpha.txt");
    listFiles();
    printFreeBlocks();

    //Create gamma.txt and list files and print free blocks
    createFile("gamma.txt", 4096);
    listFiles();
    printFreeBlocks();

    //Create delta.txt and list files and print free blocks
    createFile("delta.txt", 8192);
    listFiles();
    printFreeBlocks();

    //Delete beta.txt and list files and print free blocks
    deleteFile("beta.txt");
    listFiles();
    printFreeBlocks();

    //Delete gamma.txt and list files and print free blocks
    deleteFile("gamma.txt");
    listFiles();
    printFreeBlocks();

    //Delete delta.txt and list files and print free blocks
    deleteFile("delta.txt");
    listFiles();
    printFreeBlocks();

    //edge case testing

    printf("\nTest 1: File requiring partial data block\n");
    createFile("test.txt", 2500);
    listFiles();
    printFreeBlocks();

    printf("\nTest 2: Duplicate filename\n");   
    createFile("test.txt", 1024);
    listFiles();
    printFreeBlocks();

    printf("\nTest 3: Negative file size\n");   
    createFile("negative.txt", -100);
    listFiles();
    printFreeBlocks();

    printf("\nTest 4: Too much disk space\n");
    createFile("large.txt", 70000);
    listFiles();
    printFreeBlocks(); 

    printf("\nTest 5: Delete file that doesnt exist\n");
    deleteFile("missing.txt");
    listFiles();
    printFreeBlocks();

    printf("\nTest 6: Reclaim all allocated blocks\n");
    deleteFile("test.txt");
    listFiles();
    printFreeBlocks();

    printf("\nTest 7: Maximum number of files\n");
    //Create 10 files
    for (int i = 0; i < MAX_FILES; i++) {

        char filename[256];

        //Generate a unique filename here we use sprintf to do this
        sprintf(filename, "file%d.txt", i);
        createFile(filename, 1024);
        listFiles();
        printFreeBlocks();
    }

    //try to create 11th file
    createFile("extra.txt", 1024);
    listFiles();
    printFreeBlocks();

    printf("\nTest 8: Delete all files\n");
    for (int i = 0; i < MAX_FILES; i++) {

        char filename[256];
        sprintf(filename, "file%d.txt", i);
        deleteFile(filename);
        listFiles();
        printFreeBlocks();
    }


}

# Indexed File-System Simulator

An in-memory C file-system simulator using indexed allocation and a linked list of free disk blocks.

## Features

- Create, delete, and list simulated files
- Index blocks and file information blocks
- Free-block allocation and reclamation
- Duplicate-name, capacity, and size checks
- Demonstration and edge-case scenarios

## Run locally

```sh
make
make run
make clean
```

The driver runs a sequence of allocation, deletion, and boundary scenarios.

## Status and limitations

Simulates block allocation metadata in memory; it is not a mounted filesystem and does not provide persistent file contents.

## Credits

COMPSCI 3SH3 coursework by Alhan Walli and Aryan Minhas. Original comments and collaborator credits are retained.

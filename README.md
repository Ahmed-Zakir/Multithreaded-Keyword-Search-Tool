# Multithreaded Keyword Search Tool

This is a simple Operating Systems project written in C on Kali Linux.

The tool searches for a given keyword inside all files of a selected folder. It uses two POSIX threads to divide the work, where Thread 1 searches the first half of the files and Thread 2 searches the second half.

A mutex lock is used to prevent mixed or garbled output when both threads print results at the same time.

## Features

- Searches all files inside one folder
- Uses 2 POSIX threads
- Splits files between two threads
- Prints matching lines with file name and line number
- Uses mutex for clean thread output
- Shows total matches found
- Shows total time taken

## Technologies Used

- C Programming Language
- POSIX Threads
- Mutex
- File I/O
- Directory Scanning
- GCC Compiler
- Make
- Kali Linux

## How to Compile

```bash
make


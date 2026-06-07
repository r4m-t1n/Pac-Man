# Pac-Man Project

## Introduction

This is a Pac-Man programming project created for the Computer Laboratory course at Ca' Foscari University of Venice. I want to show my deep respect and gratitude to Professor Nicola Prezza and Professor Giulio Ermanno Pibiri for their teaching and guidance throughout this course. 

## Folder Structure

The repository is organized in a simple way to separate the different parts of the code:

* src: This folder contains the main C++ source files that drive the logic of the program (only one file as was requested).
* include: This folder holds the header files defining the classes and functions.
* tests: This folder contains all the unit tests. These tests check if the code works correctly. It also includes example XML files used for testing the parsing logic.

## How to Build

Follow these steps in your terminal to build the project from the main directory:

```bash
mkdir build
cd build
cmake ..
make
```

## How to Run the Tests

After you have successfully built the project, you can run the unit tests to verify that everything functions as expected. 

While still in the build directory, you can run the testing program directly by typing:
```bash
./tests/pacman_tests
```

Alternatively, you can use the command:
```bash
ctest
```

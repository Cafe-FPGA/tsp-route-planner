<h1> Instructions for Running Repository Code </h1>

Before reading further, make sure you have cloned this repository.

This program plans routes through US cities with nearest neighbor and greedy edge then compares their distance and runtime.

For further details, see the [project proposal](docs/Project3a_Proposal.pdf).

<h2> Table of Contents </h2>

- [The Build Process](#the-build-process)
    - [Method 1: Use the makefile](#method-1-use-the-makefile)
        - [Step 1](#step-1)
        - [Step 2](#step-2)
        - [Step 3](#step-3)
    - [Method 2: Use CMake (optimized build)](#method-2-use-cmake-optimized-build)
- [Running the Executable](#running-the-executable)
    - [Choosing a Starting City](#choosing-a-starting-city)
    - [Command Line Arguments](#command-line-arguments)

# The Build Process

## Method 1: Use the makefile

### Step 1

After cloning this repository, open a CLI and navigate to the root directory of the cloned repository.

### Step 2

Use a makefile command such as `make` or `mingw32-make` to initiate the build process.

### Step 3

The built executable will be named **"main.exe"** on Windows, and **"main"** on Mac and Linux. Run this executable in the root directory of the repository.

*Note:* The makefile builds without compiler optimizations and will run noticeably slower than an optimized build. 

## Method 2: Use CMake (optimized build)

From the root directory of the repository:

```
cmake -S . -B build
cmake --build build
```

This builds two executables in `build/`: `Main` (the actual program) and `Tests` (unit tests). Run them from repository root with `build/Main` or `build/Tests`. The first build downloads Catch2, so it needs git and an internet connection.

On Windows with MinGW, you may need `cmake -S . -B build -G "MinGW Makefiles"`.

# Running the Executable

The UI for this project is clear enough as is, so this section will be short. 

*Run the program from the root directory of the repository. It will look for the dataset and save its results using paths relative to that folder.* 

Use `./maindata/usa100k.txt` on Mac and Linux to run the program.

Before running an algorithm, load a dataset (option 1). If you have not chosen a starting city yet, the program will ask you for one.

Runs are saved to `results/runs.csv` and exported images go to `results/` as `.bmp` files.

## Choosing a Starting City

When choosing a starting city, you must address them by a numerical ID, rather than by name. City IDs are the IDs listed in the dataset file. For `usa100k.txt`, they start at 1, so loading N cities gives IDs 1 through N. When setting the starting city, the program shows the first ID it loaded.

## Command Line Arguments

You can also provide the name of the dataset file as well as the number of cities to load as command-line arguments when running the **main.exe** executable. For example, on Windows `main.exe "data/usa100k.txt" 1000` will load 1000 cities from the usa100k.txt file. On Mac and Linux, use `./maindata/usa100k.txt 100`. The number of cities is optional, leaving it out or passing 0 loads every city in the file.
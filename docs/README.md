<h1> Instructions for Running Repository Code </h1>

Before reading further, make sure you have cloned this repository.

<h2> Table of Contents </h2>

- [The Build Process](#the-build-process)
    - [Method 1: Use the makefile](#method-1-use-the-makefile)
        - [Step 1](#step-1)
        - [Step 2](#step-2)
        - [Step 3](#step-3)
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

The built executable will be named **"main.exe"**. Run this executable.




# Running the Executable

The UI for this project is clear enough as is, so this section will be short. Ensure that you have loaded a dataset and have chosen a starting city before running either of the algorithms.

## Choosing a Starting City

When choosing a starting city, you must address them by a numerical ID, rather than by name. City IDs range from 1 to the number of cities loaded from the dataset.

## Command Line Arguments

You can also provide the name of the dataset file as well as the number of cities to load as command-line arguments when running the **main.exe** executable. For example, `main.exe "data/usa100k.txt" 1000` will load 1000 cities from the usa100k.txt file.

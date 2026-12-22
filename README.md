# Board Game DSL

Board Game DSL

## My Contributions
* **Parser & Direct AST Construction**:
  Engineered a unified parser that translates token streams directly into a strongly typed Abstract Syntax Tree without an intermediate parse tree, handling full grammar validation and syntax error reporting
* **Visitor Infrastructure & Stage Interfaces**:
  Designed the AST Visitor pattern and so downstream passes could be developed and integrated independently and established frozen header contracts early on to expose a single clean entry-point call per stage
* **Project Architecture & Core Delivery**:
  Built the complete CLI driver and dependency-injected console I/O layer and led repository and build/test setup

Note: Collaborator names, emails, and course identifiers have been anonymized to protect team privacy and follow academic guidelines

## Prerequisites

Before building the project, ensure you have the following dependencies installed:

* CMake v3.16 or higher
* C++20 or higher
* A valid build system generator

## Building the Project

### 1. Configure the Build

Run the configuration command from the root directory. If you are not using MinGW, replace "MinGW Makefiles" with the appropriate generator.

```bash
cmake -G "MinGW Makefiles" -B build -S .
```

To compile tests, run the following command

```bash
cmake -G "MinGW Makefiles" -B build -S . -DENABLE_TESTS=ON
```

### 2. Compile the Project

```bash
cmake --build build
```

Once the compilation process is finished, the DSL program's executable binary file will be located inside the generated `build` directory, and ready for executing your personal board game.

## Documentation

Before starting, please read the documentation of the DSL.
The language reference is in [`docs/documentation.html`](docs/documentation.html).
To read it, open the html file in a browser.

## Creating and Running your Game

Write a script for the game with the language in any text editor, then save it as a file. 

Then, in the terminal, pass the file's path to the built executable as follows.

```bash
./build/cli.exe <path/to/file> <seed>
```
On macOS and Linux, the executable is `./build/cli`, without `.exe`.

<seed> is optional, and if left empty will use a random seed.

The current version of the game is viewed and played in the terminal. Players can answer questions, such as the number of players or which option to choose, by typing a number and pressing `Enter`.



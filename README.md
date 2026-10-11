# Board Game DSL

Board Game DSL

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

## Running the Application

Once the compilation process is finished, your executable binary file will be located inside the generated `build` directory:

CLI:
```bash
./build/cli.exe "path/to/file"
```

Tests:
```bash
./build/run_tests.exe
```

## Documentation

The language reference is in [`docs/documentation.html`](docs/documentation.html).
To read it, clone the repository and open the file in a browser.

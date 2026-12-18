# Lesson 1
File main.cpp contains a small harishree program that writes a string to console. 
To compile
```bash
$ clang++ main.cpp
```
To run
```bash
$ ./a.out
```

Turning your C++ source code into a runnable program happens in four main stages: preprocessing, compilation, assembly, and linking.
Lets pause the compilation process after preprocessing and inspect the output. 
```bash
$ clang++ -E main.cpp -o main.preprocessed.cpp
```

This will expand headers (swaps out #define constants and evaluates #if conditional blocks.)

The next step is compilation. Preprocessed cpp code is translated into low level assembly language specific to CPU arch.
In this stage syntax and type checking is done. Optimization is also done.
```bash
$ clang++ -S main.preprocessed.cpp -o main.s
```

The next step is assembling. The assembler converts the human readable assembly instructions into raw binary machine code that CPU can execute.
The output is object file ending in .o on macOS/Linux or .obj on windows)
At this point, the file still has placeholders for functions defined in other files or external libraries.
```bash
$ clang++ -c main.s -o main.o
```

The next stage is linking. The linker stitches everything into our final excutable program by combining files (it merges multiple .o files if needed)
and connecting libraries (it links our code to pre-compiled code from cpp std lib or 3rd party libs). If we declare a function or variable but forget
to define it anywhere, the linker fails with an "undefined reference" or "undefined symbol" error.
```bash
$ clang++ main.0 -o main
```


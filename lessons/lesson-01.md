# 01 · First program and the build pipeline


Compile, link, and execute a C++ program with a standard library header.

## How it works

A hosted program starts in `int main()`. `#include <iostream>` supplies declarations for the stream library, and `std::cout` names an object in namespace `std`. `<<` inserts data into the stream, and a newline ends the visible line.

The compiler translates one source file and its included headers into an object file. The linker combines objects and libraries, resolves external names, and creates the executable. Try `g++ -std=c++20 -c examples/01.cpp -o hello.o` followed by `g++ hello.o -o hello` to see the two steps.

## Run the example

[Source file](../examples/01.cpp)

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic -pthread examples/01.cpp -o lesson
./lesson
```


```cpp
#include <iostream>

int main() {
    std::cout << "Hello, C++!\n";
}
```


### Expected output

```text
Hello, C++!
```


## Trace the result

The string and newline are inserted in order. Reaching the end of main is equivalent to returning zero, a successful exit status.

## A mistake to debug

A missing semicolon is a compile failure. A declared function with no linked definition may compile and fail later at link time. Read the first diagnostic and identify its stage.

## Try it

Print the area of a small rectangle using two variables.

[Practice problem P01](../practice/questions.md#p01)

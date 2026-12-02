# C++ Programming from Basics to Advanced


Learn modern C++ from the first build through containers, resource ownership, templates, concurrency, and a tested capstone.

[Read the public tutorial website](https://chirag711.github.io/cpp-language-complete-tutorial/)

## Setup and verification

Install a C++20 compiler such as GCC or Clang and Python 3.11 or newer for the verification and site tools. On Windows, commands work in MSYS2 UCRT64 with GCC installed. In PowerShell, use an `.exe` output name and launch it with `./`.

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic examples/01.cpp -o hello
./hello
```


From the repository root, run `python tools/check.py` to verify the examples, solutions, and capstone. Run `python tools/build_site.py` after editing source content.

## Course map

1. [First program and the build pipeline](lessons/lesson-01.md)

2. [Types, expressions, and checked arithmetic](lessons/lesson-02.md)

3. [Conditions, loops, and invariants](lessons/lesson-03.md)

4. [Functions, references, and recursion](lessons/lesson-04.md)

5. [Arrays, vectors, and spans](lessons/lesson-05.md)

6. [Strings, string views, and full parsing](lessons/lesson-06.md)

7. [Pointers, ownership, and RAII](lessons/lesson-07.md)

8. [Classes, invariants, and composition](lessons/lesson-08.md)

9. [Collections and iterator validity](lessons/lesson-09.md)

10. [Algorithms, lambdas, and ordering](lessons/lesson-10.md)

11. [Templates, concepts, and compile-time checks](lessons/lesson-11.md)

12. [Move semantics and value categories](lessons/lesson-12.md)

13. [Errors, streams, and exception guarantees](lessons/lesson-13.md)

14. [Ranges, views, and composition](lessons/lesson-14.md)

15. [Searching, graphs, and complexity](lessons/lesson-15.md)

16. [Threads, locks, and atomics](lessons/lesson-16.md)

17. [Testing, diagnostics, and interfaces](lessons/lesson-17.md)

18. [Runtime polymorphism and type-safe variants](lessons/lesson-18.md)

19. [Binary data, byte order, and representation](lessons/lesson-19.md)


## Practice and project

- [20 logic-building questions](practice/questions.md)

- [Worked answers and solution code](practice/solutions.md)

- [Inventory ledger capstone](project/README.md)

- [Official language reference](https://isocpp.org/get-started)

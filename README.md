*This project has been created as part of the 42 curriculum by livliege.*

# C++ Modules (CPP 00 – 09)

![modules](https://img.shields.io/badge/modules-10%2F10%20passed-brightgreen)

My solutions to the ten C++ modules of the Codam (42) core curriculum: from classes and memory to inheritance, polymorphism, exceptions, casts, templates and the STL. Every exercise compiles with `c++ -Wall -Wextra -Werror`: modules 00–04 with `-std=c++98`, module 05 with `-std=c++11` and modules 06–09 with `-std=c++20`.

## Modules

| Module | Topics | Exercises | Score |
|---|---|---|---|
| [**00**](module_00) | namespaces, classes, member functions, `iostream`, `static`, `const` | `megaphone`, a phonebook, recreating a lost `Account.cpp` from its header and log | ![](https://img.shields.io/badge/-100-brightgreen) |
| [**01**](module_01) | memory allocation (`new`/`delete`), references, pointers to members, `switch` | zombies on the stack and the heap, `HumanA`/`HumanB` with a `Weapon` (reference vs pointer), a `sed`-like file replacer, `Harl` and his complaint levels | ![](https://img.shields.io/badge/-100-brightgreen) |
| [**02**](module_02) | ad-hoc polymorphism, operator overloading, Orthodox Canonical Form | a `Fixed` point number class with conversions, comparison and arithmetic operators | ![](https://img.shields.io/badge/-80-yellowgreen) |
| [**03**](module_03) | inheritance | `ClapTrap`, and `ScavTrap` and `FragTrap` that inherit from it | ![](https://img.shields.io/badge/-80-yellowgreen) |
| [**04**](module_04) | subtype polymorphism, abstract classes, interfaces, deep copies | `Animal`, `Dog` and `Cat` with virtual functions (and a `WrongAnimal` without them), a `Brain` that has to be deep-copied, an abstract `AAnimal` | ![](https://img.shields.io/badge/-80-yellowgreen) |
| [**05**](module_05) | repetition and exceptions | a `Bureaucrat` with grades that throws exceptions, `Form`s to sign and execute, and an `Intern` who creates forms | ![](https://img.shields.io/badge/-80-yellowgreen) |
| [**06**](module_06) | C++ casts (`static_cast`, `reinterpret_cast`, `dynamic_cast`) | a `ScalarConverter` (char / int / float / double), a `Serializer` (pointer ↔ integer), identifying a real type at runtime | ![](https://img.shields.io/badge/-100-brightgreen) |
| [**07**](module_07) | templates | `swap`/`min`/`max` function templates, `iter`, an `Array` class template | ![](https://img.shields.io/badge/-100-brightgreen) |
| [**08**](module_08) | templated containers, iterators, algorithms | `easyfind`, a `Span` class (shortest and longest distance), `MutantStack` (an iterable `std::stack`) | ![](https://img.shields.io/badge/-100-brightgreen) |
| [**09**](module_09) | the STL | a `BitcoinExchange` that reads a price database (`std::map`), an `RPN` calculator (`std::stack`), and `PmergeMe`: the Ford-Johnson merge-insertion sort with `std::vector` and `std::deque` | ![](https://img.shields.io/badge/-100-brightgreen) |

`module_09/ex03` is an improved version of `PmergeMe`: the binary search only looks at the part of the sorted chain where the value can end up, which is closer to the original Ford-Johnson algorithm and needs fewer comparisons. See [`module_09/ex02/README.md`](module_09/ex02/README.md) and [`module_09/ex03/README.md`](module_09/ex03/README.md).

## Instructions

Every exercise is a separate program with its own Makefile:

```sh
cd module_04/ex01
make            # builds the exercise
./<program>     # the program name is NAME in the Makefile
make fclean     # removes the object files and the program
```

A few examples:

```sh
cd module_00/ex00 && make && ./megaphone "shhhhh... I think the students are asleep..."
cd module_09/ex01 && make && ./RPN "8 9 * 9 - 9 - 9 - 4 - 1 +"
cd module_09/ex00 && make && ./btc input.txt
cd module_09/ex02 && make && ./PmergeMe 3 5 9 7 4
```

## What I learned

- **Thinking in objects:** classes, encapsulation, constructors and destructors, and the **Orthodox Canonical Form** (default constructor, copy constructor, copy assignment operator, destructor).
- **Memory in C++:** `new`/`delete`, stack vs heap, references vs pointers, and why a class that owns memory needs a **deep copy**.
- **Inheritance and polymorphism:** virtual functions and destructors, abstract classes, and what goes wrong without `virtual` (the `WrongAnimal` example).
- **Exceptions:** throwing and catching custom exception classes instead of returning error codes.
- **Casts:** when to use `static_cast`, `reinterpret_cast` and `dynamic_cast`, and how to detect a type at runtime.
- **Templates:** writing functions and classes that work for any type.
- **The STL:** choosing the right container (`vector`, `deque`, `list`, `map`, `stack`), iterators and `<algorithm>`.
- **Algorithms:** reverse Polish notation with a stack, and the Ford-Johnson merge-insertion sort with the Jacobsthal insertion order.

## Resources

- [My notes](NOTES.md): fixed-point numbers (module 02) and when to use which C++ cast (module 06)
- [cplusplus.com reference](https://cplusplus.com/reference/) (C++98 friendly) and [cppreference.com](https://en.cppreference.com/w/cpp)
- [LearnCpp.com](https://www.learncpp.com/): classes, inheritance, virtual functions, templates
- [The rule of three (cppreference)](https://en.cppreference.com/w/cpp/language/rule_of_three)
- [Fixed-point arithmetic (Wikipedia)](https://en.wikipedia.org/wiki/Fixed-point_arithmetic) and [Berkeley notes on fixed-point numbers](https://inst.eecs.berkeley.edu/~cs61c/sp06/handout/fixedpt.html)
- [Reverse Polish notation (Wikipedia)](https://en.wikipedia.org/wiki/Reverse_Polish_notation)
- [Merge-insertion sort / Ford-Johnson (Wikipedia)](https://en.wikipedia.org/wiki/Merge-insertion_sort)
- [Jacobsthal numbers (Wikipedia)](https://en.wikipedia.org/wiki/Jacobsthal_number)

**AI usage:** this README was written with help from Claude (AI) after the project was finished. Claude also turned my original, rather chaotic notes into the summary in [NOTES.md](NOTES.md).

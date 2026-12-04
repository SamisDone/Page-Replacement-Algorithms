<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/media/banner-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="docs/media/banner-light.svg">
    <img alt="Page Replacement. FIFO, LRU and Optimal, traced one reference at a time." src="docs/media/banner-light.svg" width="880">
  </picture>
</p>

<p align="center">
  Three page replacement algorithms from operating systems, written in C++: First In First Out, Least Recently Used and Optimal. Give each one a page reference string and a number of frames, and it prints the frames after every reference, marks each hit or page fault, and counts the faults.
</p>

<p align="center">
  <img alt="C++17" src="https://img.shields.io/badge/C%2B%2B-17-15181c?style=flat-square">
  <img alt="Standard library only" src="https://img.shields.io/badge/dependencies-none-15181c?style=flat-square">
  <img alt="3 algorithms" src="https://img.shields.io/badge/algorithms-FIFO%20%C2%B7%20LRU%20%C2%B7%20Optimal-b45309?style=flat-square">
  <a href="LICENSE"><img alt="MIT License" src="https://img.shields.io/badge/license-MIT-15181c?style=flat-square"></a>
</p>

## The algorithms

| File | Algorithm | Evicts | Data structures |
|---|---|---|---|
| [`fifopagereplacement.cpp`](fifopagereplacement.cpp) | First In, First Out | The page that has been in memory longest | A set for lookup and a queue for arrival order |
| [`lru.cpp`](lru.cpp) | Least Recently Used | The page whose last use is furthest in the past | A linked list in order of use plus a hash map into it, so each reference is O(1) |
| [`optimal.cpp`](optimal.cpp) | Optimal (Bélády's) | The page whose next use is furthest in the future | A forward scan of the rest of the reference string |

Optimal needs to know the future, so no real operating system can run it. It is here as the lower bound: no algorithm can have fewer faults on the same input.

## Example

The reference string used in most operating systems textbooks, with 3 frames:

```
7 0 1 2 0 3 0 4 2 3 0 3 2 1 2 0 1 7 0 1
```

| Algorithm | Page faults | Hits |
|---|---|---|
| FIFO | 15 | 5 |
| LRU | 12 | 8 |
| Optimal | 9 | 11 |

The start of the LRU trace, where the frames are listed from least to most recently used:

```
Page    Frames          Status
------------------------------
   7      7  -  -       Page Fault
   0      7  0  -       Page Fault
   1      7  0  1       Page Fault
   2      0  1  2       Page Fault
   0      1  2  0       Hit
   3      2  0  3       Page Fault
   0      2  3  0       Hit
   4      3  0  4       Page Fault
...
Total Page Faults = 12
```

## Build and run

Any C++17 compiler works. Each algorithm is its own program:

```sh
git clone https://github.com/SamisDone/Page-Replacement-Algorithms.git
cd Page-Replacement-Algorithms
g++ -std=c++17 -O2 -o lru lru.cpp
./lru
```

Each program asks for the length of the reference string, the string itself (space-separated) and the number of frames. To feed the example above in one go:

```sh
printf '20\n7 0 1 2 0 3 0 4 2 3 0 3 2 1 2 0 1 7 0 1\n3\n' | ./lru
```

The FIFO trace always draws four frame columns and fills the unused ones with `-`.

`solution.cpp` is an unrelated practice problem and not part of the project.

## License

[MIT](LICENSE)

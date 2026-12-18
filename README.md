# Lines of Code Counter v0.6

[![Build status](https://github.com/karnkaul/locc/actions/workflows/ci.yml/badge.svg)](https://github.com/karnkaul/locc/actions/workflows/ci.yml)

`locc` prints a small report summarising the counts of lines of code, given a path.

> [!IMPORTANT]
> Since v0.6, CI no longer builds for Windows, as the project now requires support for `import std`. As of 2026-12-18 only Clang 23+ with libstdc++ reliably builds such code. Consequently, releases only contain Linux builds.

## Usage

Syntax:

```
locc [OPTIONS...] [PATH]
```

## Output

Examples of output:

Linux kernel (40 million lines counted)

```
+-------------------------------------------------------------------------+
| Category     |  Files |      Lines |       Code |  Comments |     Empty |
---------------------------------------------------------------------------
| C source     | 37,726 | 27,087,508 | 20,171,832 | 3,010,943 | 3,904,733 |
| C/C++ header | 27,269 | 11,178,720 |  8,713,001 | 1,659,611 |   806,108 |
| YAML         |  5,972 |    688,483 |    549,740 |    27,372 |   111,371 |
| JSON         |  1,055 |    616,941 |          0 |         0 |         2 |
| Shell        |  1,258 |    233,338 |    162,038 |    29,866 |    41,434 |
| Rust         |    568 |    210,554 |    132,182 |    60,033 |    18,339 |
| Python       |    456 |    135,667 |    105,999 |     7,801 |    21,867 |
| Makefile     |  3,231 |     88,318 |     61,522 |    13,548 |    13,248 |
| XML          |     32 |     26,348 |     23,109 |     1,722 |     1,517 |
| Config       |     42 |      4,388 |      1,037 |     2,738 |       613 |
| C++ source   |      5 |      2,412 |      1,949 |       107 |       356 |
| Markdown     |      9 |        679 |        514 |         3 |       162 |
| CSS          |      4 |        416 |        244 |       100 |        72 |
| C++ header   |      2 |        125 |         59 |        47 |        19 |
| HTML         |      2 |         34 |         25 |         5 |         4 |
| Ruby         |      1 |         29 |         25 |         0 |         4 |
| CMake        |      2 |         19 |          7 |        10 |         2 |
---------------------------------------------------------------------------
| Totals       | 77,634 | 40,273,979 | 29,923,283 | 4,813,906 | 4,919,851 |
+-------------------------------------------------------------------------+

127.69s user 1.43s system 2264% cpu 5.701 total
```

This repo

```
$ ./locc --log-level=info --sort-by=Category
[I] [locc::Agent/00] locc v0.6.1 (threads: 24) [09:28:11] [agent.cpp:9]
[I] [locc::Agent/00] Counted 27 files in 16ms [09:28:11] [agent.cpp:59]
+-------------------------------------------------------+
| Category   | Files | Lines |  Code | Comments | Empty |
---------------------------------------------------------
| C++ module |     6 |   342 |   226 |       36 |    80 |
| C++ source |     9 | 1,141 |   963 |        5 |   173 |
| CMake      |     5 |    98 |    78 |        0 |    20 |
| JSON       |     3 |   414 |   414 |        0 |     0 |
| JSONC      |     1 |    16 |    16 |        0 |     0 |
| Markdown   |     1 |   118 |    92 |        0 |    26 |
| Shell      |     1 |    20 |    13 |        1 |     6 |
| YAML       |     1 |     9 |     9 |        0 |     0 |
---------------------------------------------------------
| Totals     |    27 | 2,158 | 1,811 |       42 |   305 |
+-------------------------------------------------------+
```

### Options

`locc` supports a few options, as of v0.6.1:

```
$ ./locc --help
Usage: locc [OPTION]... [PATH]

OPTIONS
  -e, --exclude
        comma-separated list of exclude substrings
  -t, --threads
        number of threads
  -s, --sort-by
        sort by (column name)
  -d, --max-depth
        max depth when recursing directories
  -r, --rulesets
        path to custom Rulesets JSON
      --no-excludes
        remove built-in exclude substrings
  -l, --log-level
        log level [error|warn|info]
  -p, --print-rulesets
        print default Rulesets and exit
      --version
        display version and exit
      --help
        display this help and exit

ARGUMENTS
  PATH
        path to file/directory
```

### Custom Specification

The schema for a custom specification JSON is provided [here](./schema.json).

## Building

Use CMake and a preset / generator of your choice.

### Requirements

- Desktop OS (`int main()` entrypoint)
- CMake 4.5+
  - Generator with `import std` support
- C++23 compiler (and stdlib)

## Contributing

Pull requests are welcome.

## External Dependencies

* [klib](https://github.com/karnkaul/klib)
* [djson](https://github.com/karnkaul/djson)

[**Original Repository**](https://github.com/karnkaul/locc)

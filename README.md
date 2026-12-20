# CCC — Count Characters? No, Count Words, Lines, and Bytes!

A lightweight command-line utility written entirely in C.

## Table of Contents

- [Overview](#overview)
- [Requirements](#requirements)
- [Installation](#installation)
  - [Automatic Installation](#automatic-installation)
  - [Manual Installation](#manual-installation)
- [Flags](#flags)
  - [Flag Combinations](#flag-combinations)
- [Return Values](#return-values)
- [Make Commands](#make-commands)
- [Help Menu](#help-menu)
- [Extra Features](#extra-features)
- [License](#license)

## Overview

CCC allows you to count the number of lines, words, and bytes contained in a file or a collection of files.

For instance, suppose `main.txt` contains:

```text
Hello World

Hi World!
```

Running CCC on this file produces the following output:

```bash
$ ccc main.txt
File: main.txt
Total Lines: 3
Total Words: 4
Total Bytes: 23
$
```

You can also pass multiple files to CCC at once:

```bash
$ ccc src/*
File: src/file.c
Total Lines: 155
Total Words: 373
Total Bytes: 3147

File: src/help.c
Total Lines: 71
Total Words: 180
Total Bytes: 1607

File: src/main.c
Total Lines: 52
Total Words: 115
Total Bytes: 1197

File: src/parser.c
Total Lines: 120
Total Words: 275
Total Bytes: 2607

File: src/utils.c
Total Lines: 159
Total Words: 377
Total Bytes: 3272
```

## Requirements

- A C23-compatible compiler.
- Git (for cloning the repository).
- Python (to setup)
- GNU Make (for convenient building and installation, although you can compile the program manually).
- A POSIX-compatible environment. Windows may also work, but CCC is primarily intended for POSIX systems.

## Installation

You can install CCC either automatically or manually.

### Automatic Installation

```bash
$ git clone https://github.com/yok1rai/ccc.git
$ cd ccc
$ python3 ./setup.py # or 'python ./setup.py' depending on the environment 
$ make && make install
```

### Manual Installation

```bash
$ git clone https://github.com/yok1rai/ccc.git
$ cd ccc
$ cp ./metadata/info.json /home/yok1rai/.local/share/ccc/ccc.json
$ gcc -Wall -Wextra -Wpedantic -Wshadow -Wconversion \
    -O2 -std=c23 -Iinclude -lm src/*.c -o ccc
$ sudo install -Dm755 ./ccc /usr/local/bin/ccc
```

## Flags

CCC provides several useful command-line flags.

Each flag consists of exactly one character following a hyphen (`-`). CCC's argument parser treats arguments beginning with `-` as options and all remaining arguments as filenames.

| Flag | Title | Description |
|:---:|:---|:---|
| `-l` | Line | Display the line count. |
| `-w` | Word | Display the word count. |
| `-b` | Byte | Display the byte count. |
| `-f` | Force | Suppress error messages and continue processing. |
| `-h` | Help | Display the help menu. |
| `-I` | Ignore | Display error messages but continue processing. |

> If none of `-l`, `-w`, or `-b` is specified, CCC displays all three statistics by default.

For example:

```bash
$ ccc main.txt -l
File: main.txt
Total Lines: 3

$ ccc -w -b main.txt
File: main.txt
Total Words: 4
Total Bytes: 23

$ ccc main.b main.txt
File "main.b" not found
$ echo $?
1

$ ccc main.b -I main.txt
File "main.b" not found

File: main.txt
Total Lines: 3
Total Words: 4
Total Bytes: 23
$ echo $?
0

$ ccc main.b main.txt -f
File: main.txt
Total Lines: 3
Total Words: 4
Total Bytes: 23
$
```

## Flag Combinations

You can combine multiple flags into a single argument. CCC's argument parser is specifically designed to iterate through each character and activate the corresponding option.

For example, `-wl` is equivalent to passing `-w -l`.

```bash
$ ccc main.txt -wl
File: main.txt
Total Lines: 3
Total Words: 4
$
```

If a filename starts with `-`, you can place it after `--`. This tells CCC to stop parsing options and treat all subsequent arguments as filenames.

```bash
$ ccc -a.txt
Usage: <command> [files...]
$ echo $status
1

$ ccc -- -a.txt
File: -a.txt
Total Lines: 1
Total Words: 1
Total Bytes: 3
$
```

## Return Values

| Value | Meaning |
|:---:|:---|
| `0` | Success |
| `1` | Failure |
| `3` | Unexpected failure |

## Make Commands

CCC provides several Make targets to simplify development and installation.

- **Default:** Build and link the project.
- **build:** Compile all source files and place their object files under `make/obj`.
- **link:** Link all object files and create the executable under `make/` using the project name.
- **run:** Execute the compiled program. You can pass command-line arguments using `ARGS`, for example: `make run ARGS="main.c"`.
- **install:** Install the executable to `/usr/local/bin/ccc`.
- **uninstall:** Remove the installed executable.
- **clean:** Remove the build directory.

## Help Menu

You can access the help menu using the `-h` flag.

```bash
$ ccc -h
ccc by yok1rai, version v1.0.0 licensed under MIT

Usage: ccc [Options] (Files)

Arguments:
-l     Read line count
-w     Read word count
-b     Read byte count
-h     Display the help message
-f     Suppress errors and continue processing
-I     Display errors but continue processing
--     Stop parsing options (useful if a filename starts with '-')
```

> Submenus are planned for future releases.

## Extra Features

### 1. Reading from Standard Input

CCC can read filenames from standard input (`stdin`).

```bash
$ echo "main.txt" | ccc
File: main.txt
Total Lines: 3
Total Words: 4
Total Bytes: 23
```

### 2. Treating Standard Input as Filenames

When reading from `stdin`, CCC treats the input as filenames rather than command-line options.

For example, an argument such as `-l` received through `stdin` is treated as a filename, not a flag.

```bash
$ echo "main.txt -l" | ccc
File: main.txt
Total Lines: 3
Total Words: 4
Total Bytes: 23
File "-l" not found
```

## License

CCC is licensed under the [MIT License](./LICENSE).

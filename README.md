# libTeer

library for working with ustar archives

current version: v0.8.5

**Note:**

This library is a hobby project and not intended for use in serious projects.

## Installation

**Arch Linux:**
```bash
wget https://raw.githubusercontent.com/Delfi-CH/libTeer/refs/heads/main/pkg/PKGBUILD
makepkg -si
```

**Other platforms:**

See [https://github.com/Delfi-CH/libTeer#building](https://github.com/Delfi-CH/libTeer#building)

## Features:

**Operations:**

- [x] Creating archives
- [x] Unpacking archives
- [x] Appending to archives
- [x] Merging archives
- [x] List the contents of an archive
- [x] Extract specific files from an archive
- [x] Delete specific files from an archive
- [ ] Operations on files and on data in memory

**(De)Compression:**

- [x] gzip
- [x] xz/lzma
- [x] bz2
- [x] zstd

## Known issues / Limitations

- Paths can only be 255 characters long. This is a limitation of the ustar format.
- No (current) explicit support for GNU TAR (old and new), original UNIX V7 and PAX archive formats.

## Usage

### Basic examples

#### Unpacking
```c
#include <libTeer.h>
#include <stdio.h>

int main(int argc, char **argv) {

    char *program_name = argv[0];
    char *tarfile = argv[1];
    char *output_directory = argv[2];

    if (argc < 3) {
        printf("usage: %s <input.tar> <output>\n", program_name);
        return 1;
    }

    printf("unpacking %s to %s\n", tarfile, output_directory);
    libTeer_unpack(tarfile, output_directory, AUTO_COMPRESSION);
    printf("done\n");
    return 0;
}
```

## Building

This project uses [nob.h (github.com/tsoding/nob.h)](https://github.com/tsoding/nob.h) as it's build system.

### Linux

#### Requirements

- gcc/clang

**For compression:** 

- zlib-dev
- liblzma-dev
- libbz2-dev
- libzstd-dev

**For building a static library with compression:**

- wget
- GNU make
- cmake

#### Quickstart

1. Install the required packages

**Ubuntu 26.04:**

```bash
sudo apt update && sudo apt install build-essential git zlib1g-dev liblzma-dev libbz2-dev libzstd-dev 
```

**Debian 13:**

```bash
sudo apt update && sudo apt install build-essential git zlib1g-dev liblzma-dev libbz2-dev libzstd-dev 
```

**Fedora 45:**

```bash
sudo dnf install gcc make git zlib-devel xz-devel bzip2-devel libzstd-devel
```

**Arch Linux:**

```bash
sudo pacman -S base-devel zlib xz bzip2 zstd
```

2. Build the project

```bash
git clone https://github.com/Delfi-CH/libTeer.git
cd libTeer
cc nob.c -o nob && ./nob
```

#### Build options

```
Usage: ./nob [OPTIONS] [--] [ARGS]
OPTIONS:
    --help
        Print this message and exit.
    --clean
        Clean the source tree.
    --test
        Build and run tests.
    --install
        Install the library.
    --enable-compression
        Build the library with compression.
        Default: true
    --disable-compression
        Build the library without compression.
    --enable-shared
        Build a shared library.
        Default: true
    --disable-shared
        Dont build a shared library.
    --enable-static
        Build a static library.
        Default: true
    --disable-static
        Dont build a static library.
    --version <str>
        Set the version string
        Default: git
    --cc <str>
        What C Compiler to use.
        Default: cc
    --ar <str>
        What archiver to use.
        Default: ar
    --destdir <str>
        Where to install the library.
        Default: /
    --prefix <str>
        Prefix for the system library directory.
        Default: usr/
    --libdir <str>
        System library directory.
        Default: lib/
    --cflags <str> ... --cflags <str> ...
        Additional Flags passed to the C Compiler
```

### Windows (mingw)

#### Requirements

- mingw

**For compression:** 

- zlib-dev
- liblzma-dev
- libbz2-dev
- libzstd-dev

**For building a static library with compression:**

- wget
- GNU make
- cmake

#### Building the project

```bash
git clone https://github.com/Delfi-CH/libTeer.git
cd libTeer
cc nob.c -o nob-mingw -DTARGET_MINGW && ./nob-mingw --cc x86_64-w64-mingw32-gcc --ar x86_64-w64-mingw32-ar
```

## License

Unless stated otherwise, all code in this Repository is licensed under the GNU Lesser General Public License Verion 2.1.

Code in the examples directory is licensed under the MIT License

Code in the pkg directory are licensed under the BSD Zero Clause License (0BSD).

Files in `include/thirdparty`, `thirdparty`, `zlib-1.3.2`, `bzip2-1.0.8`, `xz-5.8.4` and `zstd-1.5.7` are under their respective license (see below).

### Dependencies

- nob.h (include/thirdparty/nob.h):

    Copyright (c) 2024 Alexey Kutepov

    nob.h is available under the MIT license or Public Domain [(www.unlicense.org)](https://www.unlicense.org).

- flag.h (include/thirdparty/flag.h):

    Copyright (c) 2021 Alexey Kutepov

    flag.h is licencesed under the MIT license.

- zlib (libz)

    (C) 1995-2026 Jean-loup Gailly and Mark Adler

    zlib is licensed under the zlib license.

- xz-utils (liblzma)

    Copyright (C) The XZ Utils authors and contributors

    liblzma is licensed under the BSD Zero Clause License (0BSD).

- bzip2 (libbz2)

    Copyright (C) 1996-2019 by Julian Seward.
    
    libbz2 is licensed under the bzip license, a modified version of the BSD Four Clause License (4BSD)

- zstd (libzstd)

    Copyright (c) Meta Platforms, Inc. and affiliates. All rights reserved.

    libzstd is available under the BSD Three Clause License (3BSD) or the General Public License Verion 2
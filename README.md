# CLI File Search Utility (`findfile`)

A command-line utility written in C++ for Linux/UNIX that searches a directory for files and directories whose names contain — or exactly match — a target string.

## Features
- Substring search by default; exact-name matching with `-x`
- Optional recursive traversal of subdirectories with `-r`
- Searches the current working directory when no directory is given
- Argument and switch validation with usage messages
- `errno`-based error handling for permission denied (`EACCES`), missing directory (`ENOENT`), and not-a-directory (`ENOTDIR`) cases
- Directory matches are printed with a trailing `/`

## Tech Stack
C++ · Linux/UNIX · POSIX directory APIs (`opendir` / `readdir` / `closedir`, `dirent.h`)

## Build
```bash
g++ -o findfile findfile.cc
```

## Usage
```bash
./findfile [-r] [-x] target [directory]
```

| Command | What it does |
|---|---|
| `./findfile report` | Names containing `report` in the current directory |
| `./findfile -r report` | Same, searching subdirectories recursively |
| `./findfile -r -x report.txt` | Exact name `report.txt`, recursively |
| `./findfile report docs` | Names containing `report` in `docs/` |

Example:
```bash
$ ./findfile -r report
./report-final.txt
./report.txt
./docs/report-draft.txt
```

## What I Learned
Working directly with POSIX filesystem APIs, recursive directory traversal, command-line argument parsing, and giving users specific, actionable error messages instead of generic failures.

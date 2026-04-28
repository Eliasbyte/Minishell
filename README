Minishell – Unix Shell

## Overview

Minishell is a custom Unix command interpreter written in C, developed as part of the Epitech curriculum.
It reproduces the behavior of a standard shell by executing commands, managing processes, and interpreting complex command lines.

The project progressively extends a basic shell implementation to support advanced parsing and command execution features.

---

## Features

* Execution of system commands using PATH resolution
* Support for absolute and relative paths
* Built-in commands:
  * cd
  * setenv
  * env
  * exit
* Environment variable handling (copy and restoration)
* Interactive prompt-based shell
* Command chaining using separators (`;`)
* Pipes between commands (`|`)
* Process management using fork and execve
* Inter-process communication using pipes
* File descriptor manipulation (dup, dup2)
* Command line parsing with operator priority management
* Exit status propagation consistent with Unix behavior

---

## Technical concepts

* Unix process management (fork, execve, wait)
* Environment variable handling
* Command parsing and tokenization
* File descriptor manipulation
* Inter-process communication
* Shell behavior reproduction

---

## Compilation
make
```

Available rules:

make clean
make fclean
make re
```

---

## Usage

./mysh
```

Examples:

pwd
cd test
ls -l

ls -l ; pwd
ls | wc -l
cat file > output.txt

---

## Exit status

The shell returns the same exit status as the last executed command, following standard Unix shell behavior.

---

## Error handling

* Errors are written to standard error output
* Exit code 84 is returned in case of critical failure

---

## Author

Elias – Epitech student

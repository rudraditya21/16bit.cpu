# 16-bit CPU Emulator

A small C project that emulates a custom 16-bit CPU and includes a tiny assembler.

## Build

```bash
make
```

## Run

```bash
make run
```

## Clean

```bash
make clean
```

## Notes

- The compiler includes the project root (`-I.`), so includes like `#include <include/cpu.h>` resolve correctly.
- Default compiler flags: `-Wall -Wextra -std=c11`.

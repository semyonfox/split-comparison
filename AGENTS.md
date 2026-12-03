# AGENTS.md

attribution: off

Single-file C11 CLI in `SplitsCompare.c`. Tests in `tests/test_cli.py` build the binary with GCC and drive it with synthetic stdin.

## Checks

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror SplitsCompare.c -o splitscompare
python3 tests/test_cli.py
```

CI runs the same tests on every push to main and every PR.

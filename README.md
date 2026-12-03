# Split Comparison

Compare cumulative swim times from two races. The program prints both races in seconds and the time between consecutive distance marks.

## Build

Use a C11 compiler. For example, with GCC:

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic SplitsCompare.c -o splitscompare
./splitscompare
```

On Windows, run `cl /W4 SplitsCompare.c` in a Visual Studio Developer Command Prompt, then run `SplitsCompare.exe`. There is no committed Visual Studio solution or project file.

## Usage

Enter a positive event distance and split interval in metres. The distance must divide evenly by the interval, and each race can have at most 60 split marks. Enter a cumulative time for each mark as `mm.ss.hh`, where `ss` is 00 to 59 and `hh` is hundredths. For example, enter `0.28.50` for 28.50 seconds and `1.20.33` for 1 minute 20.33 seconds. A short form like `28.50` is rejected so it can't be read as 28 minutes by mistake.

The program asks again after an invalid time or a time earlier than the previous mark. Spaces around an answer and Windows line endings are ignored. If input ends before both races are complete, it exits without printing a comparison.

A 100 m race with 50 m marks looks like this in a terminal:

```text
-------- Comparing Splits ---------
------ Created by Semyon Fox ------

Enter event distance (m):
100

Enter split interval (e.g., 50 for splits every 50m):
50
----- Event 1 -----
Please enter your time for split 1 (mm.ss.hh): 0.28.50
Please enter your time for split 2 (mm.ss.hh): 0.57.00
----- Event 2 -----
Please enter your time for split 1 (mm.ss.hh): 0.29.00
Please enter your time for split 2 (mm.ss.hh): 0.58.20

---- Split Times ----

---- Event 1 ----               ---- Event 2 ----
Split 1: 28.50          Split 1: 29.00
                +28.50 seconds                  +29.20 seconds
Split 2: 57.00          Split 2: 58.20
```

The columns are tab-separated, so spacing depends on your terminal's tab width.

The printed difference below a row is the time from that mark to the next mark within the same race.

## Tests

Run `python3 tests/test_cli.py` from the repository root. The tests compile the C file with GCC and use synthetic stdin only. CI runs them on every push to main and every PR.

## License

MIT

#include <limits.h>
#include <stdio.h>

#define MAX_SPLITS 60

// return 0 at EOF, 1 for a complete line, 2 for a line that was too long or held a NUL
// surrounding blanks and a CRLF ending are dropped so pasted input still parses
static int readLine(char *buffer, size_t size) {
    size_t length = 0;
    int invalid = 0;
    int next;
    while ((next = getchar()) != '\n' && next != EOF) {
        if (length == 0 && (next == ' ' || next == '\t')) {
            continue;
        }
        if (next == '\0' || length + 1 >= size) {
            invalid = 1;
        } else {
            buffer[length++] = (char)next;
        }
    }
    if (next == EOF && length == 0 && !invalid) {
        return 0;
    }
    while (length > 0 && (buffer[length - 1] == ' ' || buffer[length - 1] == '\t' || buffer[length - 1] == '\r')) {
        length--;
    }
    buffer[length] = '\0';
    return invalid ? 2 : 1;
}

static int parseNumber(const char **cursor, int maximum, int *number) {
    int value = 0;
    const char *start = *cursor;
    while (**cursor >= '0' && **cursor <= '9') {
        int digit = **cursor - '0';
        if (value > (maximum - digit) / 10) {
            return 0;
        }
        value = value * 10 + digit;
        (*cursor)++;
    }
    if (*cursor == start) {
        return 0;
    }
    *number = value;
    return 1;
}

static int parsePositiveInt(const char *input, int *number) {
    return parseNumber(&input, INT_MAX, number) && *input == '\0' && *number > 0;
}

// times are cumulative mm.ss.hh, any number of minute digits, then two digits each
// for seconds and hundredths. mm.ss is rejected so 28.50 can't silently mean 28 minutes
static int parseTime(const char *input, double *totalSeconds) {
    int minutes;
    if (!parseNumber(&input, INT_MAX, &minutes) || *input++ != '.') {
        return 0;
    }
    if (input[0] < '0' || input[0] > '5' || input[1] < '0' || input[1] > '9' || input[2] != '.') {
        return 0;
    }
    int seconds = (input[0] - '0') * 10 + input[1] - '0';
    input += 3;
    if (input[0] < '0' || input[0] > '9' || input[1] < '0' || input[1] > '9') {
        return 0;
    }
    int hundredths = (input[0] - '0') * 10 + input[1] - '0';
    input += 2;
    if (*input != '\0') {
        return 0;
    }

    *totalSeconds = (double)minutes * 60 + seconds + hundredths / 100.0;
    return 1;
}

static int readSplits(double splits[MAX_SPLITS], int count, int event) {
    char input[64];
    printf("----- Event %d -----\n", event);
    for (int i = 0; i < count; i++) {
        for (;;) {
            printf("Please enter your time for split %d (mm.ss.hh): ", i + 1);
            fflush(stdout);
            int result = readLine(input, sizeof input);
            if (result == 0) {
                fputs("Input ended before all splits were entered.\n", stderr);
                return 0;
            }
            double time;
            if (result == 1 && parseTime(input, &time) && (i == 0 || time >= splits[i - 1])) {
                splits[i] = time;
                break;
            }
            puts("Invalid time. Use mm.ss.hh and enter cumulative times in order.");
        }
    }
    return 1;
}

int main(void) {
    char input[64];
    int distance;
    int splitInterval;
    double splits1[MAX_SPLITS];
    double splits2[MAX_SPLITS];

    puts("-------- Comparing Splits ---------");
    puts("------ Created by Semyon Fox ------");

    puts("\nEnter event distance (m): ");
    if (readLine(input, sizeof input) != 1 || !parsePositiveInt(input, &distance)) {
        fputs("Invalid input for distance.\n", stderr);
        return 1;
    }

    puts("\nEnter split interval (e.g., 50 for splits every 50m): ");
    if (readLine(input, sizeof input) != 1 || !parsePositiveInt(input, &splitInterval)) {
        fputs("Invalid input for split interval.\n", stderr);
        return 1;
    }
    if (distance % splitInterval != 0) {
        fputs("Distance must be evenly divisible by the split interval.\n", stderr);
        return 1;
    }
    int numSplits = distance / splitInterval;
    if (numSplits > MAX_SPLITS) {
        fputs("Number of splits must be between 1 and 60.\n", stderr);
        return 1;
    }

    if (!readSplits(splits1, numSplits, 1) || !readSplits(splits2, numSplits, 2)) {
        return 1;
    }

    puts("\n---- Split Times ----");
    puts("\n---- Event 1 ----\t\t---- Event 2 ----");
    for (int i = 0; i < numSplits; i++) {
        printf("Split %d: %.2f\t\tSplit %d: %.2f\n", i + 1, splits1[i], i + 1, splits2[i]);
        if (i < numSplits - 1) {
            printf("\t\t%+.2f seconds\t\t\t%+.2f seconds\n",
                   splits1[i + 1] - splits1[i], splits2[i + 1] - splits2[i]);
        }
    }
    return 0;
}

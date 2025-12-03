#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const int DIAL_START = 50;

// define struct to return direction and number
struct Instruction {
    char direction;
    int number;
};

// define function to parse single line into Instruction struct
struct Instruction parse_instruction(const char* line) {
    // get first character of string
    const char direction = line[0];
    // get remaining characters as integer, to do this, we need to get a pointer
    // to the next character. This is "equivalent" to getting back a substring
    // starting at index 1. This substring is a pointer, not a copy of the
    // original data.
    const char* rest_of_string = &line[1];
    char* endptr;
    const int number = strtol(rest_of_string, &endptr, 10);
    struct Instruction instr;
    instr.direction = direction;
    instr.number = number;
    return instr;
}

int part1(void) {
    printf("Program starts!\n");
    printf("Dial starts at: %d\n", DIAL_START);

    FILE* file = fopen("input", "r");
    if (file == NULL) {
        perror("Failed to open file");
        return 1;  // Non-zero indicates failure
    }

    int current_dial = DIAL_START;
    int number_of_zeros = 0;

    char buffer[128];
    while (fgets(buffer, sizeof(buffer), file)) {
        // Process each line from the file
        // printf("Read line: %s", buffer);
        // convert to Instruction struct
        struct Instruction instr = parse_instruction(buffer);
        // printf("Direction: %c, Number: %d\n", instr.direction, instr.number);
        // loop instruction number
        for (int i = 0; i < instr.number; i++) {
            if (instr.direction == 'R') {
                current_dial++;
                if (current_dial > 99) {
                    current_dial = 0;
                }
            } else if (instr.direction == 'L') {
                current_dial--;
                if (current_dial < 0) {
                    current_dial = 99;
                }
            } else {
                printf("Unknown direction: %c\n", instr.direction);
            }
        }
        // printf("Current dial position: %d\n", current_dial);
        if (current_dial == 0) {
            number_of_zeros++;
        };
    }

    printf("Total zeros: %d\n", number_of_zeros);

    // split string, first character (letter R or L), rest is a number

    fclose(file);
    return 0;  // 0 indicates success
}

int part2(void) {
    printf("Dial starts at: %d\n", DIAL_START);
    FILE* file = fopen("input", "r");
    if (file == NULL) {
        perror("Failed to open file");
        return 1;  // Non-zero indicates failure
    }

    int current_dial = DIAL_START;
    int number_of_zeros = 0;

    char buffer[128];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        // Process each line from the file
        // printf("Read line: %s", buffer);
        struct Instruction instr = parse_instruction(buffer);

        for (int i = 0; i < instr.number; i++) {
            if (instr.direction == 'R') {
                current_dial++;
                if (current_dial > 99) {
                    current_dial = 0;
                }
            } else if (instr.direction == 'L') {
                current_dial--;
                if (current_dial < 0) {
                    current_dial = 99;
                }
            } else {
                printf("Unknown direction: %c\n", instr.direction);
            }

            // add one new zero if we pass through it, but ignore if we are on
            // the last step of the instruction, since this will be counted at
            // the end after the loop is finished
            if (current_dial == 0 && i < instr.number - 1) {
                number_of_zeros++;
            }
        }
        if (current_dial == 0) {
            number_of_zeros++;
        };
    }

    printf("Total zeros: %d\n", number_of_zeros);

    fclose(file);
    return 0;  // 0 indicates success
}

int main(void) {
    part1();
    part2();

    return 0;
}

/*
 * ICS 2305 - Systems Programming
 * Name: Daniel Okinda
 * Reg No: SCT211-0272/2024
 *
 * Question 7:
 * Write a program that measures how quickly a user can respond.
 * The program waits a random interval then prints a single digit.
 * The user types that digit as fast as possible. The program records
 * the response time. It performs 10 tests and reports min, max and average.
 * The program should react immediately to the key press without
 * waiting for Enter to be pressed.
 *
 * We use termios to put the terminal in raw mode so that each
 * keypress is read immediately without needing Enter.
 * We use gettimeofday() to measure elapsed time in milliseconds.
 * We use rand() and usleep() to create random wait intervals.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <sys/time.h>   // gettimeofday
#include <termios.h>    // terminal control for raw mode

#define NUM_TESTS 10

int main() {
    struct termios old_settings, new_settings;
    struct timeval start_time, end_time;
    double times[NUM_TESTS];  // store each response time in milliseconds
    double elapsed;
    double min_time, max_time, total_time;
    int target_digit;
    char typed;
    int i;

    // seed the random number generator with current time
    srand(time(NULL));

    printf("=== Reaction Time Tester ===\n");
    printf("A digit will appear after a random delay.\n");
    printf("Type the digit as fast as you can!\n");
    printf("There will be %d tests.\n\n", NUM_TESTS);
    printf("Press any key to start...\n");

    // save the current terminal settings so we can restore them later
    tcgetattr(STDIN_FILENO, &old_settings);

    // copy current settings and modify for raw mode
    new_settings = old_settings;

    // turn off canonical mode (line buffering) and echo
    // canonical mode normally waits for Enter before sending input
    // by turning it off, we get each keypress immediately
    new_settings.c_lflag &= ~(ICANON | ECHO);

    // set minimum characters to read = 1, no timeout
    new_settings.c_cc[VMIN] = 1;
    new_settings.c_cc[VTIME] = 0;

    // apply the new terminal settings
    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);

    // wait for user to press any key to begin
    read(STDIN_FILENO, &typed, 1);

    for (i = 0; i < NUM_TESTS; i++) {
        printf("\n--- Test %d of %d ---\n", i + 1, NUM_TESTS);
        printf("Wait for it...\n");

        // wait a random time between 1 and 4 seconds
        // this makes the user unable to predict when the digit appears
        usleep((rand() % 3000000) + 1000000);

        // pick a random digit 0-9
        target_digit = rand() % 10;

        // display the digit and record the start time
        printf(">>> Type this digit: %d\n", target_digit);
        gettimeofday(&start_time, NULL);

        // read one character immediately (raw mode, no Enter needed)
        read(STDIN_FILENO, &typed, 1);

        // record end time
        gettimeofday(&end_time, NULL);

        // calculate elapsed time in milliseconds
        elapsed = (end_time.tv_sec - start_time.tv_sec) * 1000.0;
        elapsed += (end_time.tv_usec - start_time.tv_usec) / 1000.0;

        // store the time
        times[i] = elapsed;

        // check if the correct digit was typed
        if (typed == ('0' + target_digit)) {
            printf("Correct! Response time: %.1f ms\n", elapsed);
        } else {
            printf("Wrong! You typed '%c', expected '%d'. Time: %.1f ms\n",
                   typed, target_digit, elapsed);
        }
    }

    // restore the original terminal settings
    // this is important, otherwise the terminal stays in raw mode
    tcsetattr(STDIN_FILENO, TCSANOW, &old_settings);

    // calculate min, max and average response times
    min_time = times[0];
    max_time = times[0];
    total_time = 0;

    for (i = 0; i < NUM_TESTS; i++) {
        if (times[i] < min_time) min_time = times[i];
        if (times[i] > max_time) max_time = times[i];
        total_time += times[i];
    }

    // print the results
    printf("\n=== Results ===\n");
    printf("Tests completed: %d\n", NUM_TESTS);
    printf("Minimum response time: %.1f ms\n", min_time);
    printf("Maximum response time: %.1f ms\n", max_time);
    printf("Average response time: %.1f ms\n", total_time / NUM_TESTS);

    return 0;
}

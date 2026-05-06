/*
 * ICS 2305 - Systems Programming
 * Name: Daniel Okinda
 * Reg No: SCT211-0272/2024
 *
 * Question 5:
 * Write a C program that accepts two integers as arguments, divides
 * the first by the second. When the divisor is zero, the program
 * should send the corresponding signal (SIGFPE) instead of crashing.
 *
 * SIGFPE (signal 8) is the Floating Point Exception signal.
 * It is raised when a math error occurs, like dividing by zero.
 * We register a custom handler using signal() so the program
 * handles the error gracefully instead of crashing.
 *
 * Usage: ./q5 10 2    (outputs 5)
 *        ./q5 10 0    (triggers SIGFPE handler)
 */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

// our custom handler for the SIGFPE signal
// this runs instead of the default crash when divide-by-zero happens
void sigfpe_handler(int signum) {
    printf("\nSignal %d (SIGFPE) caught: Division by zero error!\n", signum);
    printf("Cannot divide by zero. Exiting gracefully.\n");
    exit(1);  // exit cleanly instead of crashing
}

int main(int argc, char *argv[]) {
    int num1, num2, result;

    // check that the user provided exactly 2 arguments
    if (argc != 3) {
        printf("Usage: %s <integer1> <integer2>\n", argv[0]);
        printf("Example: %s 10 2\n", argv[0]);
        return 1;
    }

    // convert the command line arguments from strings to integers
    num1 = atoi(argv[1]);
    num2 = atoi(argv[2]);

    // register our custom handler for SIGFPE
    // now when SIGFPE occurs, sigfpe_handler() runs instead of crashing
    signal(SIGFPE, sigfpe_handler);

    printf("Dividing %d by %d...\n", num1, num2);

    // check if divisor is zero and raise SIGFPE manually
    // on some systems integer division by zero may not automatically
    // raise SIGFPE, so we check and raise it ourselves
    if (num2 == 0) {
        printf("Divisor is zero! Raising SIGFPE signal...\n");
        raise(SIGFPE);  // manually send SIGFPE to this process
    }

    // if we get here, divisor is not zero, so divide normally
    result = num1 / num2;
    printf("Result: %d / %d = %d\n", num1, num2, result);

    return 0;
}

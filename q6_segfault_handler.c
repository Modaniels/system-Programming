/*
 * ICS 2305 - Systems Programming
 * Name: Daniel Okinda
 * Reg No: SCT211-0272/2024
 *
 * Question 6:
 * The following program reads memory location 0, which is invalid
 * for user processes, causing a segmentation fault:
 *
 *   int main() {
 *       int a;
 *       a = *(int *)0;
 *   }
 *
 * Illustrate with modified code how to add a signal handler
 * to trap the SIGSEGV signal.
 *
 * SIGSEGV (signal 11) is the Segmentation Violation signal.
 * It is raised when a program tries to access memory it is
 * not allowed to access, like address 0 (NULL pointer).
 * We register a handler using signal() so the program catches
 * the segfault and exits gracefully instead of crashing.
 */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

// custom handler for SIGSEGV (segmentation fault)
// this runs when the program tries to access invalid memory
void sigsegv_handler(int signum) {
    printf("\nSignal %d (SIGSEGV) caught: Segmentation fault!\n", signum);
    printf("The program tried to access an invalid memory location.\n");
    printf("Exiting gracefully instead of crashing.\n");
    exit(1);
}

int main() {
    int a;

    // register our custom handler for SIGSEGV
    // without this line, the program would crash with "Segmentation fault"
    signal(SIGSEGV, sigsegv_handler);

    printf("About to read memory address 0 (invalid for user processes)...\n");

    // this line tries to read from memory address 0
    // (int *)0 casts 0 to a pointer, then * dereferences it
    // address 0 is reserved by the OS, so this triggers SIGSEGV
    a = *(int *)0;

    // this line will never execute because SIGSEGV is raised above
    printf("Value: %d\n", a);

    return 0;
}

/*
 * ICS 2305 - Systems Programming
 * Name: Daniel Okinda
 * Reg No: SCT211-0272/2024
 *
 * Question 9:
 * Write a C program that blocks SIGTERM while the SIGINT handler
 * is running. This demonstrates signal masking using sigaction()
 * and the sa_mask field.
 *
 * How it works:
 * - We register a handler for SIGINT (Ctrl+C) using sigaction().
 * - In the sigaction struct, we add SIGTERM to sa_mask. This tells
 *   the kernel: "while the SIGINT handler is running, hold any
 *   SIGTERM signals and deliver them after the handler finishes."
 * - We also register a separate handler for SIGTERM so we can see
 *   exactly when it gets delivered.
 * - The SIGINT handler sleeps for 5 seconds to give you time to
 *   send a SIGTERM from another terminal while it's running.
 *
 * How to test:
 * 1. Run the program: ./q9
 * 2. Press Ctrl+C (sends SIGINT) - the handler starts and sleeps
 * 3. While it's sleeping, open another terminal and run:
 *      kill -SIGTERM <pid>
 *    (the PID is printed when the program starts)
 * 4. Watch: SIGTERM won't be handled until SIGINT handler finishes
 * 5. After the 5-second sleep, SIGTERM handler runs
 * 6. Use kill -9 <pid> to actually kill the program (SIGKILL
 *    can never be blocked or caught)
 */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

/*
 * Handler for SIGINT (Ctrl+C).
 * While this function is running, SIGTERM is blocked because
 * we added it to sa_mask when registering this handler.
 */
void sigint_handler(int signum) {
    printf("\n[SIGINT] Caught signal %d (Ctrl+C pressed)\n", signum);
    printf("[SIGINT] SIGTERM is BLOCKED right now.\n");
    printf("[SIGINT] Sleeping for 5 seconds...\n");
    printf("[SIGINT] Try sending SIGTERM from another terminal now.\n");

    /* sleep in a loop because sleep() can be interrupted by signals
     * that aren't blocked. We use a loop to make sure we wait
     * the full 5 seconds even if interrupted. */
    int remaining = 5;
    while (remaining > 0) {
        printf("[SIGINT] ...%d seconds left\n", remaining);
        remaining = sleep(remaining);
    }

    printf("[SIGINT] Handler done. SIGTERM will be unblocked now.\n");
    printf("[SIGINT] If SIGTERM was sent, its handler will run next.\n\n");
}

/*
 * Handler for SIGTERM.
 * This only runs after the SIGINT handler finishes, because
 * SIGTERM is blocked (masked) during SIGINT handling.
 */
void sigterm_handler(int signum) {
    printf("[SIGTERM] Caught signal %d (SIGTERM)\n", signum);
    printf("[SIGTERM] This proves SIGTERM was held until SIGINT ");
    printf("handler finished!\n");
    printf("[SIGTERM] Exiting now.\n");
    exit(0);
}

int main() {
    /* print the PID so the user can send signals from another terminal */
    printf("Program started. PID = %d\n", getpid());
    printf("Press Ctrl+C to trigger SIGINT handler.\n");
    printf("Then from another terminal, run: kill -SIGTERM %d\n\n", getpid());

    /* set up SIGINT handler using sigaction */
    struct sigaction sa_int;

    /* sa_handler: pointer to our handler function */
    sa_int.sa_handler = sigint_handler;

    /* sa_mask: signals to block WHILE the handler runs.
     * first clear the set, then add SIGTERM to it.
     * this is the key part - it tells the kernel to hold
     * SIGTERM until sigint_handler() returns. */
    sigemptyset(&sa_int.sa_mask);
    sigaddset(&sa_int.sa_mask, SIGTERM);

    /* sa_flags: we use 0 for default behavior.
     * SA_RESTART could be used to auto-restart interrupted
     * system calls, but we don't need it here. */
    sa_int.sa_flags = 0;

    /* register the SIGINT handler */
    if (sigaction(SIGINT, &sa_int, NULL) == -1) {
        perror("sigaction(SIGINT) failed");
        return 1;
    }

    /* set up SIGTERM handler using sigaction */
    struct sigaction sa_term;
    sa_term.sa_handler = sigterm_handler;
    sigemptyset(&sa_term.sa_mask);
    sa_term.sa_flags = 0;

    if (sigaction(SIGTERM, &sa_term, NULL) == -1) {
        perror("sigaction(SIGTERM) failed");
        return 1;
    }

    printf("Both handlers registered successfully.\n");
    printf("Waiting for signals... (use kill -9 %d to force quit)\n\n", getpid());

    /* infinite loop - keeps the program alive waiting for signals.
     * pause() suspends the process until a signal is delivered.
     * it's more efficient than a busy loop with sleep(). */
    while (1) {
        pause();
    }

    return 0;
}

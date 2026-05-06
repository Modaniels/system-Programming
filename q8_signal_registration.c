/*
 * ICS 2305 - Systems Programming
 * Name: Daniel Okinda
 * Reg No: SCT211-0272/2024
 *
 * Question 8:
 * How does the Linux OS know if we have registered a signal or not?
 * What happens when we register a handler for a signal?
 * Illustrate with an example how the registration takes place.
 *
 * ANSWER:
 *
 * Every process in Linux has a data structure inside the kernel called the
 * Process Control Block (PCB). Part of this PCB is a signal disposition table
 * which stores what action to take for each possible signal.
 *
 * By default, every entry in the table is set to SIG_DFL (the default action,
 * usually terminate the process). Some signals like SIGCHLD default to SIG_IGN
 * (ignore).
 *
 * When we call signal(SIGINT, my_handler) or sigaction(), the following happens:
 *
 *   1. Our program makes a system call to the kernel
 *   2. The kernel finds our process's signal disposition table
 *   3. It updates the entry for SIGINT from SIG_DFL to the memory address
 *      of my_handler function
 *   4. The old handler is returned (so we could restore it later if needed)
 *
 * From that point on, the OS knows we registered a handler because the entry
 * in the table is no longer SIG_DFL or SIG_IGN — it is a function pointer.
 *
 * When a signal arrives at our process:
 *
 *   1. The kernel sets a bit in the process's pending signals bitmap
 *   2. When the process is scheduled to run, the kernel checks for pending signals
 *   3. For each pending signal, the kernel looks up the disposition table:
 *      - If SIG_DFL: perform the default action (e.g. terminate)
 *      - If SIG_IGN: discard the signal, do nothing
 *      - If function pointer: save the process state, redirect execution
 *        to the handler function. After the handler returns, restore the
 *        process state and resume normal execution.
 *
 * There are two signals that can never be caught or ignored:
 *   - SIGKILL (9): always terminates the process
 *   - SIGSTOP (19): always stops the process
 *
 * This program demonstrates signal registration using both signal()
 * and sigaction() and shows how different signals can have different handlers.
 */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

// handler for SIGINT (Ctrl+C, signal 2)
void handle_sigint(int signum) {
    printf("\nCaught SIGINT (signal %d) - Ctrl+C was pressed\n", signum);
    printf("The kernel looked up our process's signal table,\n");
    printf("found this handler registered for SIGINT, and called it.\n\n");
}

// handler for SIGTERM (signal 15)
void handle_sigterm(int signum) {
    printf("\nCaught SIGTERM (signal %d) - termination requested\n", signum);
    printf("Instead of terminating, our handler runs because we registered it.\n");
    printf("Exiting now.\n");
    exit(0);
}

// handler for SIGUSR1 (user-defined signal 10)
void handle_sigusr1(int signum) {
    printf("\nCaught SIGUSR1 (signal %d) - user-defined signal\n", signum);
    printf("This is a custom signal with no default meaning.\n\n");
}

int main() {
    struct sigaction sa;

    printf("=== Signal Registration Demo ===\n");
    printf("PID of this process: %d\n\n", getpid());

    /*
     * METHOD 1: Using signal() to register a handler
     *
     * signal(signal_number, handler_function)
     *
     * This is the simpler, older way. When we call this, the kernel
     * updates our process's signal disposition table so that
     * SIGINT now points to handle_sigint instead of SIG_DFL.
     */
    printf("Registering handler for SIGINT using signal()...\n");
    signal(SIGINT, handle_sigint);
    printf("  SIGINT: handler registered (was SIG_DFL, now handle_sigint)\n");

    /*
     * METHOD 2: Using sigaction() to register a handler
     *
     * sigaction() is the modern, more reliable way.
     * We fill a struct sigaction with:
     *   - sa_handler: pointer to our handler function
     *   - sa_mask: signals to block while handler runs (empty = block none)
     *   - sa_flags: special options (0 = none)
     *
     * Then we call sigaction(signal_number, &new_action, &old_action)
     * The kernel updates the disposition table the same way as signal(),
     * but sigaction does not reset the handler after it fires (more reliable).
     */
    printf("Registering handler for SIGTERM using sigaction()...\n");
    sa.sa_handler = handle_sigterm;
    sigemptyset(&sa.sa_mask);   // don't block any extra signals during handler
    sa.sa_flags = 0;
    sigaction(SIGTERM, &sa, NULL);
    printf("  SIGTERM: handler registered (was SIG_DFL, now handle_sigterm)\n");

    // register SIGUSR1 with signal()
    printf("Registering handler for SIGUSR1 using signal()...\n");
    signal(SIGUSR1, handle_sigusr1);
    printf("  SIGUSR1: handler registered (was SIG_DFL, now handle_sigusr1)\n");

    /*
     * Now the kernel's signal disposition table for our process looks like:
     *
     * Signal    | Action
     * ----------|----------------------------
     * SIGHUP    | SIG_DFL (default - terminate)
     * SIGINT    | handle_sigint (REGISTERED)
     * SIGQUIT   | SIG_DFL (default - terminate + core dump)
     * ...
     * SIGTERM   | handle_sigterm (REGISTERED)
     * SIGUSR1   | handle_sigusr1 (REGISTERED)
     * ...
     * SIGKILL   | SIG_DFL (CANNOT be changed)
     */

    // demonstrate that the handlers work by sending signals to ourselves
    printf("\n--- Sending signals to ourselves using raise() ---\n");

    // raise() sends a signal to the current process
    printf("\nSending SIGUSR1...\n");
    raise(SIGUSR1);

    printf("Sending SIGINT (same as pressing Ctrl+C)...\n");
    raise(SIGINT);

    printf("Now waiting... Press Ctrl+C to trigger SIGINT handler,\n");
    printf("or from another terminal run: kill -SIGTERM %d\n\n", getpid());

    // keep the program running so the user can test with Ctrl+C or kill
    while (1) {
        sleep(1);
    }

    return 0;
}

/*
 * ICS 2305 - Systems Programming
 * Name: Daniel Okinda
 * Reg No: SCT211-0272/2024
 *
 * Question 10:
 * Write a C program that registers handlers for both SIGINT and
 * SIGTERM. The SIGINT handler contains an infinite loop that keeps
 * printing "Processing Signal". Then test and observe:
 *   a) What happens when you press Ctrl+C multiple times?
 *   b) What happens when you press Ctrl+C once, then send
 *      SIGTERM from another terminal using the kill command?
 *
 * Scenario A: Pressing Ctrl+C multiple times
 * - The first Ctrl+C triggers the SIGINT handler, which enters
 *   an infinite loop printing "Processing Signal".
 * - Pressing Ctrl+C again while the handler is running depends
 *   on how we registered the handler:
 *     * With signal(): on Linux, SIGINT is blocked during its
 *       own handler by default. So additional Ctrl+C presses
 *       are held (pending). When/if the handler returns, ONE
 *       pending SIGINT is delivered. But since our handler never
 *       returns (infinite loop), they just pile up.
 *     * With sigaction(): same behavior - the signal being handled
 *       is automatically added to the blocked set during execution.
 * - The program appears "stuck" in the handler, printing forever.
 * - The only way out is kill -9 (SIGKILL) from another terminal.
 *
 * Scenario B: Ctrl+C once, then kill -SIGTERM from another terminal
 * - Ctrl+C triggers the SIGINT handler (infinite loop starts).
 * - Sending SIGTERM from another terminal:
 *     * If SIGTERM is NOT blocked: the SIGTERM handler runs,
 *       interrupting the infinite loop. Since our SIGTERM handler
 *       calls exit(), the program terminates cleanly.
 *     * If SIGTERM IS blocked (via sa_mask): SIGTERM is held
 *       pending until the SIGINT handler finishes. But since
 *       the handler never finishes (infinite loop), SIGTERM
 *       never gets delivered.
 * - In our implementation below, we do NOT block SIGTERM during
 *   the SIGINT handler, so SIGTERM can interrupt the loop and
 *   terminate the program.
 * - kill -9 (SIGKILL) always works because SIGKILL cannot be
 *   caught, blocked, or ignored by any process.
 *
 * Key takeaway: an infinite loop in a signal handler is dangerous
 * because the program can never return to normal execution. The
 * handler "hijacks" the process. Only unblocked signals or SIGKILL
 * can rescue you.
 */

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/* counter to track how many times SIGINT handler is entered */
volatile sig_atomic_t sigint_count = 0;

/*
 * Handler for SIGINT (Ctrl+C).
 * Contains an infinite loop as required by the question.
 * Once this starts, the program is stuck here unless another
 * unblocked signal (like SIGTERM) interrupts it.
 */
void sigint_handler(int signum) {
  sigint_count++;
  printf("\n[SIGINT] Handler entered (signal %d), count = %d\n", signum,
         sigint_count);
  printf("[SIGINT] Entering infinite loop...\n");
  printf("[SIGINT] Send SIGTERM to stop: kill -SIGTERM %d\n", getpid());
  printf("[SIGINT] Or force kill: kill -9 %d\n\n", getpid());

  /* infinite loop printing "Processing Signal" every second */
  while (1) {
    printf("Processing Signal\n");
    sleep(1);
  }
}

/*
 * Handler for SIGTERM.
 * This can interrupt the SIGINT handler's infinite loop
 * (since we didn't block SIGTERM in sa_mask for SIGINT).
 * It exits the program cleanly.
 */
void sigterm_handler(int signum) {
  printf("\n[SIGTERM] Caught signal %d\n", signum);
  printf("[SIGTERM] Terminating the program gracefully.\n");
  printf("[SIGTERM] SIGINT handler was entered %d time(s).\n", sigint_count);
  exit(0);
}

int main() {
  printf("Program started. PID = %d\n", getpid());
  printf("Press Ctrl+C to trigger SIGINT (infinite loop).\n");
  printf("Then try: kill -SIGTERM %d (from another terminal)\n", getpid());
  printf("Or:       kill -9 %d (force kill, always works)\n\n", getpid());

  /* register SIGINT handler using sigaction */
  struct sigaction sa_int;
  sa_int.sa_handler = sigint_handler;

  /* we intentionally leave sa_mask empty so SIGTERM is NOT blocked
   * during the SIGINT handler. This lets us test scenario B where
   * SIGTERM can interrupt the infinite loop. */
  sigemptyset(&sa_int.sa_mask);
  sa_int.sa_flags = 0;

  if (sigaction(SIGINT, &sa_int, NULL) == -1) {
    perror("sigaction(SIGINT) failed");
    return 1;
  }

  /* register SIGTERM handler */
  struct sigaction sa_term;
  sa_term.sa_handler = sigterm_handler;
  sigemptyset(&sa_term.sa_mask);
  sa_term.sa_flags = 0;

  if (sigaction(SIGTERM, &sa_term, NULL) == -1) {
    perror("sigaction(SIGTERM) failed");
    return 1;
  }

  printf("Handlers registered. Waiting for signals...\n\n");

  /* keep the program alive, waiting for signals */
  while (1) {
    pause();
  }

  return 0;
}

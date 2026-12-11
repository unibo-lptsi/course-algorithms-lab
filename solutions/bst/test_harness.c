/**
 * Module test_harness: a minimal test harness (implementation). The interface is in test_harness.h.
 *
 * The report is printed as the tests run, without keeping it in memory: so the header of a test is printed just
 * before its first line that is shown (e.g., with verbosity 0, its first failed check), or at its start if all the
 * tests are shown (VERBOSE_PASSED_TESTS).
 */
#include "test_harness.h"

#include <signal.h> // for custom handling of signals
#include <stdio.h>
#include <stdlib.h>

/* State of the harness, set by run_tests */

static int verbosity = 0;
static const TestCase* current_test = NULL; // the running test (NULL between tests)
static bool header_printed = false;          // whether the header of the running test has been printed
static int num_checks = 0;                   // number of checks performed by the running test
static int num_failed_checks = 0;            // number of failed checks of the running test

// Prints the header of the running test, unless it has already been printed
static void print_header(void) {
    if(current_test != NULL && !header_printed) {
        printf("[TEST] %s: %s\n", current_test->name, current_test->description);
        header_printed = true;
    }
}

/* Checks and trace */

bool check_result(bool ok, const char* file, int line, const char* what) {
    num_checks++;
    if(!ok) {
        num_failed_checks++;
    }
    // a failed check is always shown, a passed check only with VERBOSE_ALL_CHECKS
    if(ok && !(verbosity & VERBOSE_ALL_CHECKS)) {
        return false;
    }
    print_header();
    printf("  [%s] %s (%s:%d)\n", ok ? " OK " : "FAIL", what, file, line);
    return true;
}

void check_int(long actual, long expected, const char* file, int line, const char* what) {
    if(check_result(actual == expected, file, line, what)) {
        printf("         actual:   %ld\n", actual);
        printf("         expected: %ld\n", expected);
    }
}

bool trace_line(void) {
    if(current_test == NULL || !(verbosity & VERBOSE_TRACE)) {
        return false;
    }
    print_header();
    printf("  ");
    return true;
}

/* Crashes */

// Called when the program receives the signal sig (e.g., SIGSEGV for an invalid memory access) during a test: it
// says which test crashed, then lets the program terminate.
// NB: strictly, the C standard allows a signal handler to call printf & co. only for the signals raised by abort
// or raise (e.g., SIGABRT, after a failed assert): after an invalid memory access, this is a best effort.
static void on_crash(int sig) {
    signal(sig, SIG_DFL); // the default action again, which terminates the program
    if(current_test != NULL) {
        printf("[CRASH] %s: %s\n", current_test->name,
               sig == SIGSEGV ? "segmentation fault (SIGSEGV), i.e. an invalid memory access" :
               sig == SIGFPE ? "arithmetic error (SIGFPE), e.g. an integer division by zero" :
                               "abort (SIGABRT), e.g. after a failed assert");
    }
    fflush(stdout); // the pending output would be lost otherwise (e.g., when stdout is redirected to a file)
    // Returning, the instruction that caused the signal runs again (abort raises it again), now with the default
    // action, which terminates the program.
}

/* Running the tests */

int verbosity_from_args(int argc, char* argv[], int default_verbosity) {
    if(argc < 2) {
        return default_verbosity;
    }
    char* end;
    const long v = strtol(argv[1], &end, 10);
    if(argc > 2 || end == argv[1] || *end != '\0' || v < 0 || v > VERBOSE_ALL) {
        fprintf(stderr,
                "Usage: %s [VERBOSITY]\n"
                "VERBOSITY is the sum of the flags to enable (default: %d; 0 = only the failed tests, with their failed checks):\n"
                "  %d  report the passed tests too\n"
                "  %d  show the passed checks too\n"
                "  %d  show the trace of the tests (the actions they perform, and the resulting states)\n"
                "e.g., %d = all the tests, with their traces; %d = everything\n",
                argv[0], default_verbosity, VERBOSE_PASSED_TESTS, VERBOSE_ALL_CHECKS, VERBOSE_TRACE,
                VERBOSE_PASSED_TESTS | VERBOSE_TRACE, VERBOSE_ALL);
        exit(2); // the usual exit status for a wrong usage
    }
    return (int)v;
}

int run_tests(const char* suite, const TestCase tests[], int num_tests, int verbosity_flags) {
    verbosity = verbosity_flags;
    signal(SIGSEGV, on_crash);
    signal(SIGFPE, on_crash);
    signal(SIGABRT, on_crash);
    printf("===== TESTS: %s =====\n\n", suite);
    int num_failed = 0;
    for(int i = 0; i < num_tests; i++) {
        current_test = &tests[i];
        header_printed = false;
        num_checks = 0;
        num_failed_checks = 0;
        if(verbosity & VERBOSE_PASSED_TESTS) {
            print_header(); // all the tests are shown
        }
        current_test->run();
        if(num_checks == 0 || num_failed_checks > 0) {
            num_failed++;
            print_header();
            if(num_checks == 0) {
                printf("[FAIL] %s (no checks: a test must check something)\n\n", current_test->name);
            } else {
                printf("[FAIL] %s (%d of %d checks failed)\n\n", current_test->name, num_failed_checks, num_checks);
            }
        } else if(header_printed) {
            printf("[PASS] %s (%d check%s)\n\n", current_test->name, num_checks, num_checks == 1 ? "" : "s");
        }
        current_test = NULL;
    }
    printf("----- %s: %d/%d tests passed -----\n\n", suite, num_tests - num_failed, num_tests);
    fflush(stdout);
    return num_failed;
}

/**
 * Module test_harness: a minimal test harness (interface).
 *
 * A test is a function void f(void), which performs some actions and checks their results with the CHECK* macros.
 * A failed check is reported, and the test goes on (unlike assert, which stops the program at the first violation):
 * so the report lists all the failed checks. A test passes if it performs at least one check, and none fails.
 *
 * The report is printed on stdout while the tests run, as stated by the verbosity (see below).
 */
#ifndef TEST_HARNESS_H
#define TEST_HARNESS_H

#include <stdbool.h>

/**
 * Verbosity of the report: the sum (or the bitwise or, |) of the flags to enable. With 0 (no flags), the report
 * shows only the failed tests, each with its failed checks (with their actual and expected values), and a summary.
 * E.g., VERBOSE_PASSED_TESTS | VERBOSE_TRACE (5) shows all the tests, with their traces.
 */
enum {
    VERBOSE_PASSED_TESTS = 1, // the passed tests too
    VERBOSE_ALL_CHECKS = 2,   // the passed checks too (with their actual and expected values)
    VERBOSE_TRACE = 4,        // the trace of the tests: the actions they perform, and the states they lead to
    VERBOSE_ALL = VERBOSE_PASSED_TESTS | VERBOSE_ALL_CHECKS | VERBOSE_TRACE
};

// Returns the verbosity given on the command line (argv[1], a number from 0 to VERBOSE_ALL, e.g. ./bst 5),
// or default_verbosity if there is none; on an invalid argument, it prints how to use the program and exits
int verbosity_from_args(int argc, char* argv[], int default_verbosity);

typedef struct {
    void (*run)(void);
    const char* name;
    const char* description;
} TestCase;
// NB: #f turns the name of the test function into a string
#define TEST_CASE(f, description) { f, #f, description }

/**
 * Runs tests[0..num_tests-1], printing a report as stated by verbosity, which ends with a summary for the suite
 * (whose name is suite); returns the number of failed tests.
 * If a test crashes (e.g., with a segmentation fault), the report says which one before the program terminates.
 */
int run_tests(const char* suite, const TestCase tests[], int num_tests, int verbosity);

/**
 * Checks. check_result records the outcome (ok) of a check of the running test, made at file:line (what describes
 * what is checked), and prints it if it failed, or if it passed with VERBOSE_ALL_CHECKS. It returns true iff it
 * printed it: then the caller can print the details, e.g. the actual and the expected values (see check_int).
 */
bool check_result(bool ok, const char* file, int line, const char* what);
void check_int(long actual, long expected, const char* file, int line, const char* what);
// NB: #cond turns the condition into a string; __FILE__ and __LINE__ are the file and the line of the check
#define CHECK(cond) (void)check_result((cond), __FILE__, __LINE__, #cond)
#define CHECK_INT(actual, expected) check_int((actual), (expected), __FILE__, __LINE__, #actual)
// A test still to be written: it fails, with the message "TODO: " what
#define TEST_TODO(what) (void)check_result(false, __FILE__, __LINE__, "TODO: " what)

/**
 * Trace. If the trace is shown (VERBOSE_TRACE), trace_line starts a line of the trace of the running test and
 * returns true: then the caller prints the rest of the line, including the final \n. E.g.:
 *     if(trace_line()) printf("[ACT] insert %d\n", 42);
 */
bool trace_line(void);

#endif // TEST_HARNESS_H

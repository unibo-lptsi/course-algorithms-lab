/**
 * Main program: runs the tests of the modules binary-tree and bst.
 *
 * Build (see README.md): gcc -Wall -o bst *.c
 * Run:                   ./bst [VERBOSITY]   (e.g., ./bst 5; ./bst help explains VERBOSITY)
 */
#include <stdlib.h>

#include "test_harness.h"
#include "tree_test.h"

int main(int argc, char* argv[]) {
    // Verbosity of the report (see test_harness.h): the one given on the command line, if any, or the default one.
    // With 0, only the failed tests are reported; e.g., with VERBOSE_PASSED_TESTS | VERBOSE_TRACE, all the tests are
    // reported, each with its trace.
    const int default_verbosity = 0;
    const int verbosity = verbosity_from_args(argc, argv, default_verbosity);

    int num_failed = binarytree_run_tests(verbosity);
    num_failed += bst_run_tests(verbosity);
    return num_failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}

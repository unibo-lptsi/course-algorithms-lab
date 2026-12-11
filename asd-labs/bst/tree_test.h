/**
 * Module tree_test: tests of the modules binary-tree and bst (interface).
 */
#ifndef TREE_TEST_H
#define TREE_TEST_H

// Run the tests of the module binary-tree (binary-tree.h) and of the module bst (bst.h), printing a report as stated
// by verbosity (see test_harness.h); they return the number of failed tests
int binarytree_run_tests(int verbosity);
int bst_run_tests(int verbosity);

#endif // TREE_TEST_H

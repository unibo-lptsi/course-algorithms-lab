/**
 * Module tree_test: tests of the modules binary-tree and bst (implementation).
 *
 * Each test_* function tests an operation (or a property) of binary trees or BSTs, with the harness of
 * test_harness.h: it performs some actions on a tree, and checks their results. Besides the generic checks (CHECK,
 * CHECK_INT), the tests use the following checks, defined here:
 * - CHECK_TREE(tree, expected): tree has the same shape and values as expected (built with node and leaf, see below)
 * - CHECK_BST(tree): tree has the BST property (see bst.h)
 * - CHECK_VISIT(visit, tree, expected, n): the visit (e.g., binarytree_visit) of tree applies f to the values
 *   expected[0..n-1], in this order
 * - CHECK_VALUES(values, expected, n): values[0..n-1] are expected[0..n-1]
 * - CHECK_NODE(node, value), CHECK_NULL(node): node (e.g., the result of bst_search) has the given value, or is NULL
 *
 * In the report, a tree is written as . (the empty tree), VALUE (a leaf) or VALUE(LEFT,RIGHT): e.g., 10(7(3,.),15)
 * is the tree with root 10, whose children are 7 (with the left child 3) and 15.
 */
#include "tree_test.h"

#include <stdio.h>

#include "binary-tree.h"
#include "bst.h"
#include "test_harness.h"

// Number of elements of an array (NB: of an array, not of a pointer)
#define LENGTH(array) ((int)(sizeof(array) / sizeof((array)[0])))

/* Building trees of any shape (not necessarily BSTs), with node_create only: so the tests of an operation do not
   depend on the other operations */

// Returns a new node with value info and subtrees left and right: e.g., node(10, leaf(7), NULL) is the tree 10(7,.)
static TBinaryTree node(TInfo info, TBinaryTree left, TBinaryTree right) {
    TNode* root = node_create(info);
    root->left = left;
    root->right = right;
    return root;
}

static TBinaryTree leaf(TInfo info) {
    return node(info, NULL, NULL);
}

// Returns a new copy of the tree in the slides: 10(7(3,.),15(12,20(.,23)))
static TBinaryTree slide_tree(void) {
    return node(10, node(7, leaf(3), NULL), node(15, leaf(12), node(20, NULL, leaf(23))));
}

/* Printing trees and values in the report */

static void print_tree(TBinaryTree tree) {
    if(tree == NULL) {
        printf(".");
        return;
    }
    printf(TINFO_FMT, tree->info);
    if(tree->left != NULL || tree->right != NULL) {
        printf("(");
        print_tree(tree->left);
        printf(",");
        print_tree(tree->right);
        printf(")");
    }
}

// Prints values[0..n-1], separated by spaces, or (none) if n is 0
static void print_values(const TInfo* values, int n) {
    if(n == 0) {
        printf("(none)");
    }
    for(int i = 0; i < n; i++) {
        printf("%s" TINFO_FMT, i == 0 ? "" : " ", values[i]);
    }
}

/* Actions: each one adds to the trace what it does ([ACT]) and the tree it leads to */

static void trace_tree(TBinaryTree tree) {
    if(trace_line()) {
        printf("      tree = ");
        print_tree(tree);
        printf("\n");
    }
}

// Destroys tree, and returns new_tree in its place: tree = set_tree(tree, leaf(7));
static TBinaryTree set_tree(TBinaryTree tree, TBinaryTree new_tree) {
    binarytree_destroy(tree);
    if(trace_line()) {
        printf("[ACT] tree = ");
        print_tree(new_tree);
        printf("\n");
    }
    return new_tree;
}

// Inserts values[0..n-1] into tree, in this order, with bst_insert; returns the new root.
// NB: it does not use bst_init (exercise 2): so the tests of the provided functions do not depend on it.
static TBinaryTree insert_values(TBinaryTree tree, const TInfo* values, int n) {
    if(trace_line()) {
        printf("[ACT] insert ");
        print_values(values, n);
        printf("\n");
    }
    for(int i = 0; i < n; i++) {
        tree = bst_insert(tree, values[i]);
    }
    trace_tree(tree);
    return tree;
}

static TBinaryTree insert_value(TBinaryTree tree, TInfo value) {
    return insert_values(tree, &value, 1);
}

static TBinaryTree delete_value(TBinaryTree tree, TInfo value) {
    if(trace_line()) {
        printf("[ACT] delete " TINFO_FMT "\n", value);
    }
    tree = bst_delete(tree, value);
    trace_tree(tree);
    return tree;
}

static TBinaryTree init_values(const TInfo* values, int n) {
    if(trace_line()) {
        printf("[ACT] init ");
        print_values(values, n);
        printf("\n");
    }
    TBinaryTree tree = bst_init(values, n);
    trace_tree(tree);
    return tree;
}

static void tree_sort(TInfo* values, int n) {
    if(trace_line()) {
        printf("[ACT] tree sort ");
        print_values(values, n);
        printf("\n");
    }
    bst_tree_sort(values, n);
    if(trace_line()) {
        printf("      values = ");
        print_values(values, n);
        printf("\n");
    }
}

/* Checks */

// Returns true iff a and b have the same shape and the same values
static bool same_tree(TBinaryTree a, TBinaryTree b) {
    if(a == NULL || b == NULL) {
        return a == b;
    }
    return equal(a->info, b->info) && same_tree(a->left, b->left) && same_tree(a->right, b->right);
}

// NB: it destroys expected, which is built just for the check
static void check_tree(TBinaryTree actual, TBinaryTree expected, const char* file, int line, const char* what) {
    if(check_result(same_tree(actual, expected), file, line, what)) {
        printf("         actual:   ");
        print_tree(actual);
        printf("\n         expected: ");
        print_tree(expected);
        printf("\n");
    }
    binarytree_destroy(expected);
}
// E.g., CHECK_TREE(tree, node(10, leaf(7), NULL)) checks that tree is 10(7,.)
#define CHECK_TREE(tree, expected) check_tree((tree), (expected), __FILE__, __LINE__, "shape and values of " #tree)

// Returns true iff tree has the BST property, and its values are >= *low (if low is not NULL) and <= *high (if high
// is not NULL). NB: checking each node only against its children would not be enough, e.g. for 10(7(3,15),.)
static bool is_bst(TBinaryTree tree, const TInfo* low, const TInfo* high) {
    if(tree == NULL) {
        return true;
    }
    if((low != NULL && less(tree->info, *low)) || (high != NULL && less(*high, tree->info))) {
        return false;
    }
    return is_bst(tree->left, low, &tree->info) && is_bst(tree->right, &tree->info, high);
}

static void check_bst(TBinaryTree tree, const char* file, int line, const char* what) {
    if(check_result(is_bst(tree, NULL, NULL), file, line, what)) {
        printf("         actual:   ");
        print_tree(tree);
        printf("\n");
    }
}
#define CHECK_BST(tree) check_bst((tree), __FILE__, __LINE__, "BST property of " #tree)

static bool same_values(const TInfo* a, int na, const TInfo* b, int nb) {
    if(na != nb) {
        return false;
    }
    for(int i = 0; i < na; i++) {
        if(!equal(a[i], b[i])) {
            return false;
        }
    }
    return true;
}

static void check_values(const TInfo* actual, int nactual, const TInfo* expected, int nexpected,
                         const char* file, int line, const char* what) {
    if(check_result(same_values(actual, nactual, expected, nexpected), file, line, what)) {
        printf("         actual:   ");
        print_values(actual, nactual);
        printf("\n         expected: ");
        print_values(expected, nexpected);
        printf("\n");
    }
}
#define CHECK_VALUES(values, expected, n) check_values((values), (n), (expected), (n), __FILE__, __LINE__, #values)

// The values collected by collect, the function passed to the visits by check_visit. NB: collect can only store
// them in global variables, since it receives just the value of a node (see binarytree_visit in binary-tree.h).
#define MAX_VISITED 100 // more than the nodes of the trees of the tests: further values are ignored
static TInfo visited[MAX_VISITED];
static int num_visited = 0;

static void collect(TInfo info) {
    if(num_visited < MAX_VISITED) {
        visited[num_visited++] = info;
    }
}

static void check_visit(void (*visit)(TBinaryTree, void (*)(TInfo)), TBinaryTree tree, const TInfo* expected, int n,
                        const char* file, int line, const char* what) {
    num_visited = 0;
    visit(tree, collect);
    check_values(visited, num_visited, expected, n, file, line, what);
}
// E.g., const TInfo inorder[] = {3, 7, 10}; CHECK_VISIT(binarytree_visit, tree, inorder, LENGTH(inorder));
#define CHECK_VISIT(visit, tree, expected, n) \
    check_visit((visit), (tree), (expected), (n), __FILE__, __LINE__, #visit "(" #tree ")")

// Checks that actual is a node with value expected (if expect_node is true), or NULL (otherwise)
static void check_node(const TNode* actual, bool expect_node, TInfo expected, const char* file, int line,
                       const char* what) {
    const bool ok = expect_node ? actual != NULL && equal(actual->info, expected) : actual == NULL;
    if(check_result(ok, file, line, what)) {
        if(actual != NULL) {
            printf("         actual:   " TINFO_FMT "\n", actual->info);
        } else {
            printf("         actual:   NULL\n");
        }
        if(expect_node) {
            printf("         expected: " TINFO_FMT "\n", expected);
        } else {
            printf("         expected: NULL\n");
        }
    }
}
#define CHECK_NODE(actual, expected) check_node((actual), true, (expected), __FILE__, __LINE__, #actual)
#define CHECK_NULL(actual) check_node((actual), false, 0, __FILE__, __LINE__, #actual)

/* Tests of the module binary-tree */

static void test_empty(void) {
    TBinaryTree tree = binarytree_create();
    CHECK(binarytree_is_empty(tree));
    CHECK_INT(binarytree_count_nodes(tree), 0);
    CHECK_INT(binarytree_sum(tree), 0);
    CHECK_VISIT(binarytree_visit, tree, NULL, 0);
    CHECK_VISIT(binarytree_visit_preorder, tree, NULL, 0);
    binarytree_destroy(tree);
}

static void test_count_and_sum(void) {
    TBinaryTree tree = binarytree_create();
    tree = set_tree(tree, node(10, node(7, leaf(3), NULL), leaf(15)));
    CHECK(!binarytree_is_empty(tree));
    CHECK_INT(binarytree_count_nodes(tree), 4);
    CHECK_INT(binarytree_sum(tree), 35);
    tree = set_tree(tree, node(1, NULL, node(2, NULL, leaf(3))));
    CHECK_INT(binarytree_count_nodes(tree), 3);
    CHECK_INT(binarytree_sum(tree), 6);
    tree = set_tree(tree, node(-5, leaf(2), NULL)); // values may be negative
    CHECK_INT(binarytree_count_nodes(tree), 2);
    CHECK_INT(binarytree_sum(tree), -3);
    binarytree_destroy(tree);
}

static void test_visits(void) {
    TBinaryTree tree = binarytree_create();
    tree = set_tree(tree, slide_tree());
    const TInfo inorder[] = {3, 7, 10, 12, 15, 20, 23};
    CHECK_VISIT(binarytree_visit, tree, inorder, LENGTH(inorder));
    const TInfo preorder[] = {10, 7, 3, 15, 12, 20, 23};
    CHECK_VISIT(binarytree_visit_preorder, tree, preorder, LENGTH(preorder));
    binarytree_destroy(tree);
}

static void test_visits_not_bst(void) {
    TBinaryTree tree = binarytree_create();
    tree = set_tree(tree, node(1, node(2, leaf(4), leaf(5)), node(3, NULL, leaf(6))));
    const TInfo inorder[] = {4, 2, 5, 1, 3, 6};
    CHECK_VISIT(binarytree_visit, tree, inorder, LENGTH(inorder));
    const TInfo preorder[] = {1, 2, 4, 5, 3, 6};
    CHECK_VISIT(binarytree_visit_preorder, tree, preorder, LENGTH(preorder));
    binarytree_destroy(tree);
}

static void test_postorder(void) {
    TBinaryTree tree = binarytree_create();
    CHECK_VISIT(binarytree_visit_postorder, tree, NULL, 0);
    tree = set_tree(tree, leaf(7));
    const TInfo postorder_leaf[] = {7};
    CHECK_VISIT(binarytree_visit_postorder, tree, postorder_leaf, LENGTH(postorder_leaf));
    tree = set_tree(tree, slide_tree());
    const TInfo postorder_slide[] = {3, 7, 12, 23, 20, 15, 10};
    CHECK_VISIT(binarytree_visit_postorder, tree, postorder_slide, LENGTH(postorder_slide));
    tree = set_tree(tree, node(1, node(2, leaf(4), leaf(5)), node(3, NULL, leaf(6))));
    const TInfo postorder_not_bst[] = {4, 5, 2, 6, 3, 1};
    CHECK_VISIT(binarytree_visit_postorder, tree, postorder_not_bst, LENGTH(postorder_not_bst));
    binarytree_destroy(tree);
}

static void test_height(void) {
    TBinaryTree tree = binarytree_create();
    CHECK_INT(binarytree_height(tree), -1);
    tree = set_tree(tree, leaf(7));
    CHECK_INT(binarytree_height(tree), 0);
    tree = set_tree(tree, node(10, leaf(7), leaf(15)));
    CHECK_INT(binarytree_height(tree), 1);
    tree = set_tree(tree, slide_tree());
    CHECK_INT(binarytree_height(tree), 3);
    // a degenerate tree (a path) of n nodes has height n - 1
    tree = set_tree(tree, node(1, NULL, node(2, NULL, node(3, NULL, node(4, NULL, leaf(5))))));
    CHECK_INT(binarytree_height(tree), 4);
    tree = set_tree(tree, node(1, node(2, node(3, leaf(4), NULL), NULL), leaf(5))); // the longest path on the left
    CHECK_INT(binarytree_height(tree), 3);
    binarytree_destroy(tree);
}

static void test_leaves(void) {
    TBinaryTree tree = binarytree_create();
    CHECK_INT(binarytree_count_leaves(tree), 0);
    tree = set_tree(tree, leaf(7));
    CHECK_INT(binarytree_count_leaves(tree), 1);
    tree = set_tree(tree, slide_tree());
    CHECK_INT(binarytree_count_leaves(tree), 3);
    tree = set_tree(tree, node(1, NULL, node(2, NULL, node(3, NULL, leaf(4)))));
    CHECK_INT(binarytree_count_leaves(tree), 1);
    tree = set_tree(tree, node(1, node(2, leaf(4), leaf(5)), node(3, leaf(6), leaf(7)))); // complete: 2^h leaves
    CHECK_INT(binarytree_count_leaves(tree), 4);
    binarytree_destroy(tree);
}

static void test_balanced(void) {
    TBinaryTree tree = binarytree_create();
    CHECK(binarytree_is_height_balanced(tree));
    tree = set_tree(tree, leaf(7));
    CHECK(binarytree_is_height_balanced(tree));
    tree = set_tree(tree, node(10, leaf(7), NULL)); // heights 0 and -1
    CHECK(binarytree_is_height_balanced(tree));
    tree = set_tree(tree, node(10, node(7, leaf(3), NULL), NULL)); // at 10: heights 1 and -1
    CHECK(!binarytree_is_height_balanced(tree));
    tree = set_tree(tree, slide_tree());
    CHECK(binarytree_is_height_balanced(tree));
    // balanced at the root (heights 2 and 2), but not at 2 and 5
    tree = set_tree(tree, node(1, node(2, node(3, leaf(4), NULL), NULL), node(5, node(6, leaf(7), NULL), NULL)));
    CHECK(!binarytree_is_height_balanced(tree));
    binarytree_destroy(tree);
}

static const TestCase BINARYTREE_TESTS[] = {
    TEST_CASE(test_empty, "the empty tree"),
    TEST_CASE(test_count_and_sum, "number of nodes and sum of the values, for trees of different shapes"),
    TEST_CASE(test_visits, "symmetric (in-order) and pre-order visits of the tree in the slides"),
    TEST_CASE(test_visits_not_bst, "visits of a binary tree that is not a BST"),
    TEST_CASE(test_postorder, "post-order visit (exercise 1)"),
    TEST_CASE(test_height, "height: edges of the longest path from the root to a leaf, -1 if empty (exercise 1)"),
    TEST_CASE(test_leaves, "number of leaves (exercise 1)"),
    TEST_CASE(test_balanced, "height balance: at each node, subtree heights differ by at most 1 (exercise 3)"),
};

int binarytree_run_tests(int verbosity) {
    return run_tests("binary trees (binary-tree.h)", BINARYTREE_TESTS, LENGTH(BINARYTREE_TESTS), verbosity);
}

/* Tests of the module bst */

static void test_insert(void) {
    TBinaryTree tree = binarytree_create();
    tree = insert_value(tree, 10);
    CHECK_TREE(tree, leaf(10));
    const TInfo values[] = {7, 15, 3};
    tree = insert_values(tree, values, LENGTH(values));
    CHECK_TREE(tree, node(10, node(7, leaf(3), NULL), leaf(15)));
    const TInfo inorder[] = {3, 7, 10, 15};
    CHECK_VISIT(binarytree_visit, tree, inorder, LENGTH(inorder));
    binarytree_destroy(tree);
}

static void test_insert_equal(void) {
    TBinaryTree tree = binarytree_create();
    const TInfo values[] = {10, 7, 15, 3};
    tree = insert_values(tree, values, LENGTH(values));
    tree = insert_value(tree, 7);
    CHECK_TREE(tree, node(10, node(7, node(3, NULL, leaf(7)), NULL), leaf(15)));
    tree = insert_value(tree, 10);
    CHECK_TREE(tree, node(10, node(7, node(3, NULL, leaf(7)), leaf(10)), leaf(15)));
    CHECK_BST(tree);
    const TInfo inorder[] = {3, 7, 7, 10, 10, 15};
    CHECK_VISIT(binarytree_visit, tree, inorder, LENGTH(inorder));
    binarytree_destroy(tree);
}

static void test_insert_sorted(void) {
    TBinaryTree tree = binarytree_create();
    const TInfo values[] = {1, 2, 3, 4, 5};
    tree = insert_values(tree, values, LENGTH(values));
    CHECK_TREE(tree, node(1, NULL, node(2, NULL, node(3, NULL, node(4, NULL, leaf(5))))));
    binarytree_destroy(tree);
}

static void test_insert_order(void) {
    TBinaryTree tree = binarytree_create();
    const TInfo values[] = {4, 2, 6, 1, 3, 5, 7};
    tree = insert_values(tree, values, LENGTH(values));
    CHECK_TREE(tree, node(4, node(2, leaf(1), leaf(3)), node(6, leaf(5), leaf(7))));
    tree = set_tree(tree, binarytree_create());
    const TInfo other_order[] = {1, 3, 2, 7, 5, 4, 6};
    tree = insert_values(tree, other_order, LENGTH(other_order));
    CHECK_TREE(tree, node(1, NULL, node(3, leaf(2), node(7, node(5, leaf(4), leaf(6)), NULL))));
    const TInfo inorder[] = {1, 2, 3, 4, 5, 6, 7};
    CHECK_VISIT(binarytree_visit, tree, inorder, LENGTH(inorder));
    binarytree_destroy(tree);
}

static void test_search(void) {
    TBinaryTree tree = binarytree_create();
    CHECK_NULL(bst_search(tree, 10));
    const TInfo values[] = {10, 7, 15, 3};
    tree = insert_values(tree, values, LENGTH(values));
    CHECK_NODE(bst_search(tree, 10), 10);
    CHECK_NODE(bst_search(tree, 3), 3);
    CHECK_NODE(bst_search(tree, 15), 15);
    CHECK_NULL(bst_search(tree, 8));
    CHECK_NULL(bst_search(tree, 100));
    binarytree_destroy(tree);
}

static void test_min(void) {
    TBinaryTree tree = binarytree_create();
    CHECK_NULL(bst_search_min(tree));
    const TInfo values[] = {10, 7, 15, 3};
    tree = insert_values(tree, values, LENGTH(values));
    CHECK_NODE(bst_search_min(tree), 3);
    tree = insert_value(tree, 1);
    CHECK_NODE(bst_search_min(tree), 1);
    tree = set_tree(tree, node(10, NULL, leaf(15))); // no left subtree: the minimum is the root
    CHECK_NODE(bst_search_min(tree), 10);
    binarytree_destroy(tree);
}

static void test_delete_leaf(void) {
    TBinaryTree tree = binarytree_create();
    tree = set_tree(tree, node(10, node(7, leaf(3), NULL), leaf(15)));
    tree = delete_value(tree, 3);
    CHECK_TREE(tree, node(10, leaf(7), leaf(15)));
    binarytree_destroy(tree);
}

static void test_delete_one_child(void) {
    TBinaryTree tree = binarytree_create();
    tree = set_tree(tree, node(10, node(7, leaf(3), NULL), leaf(15)));
    tree = delete_value(tree, 7);
    CHECK_TREE(tree, node(10, leaf(3), leaf(15)));
    binarytree_destroy(tree);
}

static void test_delete_two_children(void) {
    TBinaryTree tree = binarytree_create();
    tree = set_tree(tree, slide_tree());
    tree = delete_value(tree, 15);
    CHECK_TREE(tree, node(10, node(7, leaf(3), NULL), node(20, leaf(12), leaf(23))));
    binarytree_destroy(tree);
}

static void test_delete_successor(void) {
    TBinaryTree tree = binarytree_create();
    tree = set_tree(tree, node(5, node(2, leaf(0), leaf(4)), node(8, leaf(6), leaf(10))));
    tree = delete_value(tree, 5); // the successor, 6, is not the right child of 5
    CHECK_TREE(tree, node(6, node(2, leaf(0), leaf(4)), node(8, NULL, leaf(10))));
    binarytree_destroy(tree);
}

static void test_delete_root(void) {
    TBinaryTree tree = binarytree_create();
    const TInfo values[] = {10, 7, 15};
    tree = insert_values(tree, values, LENGTH(values));
    tree = delete_value(tree, 10);
    CHECK_TREE(tree, node(15, leaf(7), NULL));
    tree = delete_value(tree, 15);
    CHECK_TREE(tree, leaf(7));
    tree = delete_value(tree, 7);
    CHECK(binarytree_is_empty(tree));
    binarytree_destroy(tree);
}

static void test_delete_missing(void) {
    TBinaryTree tree = binarytree_create();
    tree = delete_value(tree, 5);
    CHECK(binarytree_is_empty(tree));
    const TInfo values[] = {10, 7, 15};
    tree = insert_values(tree, values, LENGTH(values));
    tree = delete_value(tree, 8);
    tree = delete_value(tree, 20);
    CHECK_TREE(tree, node(10, leaf(7), leaf(15)));
    binarytree_destroy(tree);
}

static void test_delete_equal(void) {
    TBinaryTree tree = binarytree_create();
    const TInfo values[] = {10, 7, 7};
    tree = insert_values(tree, values, LENGTH(values));
    tree = delete_value(tree, 7);
    CHECK_TREE(tree, node(10, leaf(7), NULL));
    tree = set_tree(tree, node(5, leaf(3), node(8, leaf(8), NULL)));
    tree = delete_value(tree, 5); // the successor 8 replaces 5, and the other 8 is in its right subtree
    CHECK_TREE(tree, node(8, leaf(3), leaf(8)));
    CHECK_BST(tree);
    binarytree_destroy(tree);
}

static void test_max(void) {
    TBinaryTree tree = binarytree_create();
    CHECK_NULL(bst_search_max(tree));
    const TInfo values[] = {10, 7, 15, 3};
    tree = insert_values(tree, values, LENGTH(values));
    CHECK_NODE(bst_search_max(tree), 15);
    const TInfo more_values[] = {20, 17};
    tree = insert_values(tree, more_values, LENGTH(more_values));
    CHECK_NODE(bst_search_max(tree), 20);
    tree = set_tree(tree, node(10, node(7, leaf(3), NULL), NULL)); // no right subtree: the maximum is the root
    CHECK_NODE(bst_search_max(tree), 10);
    binarytree_destroy(tree);
}

static void test_init(void) {
    const TInfo values[] = {10, 7, 15, 3};
    TBinaryTree tree = init_values(values, LENGTH(values));
    CHECK_TREE(tree, node(10, node(7, leaf(3), NULL), leaf(15)));
    binarytree_destroy(tree);
    const TInfo other_values[] = {5, 2, 8, 0, 6, 4, 10};
    tree = init_values(other_values, LENGTH(other_values));
    CHECK_TREE(tree, node(5, node(2, leaf(0), leaf(4)), node(8, leaf(6), leaf(10))));
    binarytree_destroy(tree);
    const TInfo sorted_values[] = {1, 2, 3};
    tree = init_values(sorted_values, LENGTH(sorted_values));
    CHECK_TREE(tree, node(1, NULL, node(2, NULL, leaf(3))));
    binarytree_destroy(tree);
    tree = init_values(NULL, 0);
    CHECK(binarytree_is_empty(tree));
    binarytree_destroy(tree);
}

static void test_tree_sort(void) {
    TInfo values[] = {5, 2, 8, 0, 6, 4, 10};
    const TInfo sorted[] = {0, 2, 4, 5, 6, 8, 10};
    tree_sort(values, LENGTH(values));
    CHECK_VALUES(values, sorted, LENGTH(sorted));
    TInfo repeated[] = {3, 1, 3, 2, 1};
    const TInfo repeated_sorted[] = {1, 1, 2, 3, 3};
    tree_sort(repeated, LENGTH(repeated));
    CHECK_VALUES(repeated, repeated_sorted, LENGTH(repeated_sorted));
    TInfo decreasing[] = {9, 8, 7, 6, 5, 4, 3, 2, 1};
    const TInfo decreasing_sorted[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    tree_sort(decreasing, LENGTH(decreasing));
    CHECK_VALUES(decreasing, decreasing_sorted, LENGTH(decreasing_sorted));
    TInfo negative[] = {-4, 0, -7};
    const TInfo negative_sorted[] = {-7, -4, 0};
    tree_sort(negative, LENGTH(negative));
    CHECK_VALUES(negative, negative_sorted, LENGTH(negative_sorted));
}

static void test_delete_many(void) {
    // inserts 0, 1, ..., N-1 in a scattered order (i * 7 mod N: as 7 and N are coprime, each value once), then deletes
    // them in another order (i * 11 mod N), checking the tree after each deletion
    enum { N = 20 };
    TInfo values[N];
    for(int i = 0; i < N; i++) {
        values[i] = (i * 7) % N;
    }
    TBinaryTree tree = binarytree_create();
    tree = insert_values(tree, values, N);
    for(int i = 0; i < N; i++) {
        const TInfo value = (i * 11) % N;
        tree = delete_value(tree, value);
        CHECK_BST(tree);
        CHECK_INT(binarytree_count_nodes(tree), N - 1 - i);
        CHECK_NULL(bst_search(tree, value));
    }
    CHECK(binarytree_is_empty(tree));
    binarytree_destroy(tree);
}

static const TestCase BST_TESTS[] = {
    TEST_CASE(test_insert, "insertion as leaves into an empty BST"),
    TEST_CASE(test_insert_equal, "a value equal to the one of a node goes to its left subtree"),
    TEST_CASE(test_insert_sorted, "values inserted in increasing order give a degenerate BST (a path)"),
    TEST_CASE(test_insert_order, "the same values, inserted in different orders, give different BSTs"),
    TEST_CASE(test_search, "search of values present and not"),
    TEST_CASE(test_min, "minimum"),
    TEST_CASE(test_delete_leaf, "deletion of a leaf (case 1 in the slides)"),
    TEST_CASE(test_delete_one_child, "deletion of a node with one child (case 2)"),
    TEST_CASE(test_delete_two_children, "deletion of a node with two children, replaced by its successor (case 3)"),
    TEST_CASE(test_delete_successor, "deletion of a node whose successor is not its right child"),
    TEST_CASE(test_delete_root, "deletions of the root, until the tree is empty"),
    TEST_CASE(test_delete_missing, "deleting a missing value leaves the tree unchanged"),
    TEST_CASE(test_delete_equal, "with equal values, a single node is deleted"),
    TEST_CASE(test_max, "maximum (exercise 2)"),
    TEST_CASE(test_init, "creation of a BST from an array of values, inserted in order (exercise 2)"),
    TEST_CASE(test_tree_sort, "sorting with a BST: tree sort (exercise 4)"),
    TEST_CASE(test_delete_many, "many insertions and deletions, checking the BST after each deletion (exercise 5)"),
};

int bst_run_tests(int verbosity) {
    return run_tests("binary search trees (bst.h)", BST_TESTS, LENGTH(BST_TESTS), verbosity);
}

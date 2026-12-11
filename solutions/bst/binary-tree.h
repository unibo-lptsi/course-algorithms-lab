/**
 * Module binary-tree: binary trees (interface).
 *
 * A binary tree is either empty (NULL) or a node with a value and two (disjoint) binary trees, its left and
 * right subtrees. A tree is represented by a pointer to its root (TBinaryTree), as in the slides.
 *
 * NB:
 *  - the nodes are allocated (with malloc) by node_create, and freed by node_destroy (a node) or by
 *    binarytree_destroy (a whole tree); after binarytree_destroy(tree), tree must no longer be used;
 *  - a function that may change the root (e.g. bst_insert, see bst.h) returns the new root, which the caller
 *    must store: tree = bst_insert(tree, 42);
 *  - the functions are recursive: they use O(h) space on the stack, with h the height of the tree.
 */
#ifndef BINARY_TREE_H
#define BINARY_TREE_H

#include <stdbool.h>

typedef int TInfo;
#define TINFO_FMT "%d" // printf format of TInfo: change it together with the typedef

typedef struct SNode {
    TInfo info;          // the value of the node
    struct SNode *left;  // the left subtree (NULL if empty)
    struct SNode *right; // the right subtree (NULL if empty)
} TNode;
typedef TNode* TBinaryTree; // a tree is represented by a pointer to its root (NULL: the empty tree)

// Makes the compiler warn when the result of a function is ignored (gcc and clang only), e.g. for
// bst_insert(tree, 42); in place of tree = bst_insert(tree, 42);
#if defined(__GNUC__)
#define WARN_UNUSED_RESULT __attribute__((warn_unused_result))
#else
#define WARN_UNUSED_RESULT
#endif

/* Operations on nodes */

// Creates (with malloc) a node with the given value and no children (if malloc fails, it exits)
TNode *node_create(TInfo value);
// Frees a node (not its children)
void node_destroy(TNode* node);

/* Creation and destruction of binary trees */

// Returns the empty tree
TBinaryTree binarytree_create(void);
// Frees all the nodes of tree
void binarytree_destroy(TBinaryTree tree);

/* Visits: f is applied to the value of each node, in the order of the visit */

// Symmetric (in-order) visit: left subtree, node, right subtree
void binarytree_visit(TBinaryTree tree, void (*f)(TInfo));
// Pre-order visit: node, left subtree, right subtree
void binarytree_visit_preorder(TBinaryTree tree, void (*f)(TInfo));
// Post-order visit: left subtree, right subtree, node (EXERCISE 1)
void binarytree_visit_postorder(TBinaryTree tree, void (*f)(TInfo));

/* Queries */

bool binarytree_is_empty(TBinaryTree tree);
// Number of nodes
int binarytree_count_nodes(TBinaryTree tree);
// Sum of the values of the nodes (0 for the empty tree)
int binarytree_sum(TBinaryTree tree);
// Height: number of edges of the longest path from the root to a leaf; -1 for the empty tree (EXERCISE 1)
int binarytree_height(TBinaryTree tree);
// Number of leaves, i.e. nodes without children (EXERCISE 1)
int binarytree_count_leaves(TBinaryTree tree);
// true iff, for each node, the heights of its two subtrees differ by at most 1 (EXTRA EXERCISE 3)
bool binarytree_is_height_balanced(TBinaryTree tree);

// Prints tree on stdout, a node per line, indented by depth (L: left child, R: right child): useful for debugging
void binarytree_print(TBinaryTree tree);

#endif // BINARY_TREE_H

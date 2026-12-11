/**
 * Module bst: binary search trees (interface).
 *
 * A BST is a binary tree (same data structure: TNode, TBinaryTree, see binary-tree.h) with the BST property:
 * for each node n, the values in the left subtree of n are <= the value of n, and those in the right subtree
 * are >= it. So the operations of binary trees (visits, height, ...) can be used on BSTs as they are.
 *
 * NB:
 *  - the BST property holds only if the tree is modified exclusively with bst_insert and bst_delete;
 *  - bst_insert and bst_delete return the root, which may change: tree = bst_insert(tree, 42);
 *  - equal values are allowed: bst_insert puts a value equal to the one of a node in its left subtree.
 */
#ifndef BST_H
#define BST_H

#include <stdbool.h>

#include "binary-tree.h"

/* Comparison of values (in generic binary trees it is not needed) */

bool equal(TInfo a, TInfo b);
bool less(TInfo a, TInfo b);

/* Search: they exploit the BST property, visiting a single root-leaf path: O(h) */

// Returns a node with the given value, or NULL if there is none
TNode *bst_search(TBinaryTree tree, TInfo value);
// Returns the node with the minimum value, or NULL if the tree is empty
TNode *bst_search_min(TBinaryTree tree);
// Returns the node with the maximum value, or NULL if the tree is empty (EXERCISE 2)
TNode *bst_search_max(TBinaryTree tree);

/* Modification: they preserve the BST property, and return the new root */

// Inserts info as a leaf; returns the new root
WARN_UNUSED_RESULT TBinaryTree bst_insert(TBinaryTree tree, TInfo info);
// Deletes (and frees) a node with value info, if any; returns the new root
WARN_UNUSED_RESULT TBinaryTree bst_delete(TBinaryTree tree, TInfo info);

/* Construction */

// Returns a new BST with the values values[0..nvalues-1], inserted in this order with bst_insert (EXERCISE 2)
WARN_UNUSED_RESULT TBinaryTree bst_init(const TInfo* values, int nvalues);

// Sorts values[0..nvalues-1] in non-decreasing order, with a BST: tree sort (EXTRA EXERCISE 4)
void bst_tree_sort(TInfo* values, int nvalues);

#endif // BST_H

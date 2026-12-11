/**
 * Module bst: binary search trees (implementation). The interface is in bst.h.
 */
#include "bst.h"

#include <stddef.h>

/* Comparison of values */

bool equal(TInfo a, TInfo b) {
    return a == b;
}

bool less(TInfo a, TInfo b) {
    return a < b;
}

/* Search */

TNode *bst_search(TBinaryTree tree, TInfo value) {
    if(tree == NULL || equal(value, tree->info)) return tree;
    return bst_search(less(value, tree->info) ? tree->left : tree->right, value);
} // direct, linear, tail recursion

TNode *bst_search_min(TBinaryTree tree) {
    if(tree == NULL || tree->left == NULL) return tree;
    return bst_search_min(tree->left);
}

TNode *bst_search_max(TBinaryTree tree) {
    // symmetric to bst_search_min: the maximum is the right-most node
    if(tree == NULL || tree->right == NULL) return tree;
    return bst_search_max(tree->right);
}

/* Modification */

TBinaryTree bst_insert(TBinaryTree tree, TInfo info) {
    if(tree == NULL) {
        return node_create(info);
    } else {
        if(less(info, tree->info) || equal(info, tree->info)) { // equal values go to the left (CLRS: to the right)
            tree->left = bst_insert(tree->left, info);
        } else {
            tree->right = bst_insert(tree->right, info);
        }
        return tree;
    }
}

TBinaryTree bst_delete(TBinaryTree tree, TInfo info) {
    if(tree == NULL) return tree;
    if(equal(tree->info, info)) { // node to be removed FOUND
        if(tree->left != NULL && tree->right != NULL) { // two children: replaced by its successor
            TNode *min = bst_search_min(tree->right);
            tree->info = min->info;
            // NB: the successor is deleted from the right subtree (where it has no left child, so case 1 or 2),
            // not from min->right, which would lose the rest of the right subtree
            tree->right = bst_delete(tree->right, min->info);
            return tree;
        } else if(tree->left == NULL && tree->right == NULL) { // leaf (no children)
            node_destroy(tree);
            return NULL;
        } else { // one child => return that child
            TBinaryTree result = tree->left != NULL ? tree->left : tree->right;
            node_destroy(tree);
            return result;
        }
    } else { // node to be removed NOT YET FOUND => search
        if(less(tree->info, info)) {
            tree->right = bst_delete(tree->right, info);
        } else {
            tree->left = bst_delete(tree->left, info);
        }
        return tree;
    }
}

/* Construction */

TBinaryTree bst_init(const TInfo* values, int nvalues) {
    TBinaryTree tree = binarytree_create();
    for(int i = 0; i < nvalues; i++) {
        tree = bst_insert(tree, values[i]); // NB: the root changes at the first insertion
    }
    return tree;
}

// Writes the values of tree, in in-order, to values[i], values[i+1], ...: returns the index after the last one written.
// NB: binarytree_visit would pass f only the value of each node, so f could know where to write it only through
// global variables; here, the index is passed and returned explicitly
static int store_inorder(TBinaryTree tree, TInfo* values, int i) {
    if(tree == NULL) return i;
    i = store_inorder(tree->left, values, i);
    values[i++] = tree->info;
    return store_inorder(tree->right, values, i);
}

void bst_tree_sort(TInfo* values, int nvalues) {
    TBinaryTree tree = bst_init(values, nvalues);
    store_inorder(tree, values, 0);
    binarytree_destroy(tree);
}

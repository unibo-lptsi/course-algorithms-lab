/**
 * Module binary-tree: binary trees (implementation). The interface is in binary-tree.h.
 */
#include "binary-tree.h"

#include <stdio.h>
#include <stdlib.h>

/* Operations on nodes */

TNode *node_create(TInfo value) {
    TNode *node = (TNode*) malloc(sizeof(TNode));
    if(node == NULL) {
        // returning NULL would make e.g. bst_insert lose the value silently (see list_create in the lab hashtables)
        fprintf(stderr, "ERROR: malloc failed; exiting.\n");
        exit(EXIT_FAILURE);
    }
    node->info = value;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void node_destroy(TNode* node) {
    free(node);
}

/* Creation and destruction of binary trees */

TBinaryTree binarytree_create(void) {
    return NULL;
}

void binarytree_destroy(TBinaryTree tree) {
    // NB: in post-order: the children must be freed before the node, whose fields can no longer be read after free
    if(tree != NULL) {
        binarytree_destroy(tree->left);
        binarytree_destroy(tree->right);
        node_destroy(tree);
    }
}

/* Visits */

void binarytree_visit(TBinaryTree tree, void (*f)(TInfo)) {
    if(tree != NULL) {
        binarytree_visit(tree->left, f);
        f(tree->info);
        binarytree_visit(tree->right, f);
    }
}

void binarytree_visit_preorder(TBinaryTree tree, void (*f)(TInfo)) {
    if(tree != NULL) {
        f(tree->info);
        binarytree_visit_preorder(tree->left, f);
        binarytree_visit_preorder(tree->right, f);
    }
}

void binarytree_visit_postorder(TBinaryTree tree, void (*f)(TInfo)) {
    if(tree != NULL) {
        binarytree_visit_postorder(tree->left, f);
        binarytree_visit_postorder(tree->right, f);
        f(tree->info);
    }
}

/* Queries */

bool binarytree_is_empty(TBinaryTree tree) {
    return tree == NULL;
}

int binarytree_count_nodes(TBinaryTree tree) {
    if(binarytree_is_empty(tree)) return 0;
    return 1 + binarytree_count_nodes(tree->left) + binarytree_count_nodes(tree->right);
}

int binarytree_sum(TBinaryTree tree) {
    if(binarytree_is_empty(tree)) return 0;
    return tree->info + binarytree_sum(tree->left) + binarytree_sum(tree->right);
}

int binarytree_height(TBinaryTree tree) {
    // By convention, the empty tree has height -1 (and a single-node tree has height 0)
    if(binarytree_is_empty(tree)) return -1;
    const int hleft = binarytree_height(tree->left);
    const int hright = binarytree_height(tree->right);
    return 1 + (hleft >= hright ? hleft : hright);
}

int binarytree_count_leaves(TBinaryTree tree) {
    if(binarytree_is_empty(tree)) return 0;
    if(tree->left == NULL && tree->right == NULL) return 1;
    return binarytree_count_leaves(tree->left) + binarytree_count_leaves(tree->right);
}

// Returns the height of tree if it is height-balanced, otherwise -2: so a single post-order visit, O(n),
// both checks the balance and computes the heights
static int balanced_height(TBinaryTree tree) {
    if(binarytree_is_empty(tree)) return -1;
    const int hleft = balanced_height(tree->left);
    if(hleft == -2) return -2;
    const int hright = balanced_height(tree->right);
    if(hright == -2) return -2;
    if(hleft - hright > 1 || hright - hleft > 1) return -2;
    return 1 + (hleft >= hright ? hleft : hright);
}

bool binarytree_is_height_balanced(TBinaryTree tree) {
    return balanced_height(tree) != -2;
}

/* Printing */

// Prints the subtree tree (not empty), whose root has the given depth, preceded by label (e.g. "L: ")
static void print_subtree(TBinaryTree tree, int depth, const char* label) {
    // NB: "%*s" prints "" padded to 2*depth spaces: no buffer (of a size that a deep tree could exceed) is needed
    printf("%*s%s[" TINFO_FMT "]\n", 2 * depth, "", label, tree->info);
    if(tree->left != NULL) print_subtree(tree->left, depth + 1, "L: ");
    if(tree->right != NULL) print_subtree(tree->right, depth + 1, "R: ");
}

void binarytree_print(TBinaryTree tree) {
    if(binarytree_is_empty(tree)) {
        printf("(empty tree)\n");
    } else {
        print_subtree(tree, 0, "");
    }
}

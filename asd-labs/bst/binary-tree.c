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
    // TODO: implement this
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
    return -1; // TODO: implement this
}

int binarytree_count_leaves(TBinaryTree tree) {
    return -1; // TODO: implement this
}


bool binarytree_is_height_balanced(TBinaryTree tree) {
    return false; // TODO: implement this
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

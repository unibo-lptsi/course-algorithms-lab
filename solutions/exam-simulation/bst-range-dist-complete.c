#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

typedef int TInfo;
typedef struct SBSTNode {
    TInfo info;
    struct SBSTNode *left;
    struct SBSTNode *right;
} BSTNode;
typedef BSTNode* TBTree;

bool equal(TInfo a, TInfo b) {
    return a == b;
}

bool less(TInfo a, TInfo b) {
    return a < b;
}

// Operations on nodes
BSTNode *bst_node_create(TInfo value);
void bst_node_destroy(BSTNode* node);

// Creation and destruction of btrees
TBTree bst_create();
void bst_destroy(TBTree);

// Operations on btrees
void bst_visit(TBTree tree, void (*f)(TInfo));
void bst_visit_preorder(TBTree tree, void (*f)(TInfo));
void bst_visit_postorder(TBTree tree, void (*f)(TInfo));
BSTNode *bst_search(TBTree tree, TInfo value);
TBTree bst_insert(TBTree tree, TInfo info);
bool bst_is_empty(TBTree tree);
int bst_height(TBTree tree);
BSTNode* bst_search_min(TBTree tree);

/* 
 * Si osservi la struttura dati SBSTNode, che rappresenta un albero binario di ricerca, e si implementino le funzioni:
 *   1) bst_range(TBTree tree): che restituisce la differenza tra il valore massimo e il valore minimo contenuti nel `tree`
 *      (se l'albero e' vuoto, restituisce 0)
 *   2) bst_distance(TBTree tree, BSTNode* node): che restituisce la distanza (numero di archi) tra il nodo `node` e la radice dell'albero `tree`
 *      (se `node` e' NULL o non appartiene all'albero `tree`, restituisce -1)
 *   3) bst_check_complete(TBTree tree): che restituisce true se l'albero `tree` e' completo; 
 *   si ricorda che un albero binario e' completo se tutti i nodi interni hanno esattamente due figli e tutte le foglie sono allo stesso livello.
 * Le funzioni da implementare sono riportate dopo la lista dei prototipi di funzione:
 *   si vedano i corpi vuoti con il commento // TODO.
 * Se lo si ritiene opportuno, si possono definire funzioni ausiliarie.
 * SUGGERIMENTO: si osservino le funzioni già fornite e implementate.
 *
 * NOTE GENERALI:
 * *) ATTENZIONE: la propria soluzione va inserita nella porzione del sorgente inclusa tra i commenti single-line
 * `// STUDENT-SOLUTION-START` e  `// STUDENT-SOLUTION-END`.
 * Codice scritto al di fuori di tali commenti non sara' considerato durante la valutazione.
 * *) E' possibile definire piu' funzioni ausiliarie qualora lo si ritenga opportuno.
 * Ma lo si faccia all'interno dei commenti, come indicato nel punto precedente.
 * *) ATTENZIONE: la soluzione potrebbe essere confrontata con quella dei colleghi mediante strumenti automatici al fine
 * di rilevare potenziali copiature. Il controllo e' resistente a rename di variabili, spezzamento di espressioni etc.
 * Qualora vengano riscontrate similarita' importanti, e' possibile che la prova possa venire annullata, e che ulteriori
 * modalita' di verifica di competenze (ad es., prove orali) siano attuate.
 */

// STUDENT-SOLUTION-START
// simmetrica a bst_search_min: il massimo e' il nodo piu' a destra
BSTNode* bst_search_max(TBTree tree) {
    if (tree == NULL || tree->right == NULL) return tree;
    return bst_search_max(tree->right);
}

// O(h): due cammini dalla radice (al nodo piu' a sinistra e a quello piu' a destra)
int bst_range(TBTree tree) {
    if (tree == NULL) return 0;
    BSTNode *minNode = bst_search_min(tree);
    BSTNode *maxNode = bst_search_max(tree);
    return maxNode->info - minNode->info;
}

// O(h): un solo cammino dalla radice, come nella ricerca
int bst_distance(TBTree tree, BSTNode* node) {
    if (tree == NULL || node == NULL) return -1; // nodo non presente nell'albero
    if (tree == node) return 0; // confronto per identita' (puntatori), non per valore: gestisce i duplicati
    // come in bst_insert: i valori <= alla chiave corrente stanno nel sottoalbero sinistro
    bool goLeft = less(node->info, tree->info) || equal(node->info, tree->info);
    int dist = bst_distance(goLeft ? tree->left : tree->right, node);
    return dist == -1 ? -1 : dist + 1;
}

// un albero e' completo se e solo se, per ogni nodo, i due sottoalberi hanno la stessa altezza
// (per convenzione, l'albero vuoto, di altezza -1, e' completo)
// O(n h): Theta(n log n) su un albero completo, perche' calcola l'altezza dei sottoalberi di ogni nodo
int bst_check_complete(TBTree tree) {
    if (tree == NULL) return 1;
    int leftHeight = bst_height(tree->left);
    int rightHeight = bst_height(tree->right);
    if (leftHeight != rightHeight) return 0;
    return bst_check_complete(tree->left) && bst_check_complete(tree->right);
}

// esercizio 6 (EXTRA): versione in tempo Theta(n), con una sola visita in post-ordine:
// complete_height restituisce l'altezza dell'albero se e' completo, -2 altrimenti
int complete_height(TBTree tree) {
    if (tree == NULL) return -1;
    int leftHeight = complete_height(tree->left);
    if (leftHeight == -2) return -2;
    int rightHeight = complete_height(tree->right);
    if (rightHeight == -2 || leftHeight != rightHeight) return -2;
    return leftHeight + 1;
}

int bst_check_complete_linear(TBTree tree) {
    return complete_height(tree) != -2;
}
// STUDENT-SOLUTION-END

BSTNode *bst_node_create(TInfo value) {
    BSTNode *node = (BSTNode*) malloc(sizeof(BSTNode));
    node->info = value;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void bst_node_destroy(BSTNode* node) {
    free(node);
}

/* Returns an empty binary tree */
TBTree bst_create() {
    return NULL;
}

void bst_destroy(TBTree tree) {
    if(tree != NULL) {
        bst_destroy(tree->left);
        bst_destroy(tree->right);
        bst_node_destroy((BSTNode*) tree);
    }
}

// Operations on btrees

int bst_height(TBTree tree) {
    if(tree == NULL) return -1;
    int leftHeight = bst_height(tree->left);
    int rightHeight = bst_height(tree->right);
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

void bst_visit(TBTree tree, void (*f)(TInfo)) {
    if(tree != NULL) {
        bst_visit(tree->left, f);
        f(tree->info);
        bst_visit(tree->right, f);
    }
}

void bst_visit_preorder(TBTree tree, void (*f)(TInfo)) {
    if(tree != NULL) {
        f(tree->info);
        bst_visit_preorder(tree->left, f);
        bst_visit_preorder(tree->right, f);
    }
}

char *spacing(int level, char* s) {
    int i=0;
    for(; i<(level * 2); i++) {
        s[i] = ' ';
    }
    s[i] = '\0';
    return s;
}

void bst_print_preorder(TBTree tree, int level) {
    if(tree != NULL) {
        char c[200];
        printf("[%d]", tree->info);
        spacing(level+1, c);
        if(tree->left != NULL) printf("\n%s L: ", c);
        bst_print_preorder(tree->left, level+1);
        if(tree->right != NULL) printf("\n%s R: ", c);
        bst_print_preorder(tree->right, level+1);
    }
}

void bst_visit_postorder(TBTree tree, void (*f)(TInfo)) {
    if(tree != NULL) {
        bst_visit_postorder(tree->left, f);
        bst_visit_postorder(tree->right, f);
        f(tree->info);
    }
}

TBTree bst_insert(TBTree tree, TInfo info) {
    if(tree == NULL) {
        return bst_node_create(info);
    } else {
        if(less(info, tree->info) || equal(info, tree->info) ) {
            tree->left = bst_insert(tree->left, info);
        } else {
            tree->right = bst_insert(tree->right, info);
        }
        return tree;
    }
}

BSTNode *bst_search(TBTree tree, TInfo value) {
    if(tree == NULL || equal(value, tree->info)) return tree;
    return bst_search(less(value, tree->info) ? tree->left : tree->right, value);
}

BSTNode *bst_search_min(TBTree tree) {
    if(tree == NULL || tree->left == NULL) return tree;
    return bst_search_min(tree->left);
}

TBTree bst_init(TInfo* entries, int nentries) {
    TBTree t = NULL;
    for(int i = 0; i < nentries; i++) {
        t = bst_insert(t, entries[i]);
    }
    return t;
}

bool bst_is_empty(TBTree tree) {
    return tree == NULL;
}

void print_node(TInfo i) {
    printf("(%d)", i);
}

int n_tests = 0, n_succ_tests = 0;

// funzione di test generica per funzioni che restituiscono un intero
void test_bst_fun(char *testName, int (*f)(TBTree), TBTree tree, int expected) {
    n_tests++;
    int result = f(tree);
    printf("\n### Test: %s\nInput tree:\n", testName);
    bst_print_preorder(tree, 0);
    printf("\nExpected: %d, got: %d\n", expected, result);
    printf("TEST RESULT: %s\n", result == expected ? "OK" : "FAIL (!!!)");
    n_succ_tests += (result == expected);
}

// Funzione generica per funzioni che restituiscono un intero e accettano oltre all'albero un nodo
void test_bst_fun_node(char *testName, int (*f)(TBTree, BSTNode*), TBTree tree, BSTNode* node, int expected) {
    n_tests++;
    int result = f(tree, node);
    printf("\n### Test: %s\nInput tree:\n", testName);
    bst_print_preorder(tree, 0);
    if (node != NULL) printf("\nInput node: (%d)", node->info); else printf("\nInput node: NULL");
    printf("\nExpected: %d, got: %d\n", expected, result);
    printf("TEST RESULT: %s\n", result == expected ? "OK" : "FAIL (!!!)");
    n_succ_tests += (result == expected);
}

int main() {
    // Test fixture: one tree with 4 nodes, a complete tree (7 nodes),
    // and two trees whose internal nodes all have two children but which are not complete (5 and 13 nodes);
    // in the 13-node tree, the two subtrees of the root also have the same height
    TInfo entries[] = {88, 10, 15, 17};
    TBTree tree = bst_init(entries, 4);   

    TInfo entries_complete_tree[] = {4, 2, 6, 1, 3, 5, 7};
    TBTree complete_tree = bst_init(entries_complete_tree, 7);

    TInfo entries_full_tree[] = {4, 2, 6, 1, 3};
    TBTree full_tree = bst_init(entries_full_tree, 5);

    TInfo entries_full_tree2[] = {8, 4, 12, 2, 6, 10, 14, 1, 3, 5, 7, 13, 15};
    TBTree full_tree2 = bst_init(entries_full_tree2, 13);
    
    // Test 1: range dei valori (differenza tra max e min)
    test_bst_fun("Range of values", bst_range, tree, 88 - 10);
    test_bst_fun("Range of values", bst_range, complete_tree, 7 - 1);

    // Test 2: distanza (n. di archi) del nodo fornito dalla radice
    BSTNode* node = bst_search(tree, 15);
    test_bst_fun_node("Distance from node to root", bst_distance, tree, node, 2);
    node = bst_search(complete_tree, 2);
    test_bst_fun_node("Distance from node to root", bst_distance, complete_tree, node, 1);

    // Test 3: check albero completo
    test_bst_fun("Check complete tree (neg)", bst_check_complete, tree, 0);
    test_bst_fun("Check complete tree (pos)", bst_check_complete, complete_tree, 1);
    test_bst_fun("Check complete tree (neg: internal nodes with two children, leaves at different levels)", bst_check_complete, full_tree, 0);
    test_bst_fun("Check complete tree (neg: as above, and the subtrees of the root have the same height)", bst_check_complete, full_tree2, 0);

    // esercizio 5 (EXTRA): casi previsti dal testo, ma non coperti dai test precedenti
    TBTree empty_tree = bst_create();
    TInfo entries_single[] = {42};
    TBTree single_tree = bst_init(entries_single, 1);
    TInfo entries_dup[] = {5, 5, 5}; // valori uguali: vanno a sinistra (si veda bst_insert)
    TBTree dup_tree = bst_init(entries_dup, 3);
    test_bst_fun("Range of values (empty tree)", bst_range, empty_tree, 0);
    test_bst_fun("Range of values (single node)", bst_range, single_tree, 0);
    test_bst_fun_node("Distance from node to root (the root)", bst_distance, tree, tree, 0);
    test_bst_fun_node("Distance from node to root (NULL node)", bst_distance, tree, NULL, -1);
    test_bst_fun_node("Distance from node to root (empty tree)", bst_distance, empty_tree, tree, -1);
    // un nodo con lo stesso valore di un nodo dell'albero, ma che non vi appartiene: il confronto va fatto sui puntatori
    BSTNode* other_node = bst_node_create(15);
    test_bst_fun_node("Distance from node to root (node not in the tree, same value as a node in it)", bst_distance, tree, other_node, -1);
    bst_node_destroy(other_node);
    test_bst_fun_node("Distance from node to root (duplicates: the deepest 5)", bst_distance, dup_tree, dup_tree->left->left, 2);
    test_bst_fun("Check complete tree (empty tree: complete by convention)", bst_check_complete, empty_tree, 1);
    test_bst_fun("Check complete tree (single node)", bst_check_complete, single_tree, 1);
    test_bst_fun("Check complete tree (neg: degenerate tree)", bst_check_complete, dup_tree, 0);
    // esercizio 6 (EXTRA): versione in tempo lineare, sugli stessi alberi
    TBTree trees[] = {tree, complete_tree, full_tree, full_tree2, empty_tree, single_tree, dup_tree};
    int expected_complete[] = {0, 1, 0, 0, 1, 1, 0};
    for (int i = 0; i < 7; i++) {
        test_bst_fun("Check complete tree (linear version)", bst_check_complete_linear, trees[i], expected_complete[i]);
    }
    bst_destroy(single_tree);
    bst_destroy(dup_tree);

    bst_destroy(tree);
    bst_destroy(complete_tree);
    bst_destroy(full_tree);
    bst_destroy(full_tree2);

    // print summary of tests
    printf("\n=== SUCCESS %d OUT OF %d TESTS ===\n", n_succ_tests, n_tests);
    return 0;
}
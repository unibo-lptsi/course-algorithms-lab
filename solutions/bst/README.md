# Lab `bst`: alberi binari di ricerca

Si consideri il file `binary-search-trees.c`. Viene data un'implementazione degli alberi binari di ricerca (BST).

* Si studi il sorgente fornito: si osservi la definizione della struttura dati, e le implementazioni delle funzioni fornite (ad es. per creare, distruggere, o stampare alberi). 
* Si implementino le seguenti funzioni: 
    * `bst_init`: inizializza un BST con l'array di valori dato
    * `bst_visit_postorder`: effettua la visita in profondità post-ordine (nodo corrente dopo i sottoalberi)
    * `bst_height`: calcola l'altezza di un BST
    * `bst_count_leaves`: conta quante foglie sono presenti in un BST

## Soluzioni

- `binary-search-trees.c`
    - `bst_init` parte dall'albero vuoto (`bst_create()`) e inserisce uno alla volta i valori dell'array mediante `bst_insert`, riassegnando ogni volta la radice restituita
    - `bst_visit_postorder` visita ricorsivamente il sottoalbero sinistro, poi quello destro, e solo infine applica `f` al nodo corrente (output atteso nel test: `(3)(7)(15)(10)`)
    - `bst_height` è ricorsiva: per convenzione l'albero vuoto ha altezza -1 (quindi un albero con un solo nodo ha altezza 0), altrimenti l'altezza è 1 + il massimo tra le altezze dei due sottoalberi (nel test: 2)
    - `bst_count_leaves` è ricorsiva: l'albero vuoto ha 0 foglie, un nodo senza figli è una foglia, altrimenti si sommano le foglie dei due sottoalberi (nel test: 4)

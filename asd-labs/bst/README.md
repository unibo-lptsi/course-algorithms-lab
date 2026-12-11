# Lab `bst`: alberi binari e alberi binari di ricerca

## Esercizi

1. [Tempo stimato: 40'] **Alberi binari** (modulo `binary-tree`)
    - **Studiare** i sorgenti (si veda la sezione [Sorgenti e compilazione](#sorgenti-e-compilazione)):
        - si compili ed **esegua** il programma, che esegue i test dei moduli `binary-tree` e `bst`: inizialmente falliscono i test delle funzioni ancora da implementare, la cui descrizione indica l'esercizio (ad es. `test_height`, esercizio 1)
        - si studi l'interfaccia `binary-tree.h`, con la struttura dati delle slide (`TNode`, `TBinaryTree`), e l'implementazione `binary-tree.c`, in particolare le visite e le funzioni ricorsive già implementate (ad es. `binarytree_count_nodes` e `binarytree_destroy`)
        - si osservino i test in `tree_test.c`: ogni test esegue delle **azioni** su un albero e ne verifica i risultati con dei **controlli** (si veda la sezione [Test](#test)); con `./bst 5` se ne vede la traccia, in cui un albero è scritto come `10(7(3,.),15)` (radice `10`, con figli `7`, che ha a sua volta il figlio sinistro `3`, e `15`)
    - **Implementare in `binary-tree.c`**:
        - `binarytree_visit_postorder`: visita in post-ordine (sottoalbero sinistro, sottoalbero destro, poi il nodo)
        - `binarytree_height`: l'altezza, cioè il numero di archi del cammino più lungo dalla radice a una foglia; per convenzione, l'albero vuoto ha altezza -1 (quindi un albero con un solo nodo ha altezza 0)
        - `binarytree_count_leaves`: il numero di foglie
2. [Tempo stimato: 30'] **Alberi binari di ricerca** (modulo `bst`)
    - si studino `bst.h` e `bst.c`: un BST usa la stessa struttura dati degli alberi binari (e quindi le stesse funzioni, ad es. le visite); ricerca, minimo, inserimento (come foglia, con i valori uguali a sinistra) e cancellazione (con il successore) sono quelli delle slide. NB: `bst_insert` e `bst_delete` restituiscono la radice, che può cambiare: va sempre riassegnata (`tree = bst_insert(tree, 42);`), e il compilatore avvisa se il risultato viene ignorato
    - **Implementare in `bst.c`**:
        - `bst_search_max`: il nodo con il valore massimo (`NULL` se l'albero è vuoto)
        - `bst_init`: crea un BST inserendo, nell'ordine, i valori dell'array dato
    - **Domande**: che forma ha il BST creato da `bst_init` con valori in ordine crescente (si veda il test `test_insert_sorted`)? Quanto costano allora ricerca e inserimento? In che ordine bisogna inserire i valori 1, 2, ..., 7 per avere un BST di altezza minima?
3. [EXTRA - Tempo stimato: 20'] **Bilanciamento in altezza**: implementare `binarytree_is_height_balanced`, che dica se per ogni nodo le altezze dei due sottoalberi differiscono al più di 1. Basta controllare la radice? Quanto costa una soluzione che calcola con `binarytree_height` le altezze dei sottoalberi di ogni nodo? Si può fare con una sola visita, in tempo Θ(n)?
4. [EXTRA - Tempo stimato: 20'] **Tree sort**: implementare `bst_tree_sort`, che ordini un array inserendone i valori in un BST e poi riscrivendoli nell'array con una visita simmetrica. NB: `binarytree_visit` passa a `f` solo il valore del nodo, quindi `f` non saprebbe dove scriverlo (se non con variabili globali): conviene una funzione ricorsiva ausiliaria. Qual è il costo nel caso medio e in quello pessimo?
5. [EXTRA] **Nuovi test**: in `tree_test.c`, si scriva il test `test_delete_many` (sostituendo `TEST_TODO(...)`), prendendo spunto dagli altri test: si inseriscano in un BST molti valori, in ordine sparso, e li si cancellino uno alla volta, in un altro ordine, verificando dopo ogni cancellazione la proprietà BST (`CHECK_BST(tree)`), il numero di nodi e che il valore cancellato non ci sia più.


## Sorgenti e compilazione

| File | Contenuto |
|---|---|
| `binary-tree.h`, `binary-tree.c` | modulo `binary-tree`: alberi binari (creazione, distruzione, visite, altezza, conteggi, stampa) |
| `bst.h`, `bst.c` | modulo `bst`: alberi binari di ricerca, sulla stessa struttura dati (ricerca, inserimento, cancellazione, ...) |
| `test_harness.h`, `test_harness.c` | modulo `test_harness`: un semplice *harness* di test (esecuzione dei test, controlli, report), indipendente dagli alberi |
| `tree_test.h`, `tree_test.c` | modulo `tree_test`: i test dei moduli `binary-tree` e `bst` |
| `main.c` | programma principale: esegue i test |

**Compilazione** ed esecuzione:

```sh
gcc -Wall -o bst *.c
./bst         # su Windows: .\bst.exe
```

o, con la compilazione separata: `gcc -Wall -c *.c` e poi `gcc -o bst *.o`.

### Test

Ogni test è una funzione `test_*` di `tree_test.c`, elencata nell'array `BINARYTREE_TESTS` o `BST_TESTS`: esegue delle **azioni** su un albero e ne verifica i risultati con dei **controlli**, ad es.:

```c
tree = set_tree(tree, node(10, node(7, leaf(3), NULL), leaf(15)));   // azione: tree diventa l'albero 10(7(3,.),15)
tree = delete_value(tree, 7);                                         // azione: bst_delete(tree, 7), nella traccia
CHECK_TREE(tree, node(10, leaf(3), leaf(15)));                        // controllo: forma e valori dell'albero
CHECK_INT(binarytree_count_nodes(tree), 3);                           // controllo: valore effettivo e atteso
```

- I controlli generici (`CHECK(condizione)`, `CHECK_INT(valore, atteso)`) sono in `test_harness.h`; quelli sugli alberi (ad es. `CHECK_TREE`, `CHECK_VISIT`, `CHECK_BST`) sono descritti all'inizio di `tree_test.c`.
- Un controllo fallito viene segnalato, con valore effettivo (`actual`) e atteso (`expected`), e il test prosegue (a differenza di `assert`). Un test passa se esegue almeno un controllo e nessuno fallisce; il programma termina con codice di uscita `0` solo se passano tutti i test. Se un test va in crash (ad es. *segmentation fault*), il report dice quale (`[CRASH] ...`).
- La **verbosità** del report si sceglie con `./bst N`, dove `N` è la somma dei flag da attivare: `1` anche i test superati, `2` anche i controlli superati, `4` la traccia dei test (azioni eseguite e alberi risultanti); ad es. `./bst 5` mostra tutti i test con la loro traccia, `./bst help` riassume le opzioni.

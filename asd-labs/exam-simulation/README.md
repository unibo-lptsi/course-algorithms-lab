# Lab `exam-simulation`: simulazione d'esame

**Razionale/obiettivi:** riprendere gli esercizi della **simulazione d'esame** del 14 dicembre 2026, che ha la stessa struttura della prova scritta/pratica del modulo *Algoritmi e strutture dati*:

- 1 domanda **vero/falso** e 1 domanda **a risposta aperta** sui contenuti del corso (esercizi 1 e 2)
- 2 **esercizi di programmazione**: l'implementazione di un algoritmo, in C o in Python (esercizio 3), e di funzioni su una struttura dati, in C (esercizio 4)

Si consiglia di svolgere gli esercizi 1-4 **nelle condizioni dell'esame**: senza Internet, senza Copilot o altri assistenti, scrivendo le risposte alle domande per intero, e di confrontarsi con le soluzioni solo alla fine.

Negli esercizi di programmazione, come all'esame:

- ogni esercizio è un **unico sorgente**, che contiene il testo (nel commento iniziale), le funzioni da implementare (con il commento `TODO`) e alcuni test (nel `main` in C, con `unittest` in Python)
- la soluzione va scritta **solo** tra i commenti `// STUDENT-SOLUTION-START` e `// STUDENT-SOLUTION-END` (in Python `# STUDENT-SOLUTION-START` e `# STUDENT-SOLUTION-END`), comprese le eventuali funzioni ausiliarie: il codice scritto al di fuori non viene considerato nella valutazione
- il sorgente viene compilato ed eseguito: si verifichi che compili senza errori (e senza warning) con `gcc -Wall` e che il programma termini
- i test forniti non coprono necessariamente tutti i casi previsti dal testo: superarli non basta a garantire che la soluzione sia corretta

Compilazione ed esecuzione:

```sh
gcc -Wall shaker-sort-wscans.c && ./a.out          # su Windows: .\a.exe
gcc -Wall bst-range-dist-complete.c && ./a.out
python3 shaker_sort_wscans.py
```

## Esercizi

1. [Tempo stimato: 10'] **Vero/falso**: si dica se ciascuna delle seguenti affermazioni è vera o falsa, motivando brevemente la risposta.
    - **a.** Una matrice di adiacenza è una efficace rappresentazione per grafi sparsi.
    - **b.** Una hashtable a indirizzamento aperto usa liste di collisione per gestire chiavi con stesso hashcode.
    - **c.** La funzione n log(n) cresce più velocemente di n^2.
    - **d.** La Random Access Machine (RAM) è un modello di calcolo tipico nell'analisi della complessità degli algoritmi.
    - **e.** Nel caso peggiore, l'algoritmo selection sort effettua meno scritture rispetto all'insertion sort.
    - **f.** Si definisce algoritmo di ordinamento stabile uno che lavora per confronti.
    - **g.** L'algoritmo ricorsivo di fibonacci ha una complessità Omega-grande(n).
    - **h.** Il merge sort ha una complessità spaziale maggiore rispetto al bubble sort.
2. [Tempo stimato: 15'] **Domanda aperta**: *descrivere le diverse tipologie di ricorsione, fornendo per ciascuna un esempio.*
3. [Tempo stimato: 40'] **Shaker sort**, a scelta in C (`shaker-sort-wscans.c`) o in Python (`shaker_sort_wscans.py`): implementare la funzione `shaker_sort`, una variante del bubble sort che alterna scansioni da sinistra a destra e da destra a sinistra, secondo il testo nel commento iniziale del sorgente.
    - NB: le due versioni restituiscono risultati diversi: in C il numero totale di scansioni, in Python una tupla con il numero di scansioni nelle due direzioni
    - **Domande** (a esercizio completato): qual è il costo dello shaker sort nel caso migliore e in quello peggiore? È stabile? Quante passate effettua il bubble sort (con terminazione anticipata) sugli array `[10,4,5,6,0]` e `[5,4,3,2,1]` dei test? Per quali input lo shaker sort conviene rispetto al bubble sort? Cambia anche il numero di scambi?
4. [Tempo stimato: 50'] **Alberi binari di ricerca**, in C (`bst-range-dist-complete.c`): implementare le funzioni `bst_range`, `bst_distance` e `bst_check_complete`, secondo il testo nel commento del sorgente.
    - **Domande** (a esercizio completato): qual è il costo di ciascuna funzione, in funzione del numero `n` di nodi e dell'altezza `h` dell'albero? Quali funzioni sfruttano la proprietà dei BST, e quali funzionerebbero anche su un albero binario qualsiasi?
5. [EXTRA - Tempo stimato: 20'] **Nuovi test** per l'esercizio 4: i test forniti non coprono alcuni casi previsti dal testo. Nel `main` di `bst-range-dist-complete.c` (al posto del commento `TODO`), si aggiungano dei test, con le funzioni `test_bst_fun` e `test_bst_fun_node`, per:
    - l'albero vuoto e un albero con un solo nodo
    - in `bst_distance`: la radice, il nodo `NULL`, e un nodo che non appartiene all'albero ma ha lo stesso valore di uno dei suoi nodi (lo si crei con `bst_node_create`)
    - un albero con valori ripetuti (ad es. inserendo `5, 5, 5`)

    La propria soluzione supera i nuovi test? Quali errori di implementazione permettono di scoprire?
6. [EXTRA - Tempo stimato: 20'] **Completezza in tempo lineare**: quanto costa una soluzione di `bst_check_complete` che, per ogni nodo, calcola con `bst_height` le altezze dei due sottoalberi? Implementare `int bst_check_complete_linear(TBTree tree)`, con lo stesso risultato di `bst_check_complete` ma in tempo Θ(n), con una sola visita dell'albero, e la si verifichi con i test dell'esercizio 4 (e 5). Suggerimento: una funzione ricorsiva ausiliaria può restituire l'altezza dell'albero se è completo, e un valore speciale altrimenti. In alternativa: quanti nodi ha un albero completo di altezza `h`?


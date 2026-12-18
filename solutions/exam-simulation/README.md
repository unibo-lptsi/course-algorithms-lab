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

## Soluzioni

### Esercizio 1: vero/falso

- **a.** FALSO: la matrice di adiacenza occupa sempre spazio Θ(|V|^2), indipendentemente dal numero di archi; se il grafo è sparso (ovvero il numero di archi è molto più piccolo rispetto al massimo numero di archi possibile) la matrice avrà poche celle diverse da zero, quindi gran parte dello spazio è sprecato (e anche elencare i vicini di un nodo costa Θ(|V|)). Per grafi sparsi è preferibile la rappresentazione con liste di adiacenza (spazio Θ(|V|+|E|))
- **b.** FALSO: l'implementazione di hashtable che usa liste di collisione è denominata "a indirizzamento chiuso" (o *chained*); le hashtable a indirizzamento aperto memorizzano tutti gli elementi direttamente nell'array sottostante e gestiscono le collisioni andando a occupare altre celle libere secondo una sequenza di ispezione (es. le posizioni successive, nella scansione lineare)
- **c.** FALSO: log(n) ha un tasso di crescita inferiore rispetto a n (possiamo scomporre le due funzioni come n·log(n) e n·n)
- **d.** VERO: la RAM è un modello di calcolo dove si assume costo costante per operazioni semplici (quali assegnamenti di variabile, operazioni logico-aritmetiche, confronti, e chiamata/ritorno da funzione, escluso il costo di esecuzione del corpo della funzione chiamata) e per l'accesso a una qualsiasi cella di memoria (da cui il nome "random access")
- **e.** VERO: il selection sort effettua al più n-1 scambi, quindi O(n) scritture, mentre l'insertion sort nel caso peggiore (input ordinato al contrario) ne richiede Θ(n^2), e così anche nel caso medio (per via del fatto che nell'inserimento in ordine può essere necessario traslare in avanti gli elementi più grandi per liberare la posizione all'elemento da inserire). Nota: nel caso migliore (input già ordinato) invece l'insertion sort non effettua spostamenti
- **f.** FALSO: la proprietà di stabilità riguarda il mantenimento dell'ordine relativo fra elementi uguali
- **g.** VERO: la versione ricorsiva "ingenua" (fib(n-1) + fib(n-2)) ha complessità esponenziale, Θ(φ^n) con φ ≈ 1.618 (sezione aurea); in particolare è Omega-grande(2^(n/2)), dato che T(n) ≥ 2T(n-2). Omega-grande(n) è quindi un limite inferiore corretto, anche se molto lasco
- **h.** VERO: il merge sort richiede Θ(n) spazio aggiuntivo per l'array ausiliario usato nella fusione (più O(log n) per lo stack delle chiamate ricorsive), mentre il bubble sort ordina in place con O(1) spazio aggiuntivo

### Esercizio 2: domanda aperta

Una possibile risposta (a titolo esemplificativo):

> Prima di tutto, possiamo distinguere se la ricorsione avviene chiamando direttamente la funzione stessa (ricorsione diretta) o passando da un'ulteriore funzione che poi va a chiudere il ciclo (ricorsione indiretta).
> La ricorsione diretta può essere ulteriormente classificata in base a quante chiamate ricorsive vengono effettuate (durante l'esecuzione): ricorsione lineare (se si ha una sola chiamata ricorsiva--esempio: fattoriale) e ricorsione multipla (più di una chiamata ricorsiva--esempio: fibonacci).
> Un caso particolare di ricorsione lineare è la ricorsione in coda (tail), in cui la chiamata ricorsiva è l'ultima operazione eseguita e il suo risultato viene restituito senza ulteriori elaborazioni (esempio: ricerca binaria ricorsiva, o fattoriale con accumulatore); essa consente la cosiddetta tail-call optimization.
> Casi particolari di ricorsione multipla sono la ricorsione binaria (due chiamate--esempi: fibonacci, merge-sort) e la ricorsione annidata (dove ulteriori chiamate ricorsive servono per popolare argomenti di una chiamata ricorsiva--esempio: ackermann).
> Un tipo particolare di ricorsione indiretta è la ricorsione mutua, dove due funzioni si richiamano reciprocamente (esempio: pari-dispari).

Per ripassare: gli esempi in `recursion-types.py` del lab `recursion` (fattoriale, anche con accumulatore, fibonacci, pari/dispari).

### Esercizio 3: shaker sort

- `shaker_sort` tiene traccia degli estremi `left` e `right` della parte di array ancora da ordinare: una scansione da sinistra a destra porta il massimo di tale parte in posizione `right` (che è quindi la sua posizione finale: `right` diminuisce), una da destra a sinistra porta il minimo in posizione `left` (`left` aumenta). L'algoritmo termina alla prima scansione senza scambi, che va anch'essa contata. La versione Python è identica, ma conta separatamente le scansioni nelle due direzioni
- attenzione agli indici nelle scansioni da destra a sinistra: confrontando `a[i-1]` e `a[i]`, `i` deve fermarsi a `left + 1` (altrimenti, con `left = 0`, si accede ad `a[-1]`: fuori dall'array in C, l'ultimo elemento in Python)
- Domande:
    - caso migliore (array già ordinato): una sola scansione, senza scambi, quindi Θ(n); caso peggiore (ad es. array ordinato al contrario): circa n scansioni, con n(n-1)/2 confronti e scambi in tutto, quindi Θ(n^2)
    - è stabile: scambia solo elementi adiacenti, e solo se strettamente in ordine inverso (`>`), quindi due elementi uguali non vengono mai scambiati
    - il bubble sort effettua 5 passate su entrambi gli array: su `[10,4,5,6,0]`, ad ogni passata lo `0` si sposta di una sola posizione verso sinistra (4 passate con scambi, più l'ultima senza), mentre lo shaker sort lo porta in prima posizione con una sola scansione da destra a sinistra (3 scansioni in tutto); su `[5,4,3,2,1]` anche lo shaker sort ne effettua 5
    - lo shaker sort conviene quindi quando ci sono elementi piccoli verso la fine dell'array, che il bubble sort sposta di una sola posizione per passata; il caso peggiore resta Θ(n^2)
    - il numero di scambi non cambia: è lo stesso del bubble sort (e dell'insertion sort), pari al numero di inversioni dell'array, perché ogni scambio di elementi adiacenti in ordine inverso elimina esattamente un'inversione; cambia il numero di scansioni, e quindi di confronti

### Esercizio 4: alberi binari di ricerca

- `bst_range`: la differenza tra il massimo e il minimo, cioè tra il nodo più a destra e quello più a sinistra (0 per l'albero vuoto). `bst_search_max`, simmetrica alla `bst_search_min` fornita, non è tra le funzioni fornite: va definita, come funzione ausiliaria, nella parte `STUDENT-SOLUTION`. Costo: O(h)
- `bst_distance`: segue, come una ricerca, il cammino dalla radice verso il valore di `node`, scendendo a sinistra per i valori minori o uguali (come `bst_insert`), e aggiunge 1 alla distanza a ogni livello risalendo; -1 se si arriva a un albero vuoto. Il nodo va riconosciuto confrontando i **puntatori** (`tree == node`), non i valori: con valori ripetuti più nodi hanno lo stesso valore, e un nodo che non appartiene all'albero potrebbe avere lo stesso valore di uno dei suoi nodi. Costo: O(h) (una soluzione che cerca il nodo in entrambi i sottoalberi, senza sfruttare la proprietà dei BST, è corretta ma costa O(n))
- `bst_check_complete`: un albero binario è completo se e solo se, per ogni nodo, i due sottoalberi hanno la stessa altezza (per induzione: un albero non vuoto è completo se e solo se i suoi due sottoalberi sono completi e hanno la stessa altezza). Non basta controllare la radice (si veda il test su `full_tree2`: i sottoalberi della radice hanno la stessa altezza, ma l'albero non è completo), né che ogni nodo interno abbia due figli (test su `full_tree`). Costo: O(n·h), perché per ogni nodo calcola le altezze dei sottoalberi; su un albero completo, T(n) = 2T(n/2) + Θ(n) = Θ(n log n)
- Domande: `bst_range` e `bst_distance` sfruttano la proprietà dei BST (per trovare minimo e massimo, e per scegliere in quale sottoalbero cercare il nodo); `bst_check_complete` no, e funziona su qualsiasi albero binario

### Esercizi 5 e 6 (EXTRA)

- Esercizio 5: nel `main`, i test sull'albero vuoto (range 0; completo, per convenzione, come un albero di altezza -1 con 2^0 - 1 = 0 nodi), su un albero con un solo nodo (range 0; completo) e, per `bst_distance`, sulla radice (0), sul nodo `NULL` (-1) e su un nodo creato con `bst_node_create(15)`, che non appartiene all'albero pur avendo lo stesso valore di uno dei suoi nodi (-1); infine, sull'albero ottenuto inserendo `5, 5, 5` (degenere: ogni nodo è figlio sinistro del precedente), la distanza dell'ultimo nodo inserito (2) e la completezza (no). I test con lo stesso valore scoprono le soluzioni che confrontano i valori invece dei puntatori, o che con un valore uguale scendono a destra (o si fermano). NB: `test_bst_fun_node` è stata modificata per stampare anche un nodo `NULL`
- Esercizio 6: `bst_check_complete_linear` usa la funzione ausiliaria `complete_height`, che con una visita in post-ordine restituisce l'altezza dell'albero se è completo, e -2 altrimenti (fermandosi appena un sottoalbero non è completo): Θ(n) nel caso peggiore. In alternativa, un albero di altezza h è completo se e solo se ha esattamente 2^(h+1) - 1 nodi: basta confrontare il numero di nodi con l'altezza, anche questo in tempo Θ(n) (con due visite)

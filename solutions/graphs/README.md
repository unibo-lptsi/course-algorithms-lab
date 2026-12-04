# Lab `graphs`: grafi e algoritmi su grafi

Si consideri il file [`graphs.py`](graphs.py). Viene dato un grafo, creato mediante la libreria **NetworkX**: è il grafo pesato degli esempi sui cammini di costo minimo nelle slide.

1. Si studi il sorgente fornito: si osservi come viene creato il grafo, e come è strutturata la funzione che si occupa di plottarlo.
    * Si faccia riferimento alla [documentazione di NetworkX](https://networkx.org/documentation/stable/reference/index.html)
2. Si implementino le funzioni seguenti:
    1. `bfv` (visita in ampiezza): chiama `onDiscovery` su ogni nodo scoperto e `onVisit` su ogni nodo visitato; se `onDiscovery` restituisce un valore vero, la visita si interrompe e restituisce quel nodo (ricerca); l'inizializzazione delle annotazioni (`initialize_visit`) è fornita
    2. `dfv_rec` (visita in profondità, ricorsiva): chiama `onDiscovery` su ogni nodo scoperto e `onFinish` su ogni nodo completato, e si interrompe come `bfv`; la funzione `dfv`, fornita, inizializza i nodi (con `initialize_visit`) e chiama `dfv_rec`
    3. `dijkstra` (annotazione grafo per cammini di costo minimo da un nodo sorgente); l'inizializzazione (`initialize_single_source`) è fornita
    4. `shortest_path` (produzione del cammino di costo minimo da un grafo annotato con Dijkstra)
3. Si verifichi la correttezza di quanto implementato eseguendo lo script di test `test_graphs_algorithms.py`
    * Ogni test indica l'esercizio che verifica (ad es. `test_bfv` e `test_bfs` verificano l'esercizio 1)
    * Si osservi l'implementazione del test con la libreria `unittest`

## Soluzioni

- `graphs.py`: 
    - `bfv` e `dfv_rec` ricevono due funzioni callback, come nelle slide: per la scoperta e la visita (`onDiscovery`/`onVisit`) e per la scoperta e il completamento (`onDiscovery`/`onFinish`), rispettivamente; se `onDiscovery` restituisce un valore vero, il nodo viene restituito (in `dfv_rec` risale le chiamate ricorsive, che si interrompono); lo stato di ogni nodo (non visto, scoperto, visitato o completato) è tracciato nell'attributo `L_STATUS`
    - `bfv` usa una `deque` con `popleft` per rimuovere l'elemento in testa alla coda e `append` per aggiungere in fondo alla coda
    - `dfv_rec` calcola la profondità del nodo nell'albero della visita a partire dal padre (0 per la radice): per D vale 3, mentre la distanza di D da A (calcolata da `bfv`) è 2
    - `dijkstra` tiene la lista dei nodi ancora da visitare, in ordine di inserimento, ed estrae il minimo mediante `min` (usando come `key` una lambda che estrae il valore di distanza corrente); a parità di distanza `min` restituisce il primo nodo, quindi i pareggi (come tra C ed E) si risolvono come nelle slide; è la ricerca lineare delle slide, con costo complessivo $O(V^2)$
    - `shortest_path` parte da `dest` seguendo l'attributo `L_PARENT` fino a che non raggiunge `src` (e restituisce una lista vuota se `dest` non è raggiungibile)

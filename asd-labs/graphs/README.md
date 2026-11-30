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


# Corso *Algoritmi e Strutture Dati*: Laboratorio

Ogni laboratorio è contenuto in **`asd-labs/<NOME-LAB>/`**: il file `README.md` della cartella contiene il testo
degli esercizi, e i percorsi relativi vanno intesi a partire da quella cartella.
Le soluzioni vengono pubblicate, dopo lo svolgimento del laboratorio, in **`solutions/<NOME-LAB>/`**.

Per aggiornare la propria copia locale: `git pull` (si consiglia di lavorare su copie dei file, o su un proprio
branch, per evitare conflitti con gli aggiornamenti).

## Calendario

<!-- asd-labs:begin -->
| Data | Lab | Testo e sorgenti | Soluzioni |
|---|---|---|---|
| 2026-10-05 | `testing`: testing di algoritmi | [`asd-labs/testing/`](asd-labs/testing/) | [`solutions/testing/`](solutions/testing/) |
| 2026-10-12 | `recursion`: ricorsione | [`asd-labs/recursion/`](asd-labs/recursion/) | [`solutions/recursion/`](solutions/recursion/) |
| 2026-10-19 | `time`: misura dei tempi d'esecuzione di funzioni | [`asd-labs/time/`](asd-labs/time/) | [`solutions/time/`](solutions/time/) |
| 2026-10-26 | `plotting`: grafici di funzioni e di tempi d'esecuzione | [`asd-labs/plotting/`](asd-labs/plotting/) | [`solutions/plotting/`](solutions/plotting/) |
| 2026-11-02 | `search`: algoritmi di ricerca | [`asd-labs/search/`](asd-labs/search/) | [`solutions/search/`](solutions/search/) |
| 2026-11-09 | `sorting`: algoritmi di ordinamento | [`asd-labs/sorting/`](asd-labs/sorting/) | [`solutions/sorting/`](solutions/sorting/) |
| 2026-11-16 | `dynamic-arrays`: array dinamici | [`asd-labs/dynamic-arrays/`](asd-labs/dynamic-arrays/) | [`solutions/dynamic-arrays/`](solutions/dynamic-arrays/) |
| 2026-11-23 | `hashtables`: tabelle hash | [`asd-labs/hashtables/`](asd-labs/hashtables/) | [`solutions/hashtables/`](solutions/hashtables/) |
| 2026-11-30 | `graphs`: grafi e algoritmi su grafi | [`asd-labs/graphs/`](asd-labs/graphs/) | [`solutions/graphs/`](solutions/graphs/) |
| 2026-12-14 | `exam-simulation`: simulazione d'esame | [`asd-labs/exam-simulation/`](asd-labs/exam-simulation/) | [`solutions/exam-simulation/`](solutions/exam-simulation/) |
<!-- asd-labs:end -->

## Preliminari: ambiente di sviluppo

- Si raccomanda l'uso di **Visual Studio (VS) Code**
- In VS Code:
    - si usi `File -> Open folder` per selezionare la cartella di lavoro
    - si apre un terminale via `Terminal -> New terminal`
    - si usino i comandi `python` o `gcc` per eseguire/compilare i sorgenti
- Si può lavorare con i notebook Jupyter all'interno di VS Code
    - estensione VSCode `Jupyter` ed ambienti `conda` configurati con pacchetto `jupyter`
- In generale, si può utilizzare l'IDE che si preferisce
    - si tenga però presente che l'ambiente standardizzato nei laboratori usa VS Code
    - e che in sede di esame, Internet è bloccato (i.e., niente Colab)

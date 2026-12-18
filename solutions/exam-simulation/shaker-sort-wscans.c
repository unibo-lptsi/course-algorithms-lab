#include <stdio.h>
#include <stdlib.h> // e.g. for qsort()
#include <string.h> // e.g. for memcmp()
#include <stdbool.h>
#include <assert.h>

/*
Implementare la funzione shaker_sort() sotto riportata: è una variante del bubble sort che, invece di scorrere
sempre dall'inizio alla fine, alterna uno scorrimento dall'inizio alla fine e uno dalla fine all'inizio.
In altre parole, le scansioni si alternano nelle due direzioni (da sinistra a destra e da destra a sinistra).
OUTPUT ATTESO: la funzione, oltre a ordinare l'array in place, deve restituire il numero di scansioni effettuate.
Ogni scorrimento in una singola direzione conta come una scansione. L'algoritmo termina non appena una scansione
non effettua alcuno scambio: anche quest'ultima scansione va conteggiata (si vedano gli esempi commentati nel main).

NOTE GENERALI:

*) ATTENZIONE: la propria soluzione va inserita nella porzione del sorgente inclusa tra i commenti single-line
`// STUDENT-SOLUTION-START` e  `// STUDENT-SOLUTION-END`.
Codice scritto al di fuori di tali commenti non sarà considerato durante la valutazione.

*) E' possibile definire più funzioni ausiliarie qualora lo si ritenga opportuno. 
Ma lo si faccia all'interno dei commenti, come indicato nel punto precedente.

*) ATTENZIONE: la soluzione potrebbe essere confrontata con quella dei colleghi mediante strumenti automatici al fine
di rilevare potenziali copiature. Il controllo è resistente a rename di variabili, spezzamento di espressioni etc.
Qualora vengano riscontrate similarità importanti, è possibile che la prova possa venire annullata, e che ulteriori
modalità di verifica di competenze (ad es., prove orali) siano attuate.
*/

void swap(int* a, int from, int to);
void print_array(int *a, int size);

// STUDENT-SOLUTION-START
int shaker_sort(int* array, int length) {
    int left = 0, right = length - 1; // la parte ancora da ordinare e' array[left..right]
    int scans = 0;
    bool swapped = true;
    while (swapped) {
        swapped = false;
        if (scans % 2 == 0) { // scansione da sinistra a destra: porta il massimo di array[left..right] in posizione right
            for (int i = left; i < right; i++) {
                if (array[i] > array[i+1]) {
                    swap(array, i, i+1);
                    swapped = true;
                }
            }
            right--;
        } else { // scansione da destra a sinistra: porta il minimo di array[left..right] in posizione left
            for (int i = right; i > left; i--) {
                if (array[i-1] > array[i]) {
                    swap(array, i-1, i);
                    swapped = true;
                }
            }
            left++;
        }
        scans++; // si conta anche l'ultima scansione, quella senza scambi
    }
    return scans;
}
// STUDENT-SOLUTION-END

typedef struct SSortingAlgorithm {
    int (*algo)(int*, int);
    char name[20];
} SortingAlgorithm;

// Comparison function for qsort()
int comp (const void * a, const void * b) {
    return *((int*)a) > *((int*)b) ? 1 : (*((int*)a) < *((int*)b) ? -1 : 0);
}

void print_array(int *a, int size) {
    printf("[");
    for(int i=0; i<size; i++) {
        printf("%d;", a[i]);
    }
    printf("]");
}

int test_sorting_algorithm(int* input, int size, SortingAlgorithm* algo, char* msg) {
    // Prepare the expected result array
    int *expected = (int*) malloc(sizeof(int) * size);
    int *result = (int*) malloc(sizeof(int) * size);
    // Copy the input into the result and expected (to prepare for in-place sorting)
    for(int i = 0; i < size; i++) {
        result[i] = input[i];
        expected[i] = input[i];
    }
    // Sort result array (initially unsorted, in general)
    algo->algo(result, size);
    // Use a library sorting algorithm to build the expected result
    qsort(expected, size, sizeof(int), comp);
    // Assert
    printf("%s: ", msg);
    int outcome = memcmp(result, expected, size * sizeof(int)) == 0;
    if(outcome) {
        printf("OK.\n");
    } else {
        printf("FAILED.");
        printf("\n\tActual: ");
        print_array(result, size);
        printf("\n\tExpected: ");
        print_array(expected, size);
        puts("");
    }
    free(expected);
    free(result);
    return outcome;
}

int n_tests = 0;
int n_success = 0;

int test_sorting_algorithms(int* input, int size, SortingAlgorithm* sorting_algorithms, int n_algorithms, char* msg) {
    int ok = 1;
    printf("### %s\n", msg);
    for(int i = 0; i < n_algorithms; i++) {
        char new_msg[100];
        snprintf(new_msg, sizeof(new_msg), "%s (%s)", msg, sorting_algorithms[i].name);
        ok &= test_sorting_algorithm(input, size, &sorting_algorithms[i], new_msg);
        n_tests++;
        n_success += ok;
    }
    puts("\n---\n");
    return ok;
}

void swap(int* a, int from, int to) {
    int temp = a[from];
    a[from] = a[to];
    a[to] = temp;
}


int main() {
    SortingAlgorithm sorting_algorithms[] = { 
        { shaker_sort, "shaker sort" }
    };
    int nsorting_algorithms = sizeof(sorting_algorithms) / sizeof(sorting_algorithms[0]);

    int a0[1] = { 0 }; // array fittizio: viene passata dimensione 0

    test_sorting_algorithms(a0, 0, sorting_algorithms, nsorting_algorithms, "sort on empty array");

    int a1[] = { 3, 2, 1 };
    test_sorting_algorithms(a1, 3, sorting_algorithms, nsorting_algorithms, "sort on [3,2,1]");

    int a2[] = { 1, 2, 3, 4, 5, 6 };
    test_sorting_algorithms(a2, 6, sorting_algorithms, nsorting_algorithms, "sort on [1,2,3,4,5,6]");

    int a3[] = { 1, 4, 4, 2, 5, 0 };
    test_sorting_algorithms(a3, 6, sorting_algorithms, nsorting_algorithms, "sort on [1,4,4,2,5,0]");

    // test number of scans for shaker sort only
    int a4[] = { 5, 4, 3, 2, 1 };
    int scans = shaker_sort(a4, 5);
    printf("### Number of scans for [5,4,3,2,1]: %d\n", scans);
    // scan 1: 5,4,3,2,1 -> 4,3,2,1,5 swap
    // scan 2: 4,3,2,1,5 -> 1,4,3,2,5 swap
    // scan 3: 1,4,3,2,5 -> 1,3,2,4,5 swap
    // scan 4: 1,3,2,4,5 -> 1,2,3,4,5 swap
    // scan 5: 1,2,3,4,5 -> 1,2,3,4,5 END
    printf("Actual: %d  Expected: 5. Test result: %s\n", scans, (scans == 5) ? "OK" : "FAILED");
    n_tests++;
    n_success += (scans == 5);

    // test num of scans where shaker sort fits best
    int a5[] = { 10, 4, 5, 6, 0 };
    scans = shaker_sort(a5, 5);
    printf("\n###Number of scans for [10,4,5,6,0]: %d\n", scans);
    // scan 1: 10,4,5,6,0 -> 4,5,6,0,10 swap
    // scan 2: 4,5,6,0,10 -> 0,4,5,6,10 swap
    // scan 3: 0,4,5,6,10 -> 0,4,5,6,10 END
    printf("Actual: %d  Expected: 3. Test result: %s\n", scans, (scans == 3) ? "OK" : "FAILED");
    n_tests++;
    n_success += (scans == 3);

    printf("\n=== SUCCESS %d OUT OF %d TESTS ===\n", n_success, n_tests);

    return 0;
}
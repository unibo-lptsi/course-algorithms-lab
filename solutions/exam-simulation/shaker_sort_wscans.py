import unittest 
import time
import sys

sizes = [10,100,1000,2000,5000]
sys.setrecursionlimit(2 * max(sizes))

# Implementare la funzione shaker_sort() sotto riportata: è una variante del bubble sort che, invece di scorrere
# sempre dall'inizio alla fine, alterna uno scorrimento dall'inizio alla fine e uno dalla fine all'inizio.
# In altre parole, le scansioni si alternano nelle due direzioni (da sinistra a destra e da destra a sinistra).
# OUTPUT ATTESO: la funzione, oltre a ordinare l'input in-place, deve restituire una tupla di due elementi 
# con il numero di scansioni verso destra (da sinistra a destra) e verso sinistra (da destra a sinistra), rispettivamente.
# Ogni scorrimento in una singola direzione conta come una scansione. L'algoritmo termina non appena una scansione
# non effettua alcuno scambio: anche quest'ultima scansione va conteggiata.
#  
# NOTE GENERALI:
# *) ATTENZIONE: la propria soluzione va inserita nella porzione del sorgente inclusa tra i commenti single-line
# `# STUDENT-SOLUTION-START` e  `# STUDENT-SOLUTION-END`.

# STUDENT-SOLUTION-START
def shaker_sort(a):
    left, right = 0, len(a) - 1  # la parte ancora da ordinare e' a[left..right]
    ltr_scans, rtl_scans = 0, 0
    ltr = True  # direzione della prossima scansione: da sinistra a destra (True) o da destra a sinistra (False)
    swapped = True
    while swapped:  # ogni iterazione e' una scansione: si conta anche l'ultima, quella senza scambi
        swapped = False
        if ltr:  # porta il massimo di a[left..right] in posizione right
            for i in range(left, right):
                if a[i] > a[i + 1]:
                    a[i], a[i + 1] = a[i + 1], a[i]
                    swapped = True
            right -= 1
            ltr_scans += 1
        else:  # porta il minimo di a[left..right] in posizione left
            for i in range(right, left, -1):
                if a[i - 1] > a[i]:
                    a[i - 1], a[i] = a[i], a[i - 1]
                    swapped = True
            left += 1
            rtl_scans += 1
        ltr = not ltr
    return ltr_scans, rtl_scans
# STUDENT-SOLUTION-END

sorting_algorithms = [shaker_sort]

class TestSortingAlgorithms(unittest.TestCase):

    def test_number_of_scans(self):
        """
        Test that the number of scans returned by shaker_sort is correct.
        """
        for f in sorting_algorithms:
            with self.subTest(algo=f.__name__):
                a = [5, 4, 3, 2, 1]
                ltr_scans, rtl_scans = f(a)
                self.assertEqual(ltr_scans, 3)
                self.assertEqual(rtl_scans, 2)

    def test_number_of_scans_great_for_shaker(self):
        """
        Test that the number of scans returned by shaker_sort is correct.
        """
        for f in sorting_algorithms:
            with self.subTest(algo=f.__name__):
                a = [10, 4, 5, 6, 0]
                ltr_scans, rtl_scans = f(a)
                self.assertEqual(ltr_scans, 2)
                self.assertEqual(rtl_scans, 1)

    def test_number_of_scans_on_sorted_list(self):
        """
        Test that the number of scans returned by shaker_sort is correct on a sorted list.
        """
        for f in sorting_algorithms:
            with self.subTest(algo=f.__name__):
                a = [1, 2, 3, 4, 5]
                ltr_scans, rtl_scans = f(a)
                self.assertEqual(ltr_scans, 1)
                self.assertEqual(rtl_scans, 0)

    def test_on_empty_list(self):
        """
        Test sorting on empty list.
        """
        for f in sorting_algorithms:
            with self.subTest(algo=f.__name__):
                a = []
                f(a)
                self.assertEqual([], a)

    def test_on_singleton_list(self):
        """
        Test sorting on singleton list.
        """
        for f in sorting_algorithms:
            with self.subTest(algo=f.__name__):
                a = [7]
                f(a)
                self.assertEqual([7], a)

    def test_on_specific_lists(self):
        """
        Test sorting on specific lists.
        """
        test_cases = [
            ([3, 2, 1], [1, 2, 3]),
            ([1, 2, 3, 4, 5, 6], [1, 2, 3, 4, 5, 6]),
            ([6, 5, 4, 3, 2, 1], [1, 2, 3, 4, 5, 6]),
            ([10, 4, 5, 6, 0], [0, 4, 5, 6, 10]),
        ]
        for arr, expected in test_cases:
            for f in sorting_algorithms:
                with self.subTest(algo=f.__name__):
                    a = arr.copy()
                    start_time = time.perf_counter()
                    f(a)
                    end_time = time.perf_counter()
                    print(f"Algorithm {f.__name__:20} on specific array of {len(arr):20} elements took: {end_time-start_time:20} s")
                    self.assertEqual(expected, a)
            print("---")
            
    def test_on_sorted_lists(self):
        """
        Test sorting on sorted lists of increasing size (best case).
        """
        for n in sizes:
            arr = list(range(0,n))
            expected = arr.copy()
            expected.sort() 
            for f in sorting_algorithms:
                with self.subTest(algo=f.__name__):
                    a = arr.copy()
                    start_time = time.perf_counter()
                    f(a)
                    end_time = time.perf_counter()
                    print(f"Algorithm {f.__name__:20} on *sorted* array of {n:20} elements took: {end_time-start_time:20} s")
                    self.assertEqual(expected, a)
            print("---")

    def test_on_reverse_ordered_lists(self):
        """
        Test sorting on reverse-ordered lists of increasing size (worst case).
        """
        for n in sizes:
            arr = list(range(n,0,-1))
            expected = arr.copy()
            expected.sort()
            for f in sorting_algorithms:
                with self.subTest(algo=f.__name__):
                    a = arr.copy() 
                    start_time = time.perf_counter()
                    f(a)
                    end_time = time.perf_counter()
                    print(f"Algorithm {f.__name__:20} on *reverse-sorted* array of {n:20} elements took: {end_time-start_time:20} s")
                    self.assertEqual(expected, a)
            print("---")

if __name__ == '__main__':
    # show test results in a more readable way
    unittest.main(verbosity=2)
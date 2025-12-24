#include <stdio.h>

int partition(int T[], int deb, int fin) {
    int pivot = T[deb];
    int i = deb - 1;
    int j = fin + 1;
    while (1) {
        do { j--; } while (T[j] > pivot);
        do { i++; } while (T[i] < pivot);
        if (i < j) {
            int temp = T[i];
            T[i] = T[j];
            T[j] = temp;
        } else return j;
    }
}

void triRapideRecursif(int T[], int deb, int fin) {
    if (deb < fin) {
        int p = partition(T, deb, fin);
        triRapideRecursif(T, deb, p);
        triRapideRecursif(T, p+1, fin);
    }
}

// Fonction de test
testTriRapideRecursif() {
    int T[] = {5, 1, 4, 2, 8};
    int n = sizeof(T) / sizeof(T[0]);
    triRapideRecursif(T, 0, n-1);
    for (int i = 0; i < n; i++)
        printf("%d ", T[i]);
    printf("\n");
}


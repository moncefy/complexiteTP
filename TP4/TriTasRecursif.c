#include <stdio.h>

void entasser(int T[], int n, int i) {
    int max = i;
    int l = 2*i + 1;
    int r = 2*i + 2;
    if (l < n && T[l] > T[max])
        max = l;
    if (r < n && T[r] > T[max])
        max = r;
    if (max != i) {
        int temp = T[i];
        T[i] = T[max];
        T[max] = temp;
        entasser(T, n, max);
    }
}

void triTasRecursif(int T[], int n, int i) {
    if (i < 0)
        return;
    entasser(T, n, i);
    triTasRecursif(T, n, i-1);
}

void triHeapSortRecursif(int T[], int n) {
    triTasRecursif(T, n, n/2 - 1);
    for (int i = n - 1; i > 0; i--) {
        int temp = T[0];
        T[0] = T[i];
        T[i] = temp;
        entasser(T, i, 0);
    }
}

// Fonction de test
testTriTasRecursif() {
    int T[] = {5, 1, 4, 2, 8};
    int n = sizeof(T) / sizeof(T[0]);
    triHeapSortRecursif(T, n);
    for (int i = 0; i < n; i++)
        printf("%d ", T[i]);
    printf("\n");
}


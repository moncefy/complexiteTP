#include <stdio.h>

void triGnomeRecursifHelper(int T[], int n, int i) {
    if (i >= n)
        return;
    if (i == 0 || T[i-1] <= T[i])
        triGnomeRecursifHelper(T, n, i+1);
    else {
        int tmp = T[i];
        T[i] = T[i-1];
        T[i-1] = tmp;
        triGnomeRecursifHelper(T, n, i-1);
    }
}

void triGnomeRecursif(int T[], int n) {
    triGnomeRecursifHelper(T, n, 1);
}

// Fonction de test
testTriGnomeRecursif() {
    int T[] = {5, 1, 4, 2, 8};
    int n = sizeof(T) / sizeof(T[0]);
    triGnomeRecursif(T, n);
    for (int i = 0; i < n; i++)
        printf("%d ", T[i]);
    printf("\n");
}


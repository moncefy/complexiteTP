#include <stdio.h>

void triBullesRecursif(int T[], int n) {
    if (n == 1)
        return;
    for (int i = 0; i < n - 1; i++) {
        if (T[i] > T[i + 1]) {
            int tmp = T[i];
            T[i] = T[i + 1];
            T[i + 1] = tmp;
        }
    }
    triBullesRecursif(T, n - 1);
}

// Fonction de test
testTriBullesRecursif() {
    int T[] = {5, 1, 4, 2, 8};
    int n = sizeof(T) / sizeof(T[0]);
    triBullesRecursif(T, n);
    for (int i = 0; i < n; i++)
        printf("%d ", T[i]);
    printf("\n");
}


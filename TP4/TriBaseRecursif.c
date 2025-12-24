#include <stdio.h>

int cle(int x, int i) {
    // Retourne le chiffre à la position i (0 pour unités, 1 pour dizaines...)
    for (int j = 0; j < i; j++)
        x /= 10;
    return x % 10;
}

void triAux(int T[], int n, int i) {
    int B[10][n];
    int counts[10] = {0};
    for (int j = 0; j < n; j++) {
        int c = cle(T[j], i);
        B[c][counts[c]++] = T[j];
    }
    int k = 0;
    for (int c = 0; c < 10; c++) {
        for (int idx = 0; idx < counts[c]; idx++) {
            T[k++] = B[c][idx];
        }
    }
}

void triBaseRecursif(int T[], int n, int k, int i) {
    if (i == k)
        return;
    triAux(T, n, i);
    triBaseRecursif(T, n, k, i+1);
}

// Fonction de test
testTriBaseRecursif() {
    int T[] = {141, 232, 45, 112, 143};
    int n = sizeof(T) / sizeof(T[0]);
    int k = 3; // ex: 3 chiffres max
    triBaseRecursif(T, n, k, 0);
    for (int i = 0; i < n; i++)
        printf("%d ", T[i]);
    printf("\n");
}


#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

/* ================= UTIL ================= */
void permuter(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void remplirValeursRand(int* T, int n) {
    for (int i = 0; i < n; i++)
        T[i] = rand() % 10000;
}

/* ================= TRI BULLE RECURSIF ================= */
void tribulle_rec(int* T, int n) {
    if (n <= 1) return;
    for (int i = 0; i < n - 1; i++)
        if (T[i] > T[i + 1])
            permuter(&T[i], &T[i + 1]);
    tribulle_rec(T, n - 1);
}

/* ================= TRI BULLE OPT RECURSIF ================= */
void tribulleopt_rec(int* T, int m) {
    if (m <= 0) return;
    bool changement = false;
    for (int i = 0; i < m; i++) {
        if (T[i] > T[i + 1]) {
            permuter(&T[i], &T[i + 1]);
            changement = true;
        }
    }
    if (changement)
        tribulleopt_rec(T, m - 1);
}

void tribulleopt_rec_direct(int* T, int n) {
    tribulleopt_rec(T, n - 1);
}

/* ================= TRI PAR TAS RECURSIF ================= */
void entasser_rec(int* T, int n, int i) {
    int max = i;
    int g = 2 * i + 1;
    int d = 2 * i + 2;

    if (g < n && T[g] > T[max]) max = g;
    if (d < n && T[d] > T[max]) max = d;

    if (max != i) {
        permuter(&T[i], &T[max]);
        entasser_rec(T, n, max);
    }
}

void construire_tas_rec(int* T, int n, int i) {
    if (i < 0) return;
    entasser_rec(T, n, i);
    construire_tas_rec(T, n, i - 1);
}

void tritas_rec(int* T, int n) {
    construire_tas_rec(T, n, n / 2 - 1);
    for (int i = n - 1; i > 0; i--) {
        permuter(&T[0], &T[i]);
        entasser_rec(T, i, 0);
    }
}

/* ================= TRI RAPIDE RECURSIF ================= */
int partition_rec(int* T, int d, int f) {
    int pivot = T[d];
    int i = d - 1, j = f + 1;

    while (1) {
        do { j--; } while (T[j] > pivot);
        do { i++; } while (T[i] < pivot);
        if (i < j)
            permuter(&T[i], &T[j]);
        else
            return j;
    }
}

void trirapide_rec(int* T, int d, int f) {
    if (d < f) {
        int q = partition_rec(T, d, f);
        trirapide_rec(T, d, q);
        trirapide_rec(T, q + 1, f);
    }
}

void trirapide_rec_direct(int* T, int n) {
    trirapide_rec(T, 0, n - 1);
}

/* ================= TRI PAR DISTRIBUTION ================= */
int cle(int x, int i) {
    for (int j = 0; j < i; j++) x /= 10;
    return x % 10;
}

void triAux(int* T, int n, int i) {
    int* B = malloc(n * sizeof(int));
    int count[10] = {0};

    for (int j = 0; j < n; j++)
        count[cle(T[j], i)]++;

    for (int j = 1; j < 10; j++)
        count[j] += count[j - 1];

    for (int j = n - 1; j >= 0; j--) {
        int c = cle(T[j], i);
        B[--count[c]] = T[j];
    }

    for (int j = 0; j < n; j++)
        T[j] = B[j];

    free(B);
}

void tribase_rec(int* T, int n, int k, int i) {
    if (i == k) return;
    triAux(T, n, i);
    tribase_rec(T, n, k, i + 1);
}

void tribase_rec_direct(int* T, int n) {
    int max = T[0], tmp, digits = 0;
    for (int i = 1; i < n; i++)
        if (T[i] > max) max = T[i];

    tmp = max;
    while (tmp > 0) {
        digits++;
        tmp /= 10;
    }
    tribase_rec(T, n, digits ? digits : 1, 0);
}

/* ================= TRI GNOME RECURSIF ================= */
void trignome_rec_helper(int* T, int n, int i) {
    if (i >= n) return;
    if (i == 0 || T[i - 1] <= T[i])
        trignome_rec_helper(T, n, i + 1);
    else {
        permuter(&T[i], &T[i - 1]);
        trignome_rec_helper(T, n, i - 1);
    }
}

void trignome_rec(int* T, int n) {
    trignome_rec_helper(T, n, 1);
}

/* ================= MESURE DU TEMPS ================= */
double mesurer_temps(void (*tri)(int*, int), int n) {
    int* T = malloc(n * sizeof(int));
    remplirValeursRand(T, n);

    clock_t debut = clock();
    tri(T, n);
    clock_t fin = clock();

    free(T);
    return (double)(fin - debut) / CLOCKS_PER_SEC;
}

/* ================= MAIN ================= */
int main() {
    srand((unsigned)time(NULL));

    int tailles[] = {50,100,200,500,1000,1500,2000,5000,10000,20000};
    int nb = sizeof(tailles) / sizeof(tailles[0]);

    FILE* f = fopen("resultats_RECU.txt", "w");
    if (!f) return 1;

    for (int i = 0; i < nb; i++) {
        int n = tailles[i];

        fprintf(f, "Tableau de taille %d\n", n);
        fprintf(f, "Tri Bulle: %.6f s\n", mesurer_temps(tribulle_rec, n));
        fprintf(f, "Tri Bulle Opt: %.6f s\n", mesurer_temps(tribulleopt_rec_direct, n));
        fprintf(f, "Tri par Tas: %.6f s\n", mesurer_temps(tritas_rec, n));
        fprintf(f, "Tri rapide: %.6f s\n", mesurer_temps(trirapide_rec_direct, n));
        fprintf(f, "Tri par Distribution: %.6f s\n", mesurer_temps(tribase_rec_direct, n));
        fprintf(f, "Tri Gnome: %.6f s\n\n", mesurer_temps(trignome_rec, n));
        fflush(f);
    }

    fclose(f);
    printf("FINI. resultats_RECU.txt genere.\n");
    return 0;
}

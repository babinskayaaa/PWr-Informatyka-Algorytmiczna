#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
bool czy_bezpieczne(int perm[], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (abs(i - j) == abs(perm[i] - perm[j])) {
                return false; // na przekątnej
            }
        }
    }
    return true;
}
void generuj_permutacje(int perm[], int start, int n, int *licznik) {
    if (start == n) {
        
        if (czy_bezpieczne(perm, n)) {
            for (int i = 0; i < n; i++) {
                printf("%d ", perm[i]);
            }
            printf("\n");
            (*licznik)++;
        }
        return;
    }
    
    for (int i = start; i < n; i++) {
        int temp = perm[start];
        perm[start] = perm[i];
        perm[i] = temp;
        
        generuj_permutacje(perm, start + 1, n, licznik);
        
        temp = perm[start];
        perm[start] = perm[i];
        perm[i] = temp;
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Użycie: %s <n>\n", argv[0]);
        printf("Przykład: %s 4\n", argv[0]);
        return 1;
    }
    
    int n = atoi(argv[1]);
    if (n < 1 || n > 12) {
        printf("Błąd: n musi być w zakresie od 1 do 12\n");
        return 1;
    }
    
    printf("Szukanie rozwiązań dla problemu %d hetmanów...\n", n);
    printf("Rozwiązania (permutacje wierszy dla kolumn 0..%d):\n", n-1);

    // Tworzymy początkową permutację [1, 2, 3, ..., n]
    int *perm = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        perm[i] = i + 1;
    }
    
    int licznik = 0;
    generuj_permutacje(perm, 0, n, &licznik);
    
    printf("Liczba rozwiazan: %d\n", licznik);
    
    free(perm);
    return 0;
}
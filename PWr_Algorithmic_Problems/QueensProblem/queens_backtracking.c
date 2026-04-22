#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int global_count = 0; 

void drukuj_rozwiazanie(int position[], int n) {
    for (int i = 1; i <= n; i++) {
        printf("%d ", position[i]);
    }
    printf("\n");
}

void ustaw(int i, int n, int position[], bool bije_wiersz[], bool bije_przek1[], bool bije_przek2[]) {
    for (int j = 1; j <= n; j++) {
        if (!bije_wiersz[j] && !bije_przek1[i + j] && !bije_przek2[i - j + n - 1]) {
            // Ustawiamy hetmana
            position[i] = j;
            bije_wiersz[j] = true;
            bije_przek1[i + j] = true;
            bije_przek2[i - j + n - 1] = true;
            
            if (i < n) {
                ustaw(i + 1, n, position, bije_wiersz, bije_przek1, bije_przek2);
            } else {
                drukuj_rozwiazanie(position, n);
                global_count++;
            }
            
            // usuwamy hetmana
            position[i] = 0;
            bije_wiersz[j] = false;
            bije_przek1[i + j] = false;
            bije_przek2[i - j + n - 1] = false;
        }
    }
}

void hetmani(int n) {
    int *position = calloc(n + 2, sizeof(int)); // pozycje hetmanów 
    bool *bije_wiersz = calloc(n + 2, sizeof(bool)); 
    bool *bije_przek1 = calloc(2 * n + 2, sizeof(bool)); 
    bool *bije_przek2 = calloc(2 * n + 2, sizeof(bool));
    
    
    for (int i = 0; i <= n + 1; i++) {
        position[i] = 0;
        bije_wiersz[i] = false;
    }
    for (int i = 0; i <= 2 * n + 1; i++) {
        bije_przek1[i] = false;
        bije_przek2[i] = false;
    }
    
    global_count = 0;
    ustaw(1, n, position, bije_wiersz, bije_przek1, bije_przek2);
    
    printf("Liczba rozwiazan:  %d\n", global_count);
    

    free(position);
    free(bije_wiersz);
    free(bije_przek1);
    free(bije_przek2);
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
    
    hetmani(n);
    
    return 0;
}
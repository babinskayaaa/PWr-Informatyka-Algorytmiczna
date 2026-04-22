#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int main() {
    int codes[1296][4];
    int count = 0;
    for (int a = 1; a <= 6; a++)
        for (int b = 1; b <= 6; b++)
            for (int c = 1; c <= 6; c++)
                for (int d = 1; d <= 6; d++) {
                    codes[count][0] = a;
                    codes[count][1] = b;
                    codes[count][2] = c;
                    codes[count][3] = d;
                    count++;
                }
    
    int mozliwe[1296];
    for (int i = 0; i < 1296; i++) mozliwe[i] = 1;
    
    int proba = 0;
    
    while (proba < 8) {
        proba++;

        int zgadnij_idx = -1;
        for (int i = 0; i < 1296; i++) {
            if (mozliwe[i]) {
                zgadnij_idx = i;
                break;
            }
        }
        if (zgadnij_idx == -1) {
            printf("Oszukujesz!\n");
            break;
        }
        
        printf("%d:", proba);
        for (int i = 0; i < 4; i++) {
            printf(" %d", codes[zgadnij_idx][i]);
        }
        printf("?\n");

        int na_miejscu, nie_na_miejscu;
        printf("Na swoim miejscu: ");
        scanf("%d", &na_miejscu);
        printf("Nie na swoim miejscu: ");
        scanf("%d", &nie_na_miejscu);
        
        if (na_miejscu == 4) {
            printf("Wygrałem.\n");
            break;
        }
 
        int nowe_mozliwe[1296];
        int nowe_count = 0;
        
        for (int i = 0; i < 1296; i++) {
            if (mozliwe[i]) {
                int miejsca = 0, cyfry = 0;
                int uzyte_zgadnij[4] = {0};
                int uzyte_kod[4] = {0};
                
                for (int j = 0; j < 4; j++) {
                    if (codes[zgadnij_idx][j] == codes[i][j]) {
                        miejsca++;
                        uzyte_zgadnij[j] = 1;
                        uzyte_kod[j] = 1;
                    }
                }

                for (int j = 0; j < 4; j++) {
                    if (!uzyte_zgadnij[j]) {
                        for (int k = 0; k < 4; k++) {
                            if (!uzyte_kod[k] && codes[zgadnij_idx][j] == codes[i][k]) {
                                cyfry++;
                                uzyte_kod[k] = 1;
                                break;
                            }
                        }
                    }
                }
                
                if (miejsca == na_miejscu && cyfry == nie_na_miejscu) {
                    nowe_mozliwe[nowe_count] = i;
                    nowe_count++;
                }
            }
        }
        
        for (int i = 0; i < 1296; i++) mozliwe[i] = 0;
        for (int i = 0; i < nowe_count; i++) {
            mozliwe[nowe_mozliwe[i]] = 1;
        }
        
        if (nowe_count == 0) {
            printf("Oszukujesz!\n");
            break;
        }
    }
    
    return 0;
}


/*
ODPOWIEDŹ NA PYTANIE Z ZADANIA 3C:
"Czy może on być uogólniony do wszystkich 10 cyfr?"

TAK, program może być uogólniony do wszystkich 10 cyfr (0-9 lub 1-10).

WYMAGANE ZMIANY:
1. ZMIANA ZAKRESU CYFR:
   Obecnie:  for (int a = 1; a <= 6; a++) ...
   Po zmianie: for (int a = 0; a <= 9; a++) ...  // dla cyfr 0-9
   lub:        for (int a = 1; a <= 10; a++) ... // dla cyfr 1-10

2. ZWIĘKSZENIE ROZMIARU TABLIC:
   Obecnie: int codes[1296][4];  // 6^4 = 1296
   Po zmianie: int codes[10000][4];  // 10^4 = 10000
   
   int mozliwe[10000];  // zamiast [1296]

3. ZWIĘKSZENIE MAKSYMALNEJ LICZBY PRÓB (opcjonalne):
   Obecnie: while (proba < 8) ...
   Po zmianie: while (proba < 12) ...  // bo jest więcej możliwości
*/
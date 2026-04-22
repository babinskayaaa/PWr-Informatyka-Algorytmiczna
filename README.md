Problem N-Hetmanów (N-Queens Problem)
Repozytorium zawiera rozwiązania klasycznego problemu algorytmicznego zrealizowane w ramach studiów na kierunku Informatyka Algorytmiczna (PWr).
Zastosowane podejścia Permutacje (queens.py, queens_permutations.c): 
  Generowanie wszystkich permutacji wierszy i sprawdzanie konfliktów na przekątnych.
  Backtracking (queens_backtracking.c): Optymalny algorytm z powrotami, wykorzystujący tablice pomocnicze do sprawdzania ataków w czasie O(1).

Mastermind Solver
Implementacja algorytmu rozwiązującego grę logiczną Mastermind. Projekt stworzony w ramach studiów na kierunku Informatyka Algorytmiczna (PWr).
Program pełni rolę "zgadującego" — na podstawie odpowiedzi użytkownika (liczba trafień na swoich miejscach i poza nimi) eliminuje kody niemożliwe, 
aż do odnalezienia poprawnego rozwiązania.
Technologia i Języki
Projekt zawiera implementacje w trzech językach, co pozwala na porównanie ich składni i wydajności:
Ada (mastermind.adb): Główna implementacja z wykorzystaniem silnego typowania.
C (mastermind.c): Optymalna pod względem szybkości wersja niskopoziomowa.
Python (mastermind.py): Czytelna wersja skryptowa.


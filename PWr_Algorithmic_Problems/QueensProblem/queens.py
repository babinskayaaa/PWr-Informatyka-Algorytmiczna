import sys
def czy_bezpieczne(perm, n):
    for i in range(n):
        for j in range(i + 1, n):
            if abs(i - j) == abs(perm[i] - perm[j]):
                return False
    return True

def generuj_permutacje(perm, start, n, licznik):
    if start == n:
        if czy_bezpieczne(perm, n):
            print(' '.join(str(x) for x in perm))
            licznik[0] += 1
        return
    
    for i in range(start, n):
        perm[start], perm[i] = perm[i], perm[start]
        generuj_permutacje(perm, start + 1, n, licznik)
        perm[start], perm[i] = perm[i], perm[start]

def main():
    if len(sys.argv) != 2:
        print(f"Użycie: {sys.argv[0]} <n>")
        print(f"Przykład: {sys.argv[0]} 4")
        sys.exit(1)
    
    n = int(sys.argv[1])
    
    if n < 1 or n > 12:
        print("Błąd: n musi być w zakresie od 1 do 12")
        sys.exit(1)
    
    print(f"Szukanie rozwiązań dla problemu {n} hetmanów...")
    print(f"Rozwiązania (permutacje wierszy dla kolumn 0..{n-1}):")
    
    perm = list(range(1, n + 1))
    licznik = [0]
    
    generuj_permutacje(perm, 0, n, licznik)
    
    print(f"Liczba rozwiazan: {licznik[0]}")

if __name__ == "__main__":
    main()
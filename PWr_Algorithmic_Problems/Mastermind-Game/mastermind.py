import sys
def mastermind():
    all_codes = []
    for a in range(1, 7):
        for b in range(1, 7):
            for c in range(1, 7):
                for d in range(1, 7):
                    all_codes.append([a, b, c, d])
    
    possible = [True] * len(all_codes)
    
    attempts = 0
    solved = False
    
    while attempts < 8 and not solved:
        attempts += 1
        guess_idx = -1
        for i in range(len(all_codes)):
            if possible[i]:
                guess_idx = i
                break
        
        if guess_idx == -1:
            print(f"{attempts}: brak możliwych kodów")
            continue
        
        guess = all_codes[guess_idx]
        print(f"{attempts}: {' '.join(map(str, guess))}?")
        
        try:
            exact = int(input("Na swoim miejscu: "))
            wrong = int(input("Nie na swoim miejscu: "))
        except ValueError:
            print("Błąd! Wprowadź liczby.")
            return

        if exact == 4:
            print("Wygrałem.")
            solved = True
            break

        if exact < 0 or wrong < 0 or exact + wrong > 4:
            continue
        
        for i in range(len(all_codes)):
            if possible[i]:
                code = all_codes[i]
                
                exact_matches = 0
                wrong_matches = 0
                
                used_guess = [False] * 4
                used_code = [False] * 4
                
                for j in range(4):
                    if guess[j] == code[j]:
                        exact_matches += 1
                        used_guess[j] = True
                        used_code[j] = True
                
                for j in range(4):
                    if not used_guess[j]:
                        for k in range(4):
                            if not used_code[k] and guess[j] == code[k]:
                                wrong_matches += 1
                                used_code[k] = True
                                break
                
                if not (exact_matches == exact and wrong_matches == wrong):
                    possible[i] = False
    
    if not solved:
        remaining = sum(1 for p in possible if p)
        if remaining == 0:
            print("Oszukujesz!")
        else:
            print(f"Nie udało się w 8 próbach. Pozostało {remaining} kodów.")

if __name__ == "__main__":
    mastermind()



# ODPOWIEDŹ NA PYTANIE Z ZADANIA 3P:
# "Czy może on być uogólniony do wszystkich 10 cyfr?"

# TAK, program może być uogólniony do wszystkich 10 cyfr (0-9 lub 1-10).

# WYMAGANE ZMIANY W KODZIE PYTHON:
# 1. ZMIANA ZAKRESU CYFR W GENEROWANIU KODÓW:
#    Obecnie:   range(1, 7)  # cyfry 1-6
#    Dla 0-9:   range(0, 10) # cyfry 0-9
#    Dla 1-10:  range(1, 11) # cyfry 1-10

# 2. ZWIĘKSZENIE LICZBY KODÓW:
#    - Dla 6 cyfr: 6^4 = 1296 kodów
#    - Dla 10 cyfr: 10^4 = 10000 kodów

# 3. ZWIĘKSZENIE MAKSYMALNEJ LICZBY PRÓB (opcjonalne):
#    Obecnie:   while attempts < 8:
#    Po zmianie: while attempts < 12:  # zalecane dla 10 cyfr


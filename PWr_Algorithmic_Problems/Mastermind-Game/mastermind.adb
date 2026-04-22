with Ada.Text_IO; use Ada.Text_IO;
with Ada.Integer_Text_IO; use Ada.Integer_Text_IO;

procedure Mastermind is
   
   Total_Codes : constant := 1296;  -- 6^4 = 1296
   Max_Attempts : constant := 8;
   
   type Code is array (1..4) of Integer;
   type Codes_Array is array (1..Total_Codes) of Code;
   
   wszystkie_kody : Codes_Array;
   mozliwe : array (1..Total_Codes) of Boolean;
   
   idx : Integer := 1;
   proba : Integer := 0;
   zgadniete : Boolean := False;
   
begin
   for i in 1..Total_Codes loop
      mozliwe(i) := True;
   end loop;

   for a in 1..6 loop
      for b in 1..6 loop
         for c in 1..6 loop
               for d in 1..6 loop
                  wszystkie_kody(idx)(1) := a;
                  wszystkie_kody(idx)(2) := b;
                  wszystkie_kody(idx)(3) := c;
                  wszystkie_kody(idx)(4) := d;
                  idx := idx + 1;
               end loop;
         end loop;
      end loop;
   end loop;
   
   while proba < Max_Attempts and not zgadniete loop
      proba := proba + 1;
      declare
         zgadnij_idx : Integer := 0;
      begin
         for i in 1..Total_Codes loop
               if mozliwe(i) then
                  zgadnij_idx := i;
                  exit;
               end if;
         end loop;
         
         if zgadnij_idx = 0 then
               null;  
         else
               Put(proba, 0); Put(":");
               for i in 1..4 loop
                  Put(" "); Put(wszystkie_kody(zgadnij_idx)(i), 0);
               end loop;
               Put_Line("?");
               
               declare
                  na_miejscu, nie_na_miejscu : Integer;
               begin
                  Put("Na swoim miejscu: "); 
                  Get(na_miejscu);
                  Put("Nie na swoim miejscu: "); 
                  Get(nie_na_miejscu);

                  if na_miejscu = 4 then
                     Put_Line("Wygrałem.");
                     zgadniete := True;
                     exit;  
                  end if;
                  
                  if na_miejscu < 0 or nie_na_miejscu < 0 or 
                     na_miejscu + nie_na_miejscu > 4 then
                     null;
                  else
                     for i in 1..Total_Codes loop
                           if mozliwe(i) then
                              declare
                                 miejsca, cyfry : Integer := 0;
                                 uzyte_z, uzyte_k : array (1..4) of Boolean := 
                                       (others => False);
                              begin
                                 for j in 1..4 loop
                                       if wszystkie_kody(zgadnij_idx)(j) = wszystkie_kody(i)(j) then
                                          miejsca := miejsca + 1;
                                          uzyte_z(j) := True;
                                          uzyte_k(j) := True;
                                       end if;
                                 end loop;
                                 
                                 for j in 1..4 loop
                                       if not uzyte_z(j) then
                                          for k in 1..4 loop
                                             if not uzyte_k(k) and then 
                                                wszystkie_kody(zgadnij_idx)(j) = wszystkie_kody(i)(k) then
                                                   cyfry := cyfry + 1;
                                                   uzyte_k(k) := True;
                                                   exit;
                                             end if;
                                          end loop;
                                       end if;
                                 end loop;
                                 
                                 if not (miejsca = na_miejscu and cyfry = nie_na_miejscu) then
                                       mozliwe(i) := False;
                                 end if;
                              end;
                           end if;
                     end loop;
                  end if;
               end;
         end if;
      end;
   end loop;

   if zgadniete then
      null; 
   else
      declare
         pozostale : Integer := 0;
         czy_oszustwo : Boolean := False;
      begin
         for i in 1..Total_Codes loop
               if mozliwe(i) then
                  pozostale := pozostale + 1;
               end if;
         end loop;

         if pozostale = 0 then
               czy_oszustwo := True;
         end if;
         
         if czy_oszustwo then
               Put_Line("Oszukujesz!");
         else
               Put("Nie udało się w ");
               Put(Max_Attempts, 0);
               Put(" próbach. Pozostało ");
               Put(pozostale, 0);
               Put_Line(" kodów.");
         end if;
      end;
   end if;
   
end Mastermind;

-- ============================================================================
-- ODPOWIEDŹ NA PYTANIE Z ZADANIA 3A:
-- "Czy może on być uogólniony do wszystkich 10 cyfr?"
-- ============================================================================

-- TAK, program może być uogólniony do wszystkich 10 cyfr (0-9 lub 1-10).

-- WYMAGANE ZMIANY W KODZIE ADA:

-- 1. ZMIANA STAŁEJ TOTAL_CODES:
--    Obecnie:   Total_Codes : constant := 1296;  -- 6^4
--    Po zmianie: Total_Codes : constant := 10000; -- 10^4 dla cyfr 0-9 lub 1-10

-- 2. ZMIANA ZAKRESU PĘTLI GENERUJĄCYCH:
--    Obecnie:   for a in 1..6 loop
--    Dla 0-9:   for a in 0..9 loop
--    Dla 1-10:  for a in 1..10 loop

-- 3. ZWIĘKSZENIE ROZMIARU TABLIC:
--    Obecnie:   type Codes_Array is array (1..1296) of Code;
--    Po zmianie: type Codes_Array is array (1..10000) of Code;
--    
--    wszystkie_kody : Codes_Array;  -- automatycznie dostosuje rozmiar
--    mozliwe : array (1..10000) of Boolean;

-- 4. ZWIĘKSZENIE MAKSYMALNEJ LICZBY PRÓB (opcjonalne):
--    Obecnie:   Max_Attempts : constant := 8;
--    Po zmianie: Max_Attempts : constant := 12;  -- zalecane dla 10 cyfr
# LAN Party - Proiect Structuri de Date

## Despre proiect

Programul simulează un turneu de tip LAN Party. Citește echipele înscrise, le selectează pe cele mai bune, simulează meciurile și afișează rezultatele și clasamentul final.



## Cum se rulează

**Compilare:**
```bash
make build
```

**Rulare pe un test:**
```bash
./lanParty date/t1/c.in date/t1/d.in out/out1.out
```

**Verificare automată (toate testele):**
```bash
bash checker.sh
```

## Ce face programul

Programul primește 3 argumente: fișierul cu codul cerinței, fișierul cu date și fișierul de ieșire.

În funcție de conținutul fișierului `c.in`:
- `1 0 0 0` → **Task 1**: selectează echipele și afișează lista
- `1 1 0 0` → **Task 2**: simulează turneul (coadă de meciuri + stivă de câștigători)
- `1 1 1 0` → **Task 3**: adaugă clasamentul TOP 8 într-un arbore binar de căutare

## Organizarea codului (main.c)

Codul e organizat în 4 părți:

**1. Structuri de date**
- `Jucator` — nume și punctaj
- `Echipa` — nume, număr jucători, total puncte, lista jucătorilor
- `Nod` — element de listă înlănțuită (folosit pentru listă, coadă și stivă)
- `Meci` — pereche de două echipe
- `NodBST` — nod pentru arborele binar de căutare

**2. Task 1 — Lista de echipe**

Se citesc echipele și se adaugă la începutul listei (prepend), astfel lista e în ordine inversă față de fișier. Se elimină echipele cu cel mai mic scor până rămâne o putere a lui 2. Scorul se compară ca fracții întregi (total × nrJucatori) pentru a evita erorile de virgulă mobilă.

**3. Task 2 — Turneul**

Se formează o coadă de meciuri din lista de echipe. La fiecare rundă:
- Se afișează meciurile din coadă
- Se joacă fiecare meci (câștigă echipa cu scorul mai mare; la egalitate câștigă a doua echipă din meci)
- Câștigătorii primesc +1 punct per jucător și sunt puși într-o stivă
- Stiva e golită și echipele sunt puse înapoi în coadă pentru runda următoare
- Când rămân 8 echipe, acestea sunt salvate pentru Task 3

**4. Task 3 — Clasament TOP 8**

Cele 8 echipe sunt introduse într-un arbore binar de căutare (BST) ordonat după scor. La scoruri egale, ordonarea e după nume descrescător. Parcurgerea inversă (dreapta → rădăcină → stânga) produce clasamentul descrescător.

## Unde s-ar putea îmbunătăți

- Funcția `marimeLista` parcurge lista la fiecare apel — s-ar putea ține un contor separat pentru eficiență
- Memoria jucătorilor e copiată de mai multe ori în timpul turneului — s-ar putea folosi pointeri
- Task 3 folosește un BST simplu neechilibrat — un AVL tree ar fi mai eficient pentru date multe


# Proiect POO – Magazin Online

## 1. Descrierea proiectului

Acest proiect reprezintă o aplicație în C++ pentru gestionarea produselor unui magazin online.

Programul permite administrarea produselor alimentare și electronice, oferind posibilitatea de a adăuga, afișa, căuta, modifica și șterge produse.

## 2. Structura claselor

Proiectul conține patru clase:

- **Produs** – clasa de bază. Conține ID-ul, numele și prețul produsului.
- **ProdusAlimentar** – clasă derivată din Produs. Adaugă anul expirării.
- **ProdusElectronic** – clasă derivată din Produs. Adaugă perioada de garanție.
- **Magazin** – gestionează produsele prin intermediul unui vector de pointeri.

Clasele ProdusAlimentar și ProdusElectronic moștenesc public clasa Produs.

## 3. Concepte POO utilizate

În cadrul proiectului au fost utilizate:
- Încapsularea atributelor;
- Moștenirea;
- Polimorfismul prin metode virtuale și redefinirea acestora;
- Constructor implicit, constructor cu parametri și constructor de copiere pentru clasa de bază;
- Destructor virtual;
- Atribut static și metodă statică;
- Supraîncărcarea metodelor.

## 4. Funcționalități

Aplicația permite:
1. Afișarea tuturor produselor;
2. Adăugarea unui produs alimentar sau electronic;
3. Căutarea unui produs după ID;
4. Modificarea prețului;
5. Ștergerea unui produs;
6. Afișarea statisticilor;
7. Salvarea unui raport în fișierul `raport.out`.

Produsele inițiale sunt citite din fișierul `date.in`.

## 5. Fișierele proiectului

- `main.cpp` – conține codul sursă;
- `date.in` – conține produsele inițiale;
- `README.md` – descrierea proiectului și instrucțiunile de utilizare;
- `AI.md` – documentarea utilizării asistentului AI;
- `.gitignore` – fișierul pentru excluderea fișierelor generate.

Fișierul `raport.out` este creat automat la salvarea raportului.

## 6. Compilare și rulare

Pentru compilare se utilizează comanda:

```bash
g++ main.cpp -o magazin
```

Pentru rulare:

```bash
./magazin
```

Pe Windows, programul poate fi pornit cu:

```bash
magazin.exe
```

Fișierul `date.in` trebuie să se afle în același director din care este pornit programul.

## 7. Exemplu de rulare

La pornirea programului sunt citite cele 6 produse din fișierul `date.in`.

Exemplu de meniu:

```text
===== MAGAZIN ONLINE =====
1. Afisare produse
2. Adaugare produs
3. Cautare produs
4. Modificare pret
5. Stergere produs
6. Statistici
7. Salvare raport
0. Iesire
Alege optiunea:
```

Prin alegerea opțiunii 1 sunt afișate produsele, iar prin opțiunea 6 sunt calculate statisticile magazinului.

## 8. Tehnologii utilizate

- Limbajul C++;
- Programare orientată pe obiecte;
- Vectori și pointeri;
- Fișiere pentru citire și scriere.

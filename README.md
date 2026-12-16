
# Proiect POO - Magazin Online

## 1. Descrierea proiectului

Acest proiect reprezinta o aplicatie simpla
pentru gestionarea unui magazin online.

Programul permite adaugarea, afisarea,
cautarea, modificarea si stergerea produselor.

Produsele pot fi alimentare sau electronice.

## 2. Clasele proiectului

Proiectul contine 4 clase:

- Produs: clasa de baza. Contine ID-ul,
  numele si pretul produsului.

- ProdusAlimentar: clasa derivata din Produs.
  Contine anul expirarii.

- ProdusElectronic: clasa derivata din Produs.
  Contine perioada de garantie.

- Magazin: gestioneaza produsele folosind
  un vector.

ProdusAlimentar si ProdusElectronic
mostenesc clasa Produs.

Clasa Magazin contine vectorul de produse.

## 3. Functionalitati

- Afisarea produselor.
- Adaugarea produselor.
- Cautarea dupa ID.
- Modificarea pretului.
- Stergerea produselor.
- Afisarea statisticilor.
- Salvarea unui raport in raport.out.

## 4. Fisiere

- main.cpp - codul sursa.
- date.in - datele initiale.
- raport.out - raportul generat de program.

## 5. Compilare si rulare

Programul se compileaza cu:

g++ main.cpp -o magazin

Se ruleaza cu:

./magazin

Fisierul date.in trebuie sa fie in
acelasi director cu programul.

## 6. Exemplu de rulare

La pornire sunt incarcate 6 produse.

Se poate selecta optiunea 1 pentru afisarea
produselor sau optiunea 6 pentru statistici.

Optiunea 0 inchide programul.

## 7. Tehnologii utilizate

- C++
- Programare orientata pe obiecte
- Mostenire
- Incapsulare
- Vectori
- Fisiere

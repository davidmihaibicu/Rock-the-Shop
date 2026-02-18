# 🎵 Rock The Shop (Enterprise Grade C++ ERP System)

Acest proiect este o soluție software de tip **Enterprise Resource Planning (ERP)** dezvoltată în **C++20**, specializată în managementul operațiunilor dintr-un magazin de muzică și merchandising. Aplicația integrează gestiunea inventarului, resurse umane (HR), salarizare și un motor complex de procesare a tranzacțiilor.

---

## 🏗️ Arhitectura Tehnică (OOP & Design)

Sistemul utilizează o arhitectură ierarhică bazată pe pointeri inteligenți (`std::shared_ptr`) pentru a asigura o gestionare eficientă și sigură a memoriei în containere polimorfice.

### 📦 Gestiunea Inventarului
Toate produsele sunt derivate din clasa abstractă `Produs`, care implementează un sistem de auto-indexare a codurilor unice:
* **Cloth**: Articole vestimentare cu adaos comercial fix (+20 RON).
* **Disc**: Managementul albumelor muzicale (CD/Vinil).
* **DiscVintage**: Extensie polimorfică ce calculează prețul în funcție de **coeficientul de raritate** și starea "Mint Condition" (+15 RON).



### 👥 Sistemul de Resurse Umane & Payroll
O ierarhie de angajați care automatizează calculul veniturilor:
* **Validare CNP**: Implementare algoritmică pentru verificarea cifrei de control (modulo 11 cu constanta `279146358279`) și extragerea automată a metadatelor (vârstă, sex, dată naștere).
* **Roluri Polimorfice**: Manageri (coeficient 1.25), Operatori (comision din vânzări) și Asistenți (salariu bazat pe vechime).

---

## 🚀 Mecanisme de Funcționare Detaliate

### ⚙️ Simularea Procesării Comenzilor
Logica de tranzacționare nu este o simplă scădere din stoc, ci o simulare bazată pe reguli de integritate:

1.  **Validare Multi-Criterială**: Metoda `ok()` verifică dacă o comandă respectă pragul minim de **100 RON**, limitele cantitative (max. 5 discuri, 3 haine) și existența produselor.
2.  **Procesarea Temporală**: Fiecare comandă are o durată de procesare (în secunde). Sistemul simulează fluxul de lucru prin actualizarea stocului doar pentru comenzile validate, decrementând unitățile disponibile în timp real.
3.  **Finalizarea Tranzacției**: Odată procesată, valoarea comenzii este atribuită operatorului care a efectuat-o pentru calculul comisionului.

### 💰 Algoritmul de Salarizare
Venitul lunar este generat dinamic pentru a reflecta realitatea economică:

$$Salariu_{Net} = (Base + 100 \cdot XP) \cdot Coef_{Rol} + Commission + Bonus_{Birthday}$$

* **XP**: Experiență calculată via `std::chrono` între data angajării și momentul actual.
* **Birthday Bonus**: 100 RON acordați automat dacă luna curentă coincide cu luna nașterii identificată în CNP.

---

## 🛡️ Robustețe și Gestiunea Excepțiilor

Aplicația utilizează o ierarhie de excepții custom pentru a asigura stabilitatea sistemului în fața datelor invalide:

* `CNPException`: Declanșată la introducerea unui format invalid sau a unei cifre de control eronate.
* `StockException`: Aruncată atunci când stocul unui produs devine negativ sau o comandă solicită mai multe unități decât cele disponibile.
* `TypeException`: Garantează că tipul produsului (ex: CD/Vinil) se încadrează în categoriile suportate.
* `nameException`: Impune limite de lungime (3-30 caractere) pentru numele angajaților.

---

## 🛠️ Stack Tehnologic
* **C++20**: Utilizarea modernă a bibliotecii `<chrono>` (`year_month_day`) pentru precizie temporală.
* **STL**: Utilizarea intensivă a containerelor `std::vector` și a algoritmilor de sortare pentru rapoarte.
* **I/O Management**: Persistența datelor prin fișiere `.txt` și generarea de analytics în format **CSV**.

---

## ⚙️ Instalare și Structura Proiectului

### Organizarea Fișierelor
```text
./ (Root)
├── RockTheShop (Executabil)
├── comenzi.txt (Input File)
├── *.csv (Generated Reports)
└── Source_Code/ (Sursă)
    ├── main.cpp, produs.cpp, etc.
```

### Cerințe de Sistem

* Compilator compatibil C++20 (GCC 10+, Clang 10+ sau MSVC 19.29+).


### Compilare

```bash
g++ -std=c++20 *.cpp -o RockTheShop
```


### Executare

```bash
./RockTheShop
``` 
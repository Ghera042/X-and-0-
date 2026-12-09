# X și 0 (Tic-Tac-Toe)

Autor: Latiș Cristian · Lucrare de laborator nr. 6 · 2026

## Descrierea proiectului

Joc de consolă X și 0 în C++17, cu două moduri de joc alese într-un meniu la pornire:

1. **doi jucători** – X și 0 mută pe rând de la tastatură;
2. **contra calculatorului** – omul joacă cu X, calculatorul cu 0 și alege o celulă liberă la întâmplare.

Rezultatul fiecărei partide terminate (victorie X, victorie 0 sau egalitate) se salvează într-o bază de date SQLite, `tictactoe.db`, și rămâne păstrat între rulări.

Programul este împărțit în componente cu câte o singură sarcină:

| Fișier | Responsabilitate |
|---|---|
| `GameEngine.hpp/.cpp` | Regulile jocului și starea partidei (tabla, tura, câștigătorul, istoricul) |
| `Storage.hpp/.cpp` | Salvarea și citirea rezultatelor (SQLite) |
| `Computer.hpp/.cpp` | Alegerea unei mutări aleatorii pentru calculator |
| `BaseRenderer.hpp`, `Renderer.hpp/.cpp` | Toată afișarea și toate textele, prin `std::ostream&` |
| `Listener.hpp/.cpp` | Citirea comenzilor, prin `std::istream&` |
| `main.cpp` | Meniul, bucla jocului, salvarea rezultatului |
| `tests/` | Testele claselor care reprezintă datele |

`GameEngine` și `Storage` (clasele de date) sunt compilate ca biblioteci statice, `libengine.a` și `libstorage.a`. Descrierea detaliată a fiecărui fișier este în `DESCRIERE_FISIERE.txt`.

## Regulile jocului

- Tabla are 3×3 celule. Jucătorii sunt **X** și **0**; X mută primul, apoi se mută pe rând.
- La fiecare tură, jucătorul alege o celulă liberă și o marchează cu simbolul său.
- Câștigă cine are primul 3 simboluri identice pe un rând, pe o coloană sau pe o diagonală.
- Dacă toate cele 9 celule sunt ocupate și nimeni nu a câștigat, partida se termină la egalitate.
- O mutare pe o celulă ocupată sau în afara tablei este respinsă, iar tura nu se schimbă.

| Comandă | Acțiune |
|---|---|
| `1` / `2` / `q` | În meniul de la început: alegerea modului sau ieșire |
| `<rând> <coloană>` (ex. `2 2`) | Mutare, cu valori de la 1 la 3 |
| `r` / `restart` | Joc nou, în același mod |
| `q` / `quit` | Ieșire |

Comenzile se scriu cu litere mici. În modul contra calculatorului, omul mută primul.

## Dependențe

| Categorie | Cerință |
|---|---|
| Mediu de dezvoltare | Visual Studio pe Windows (soluția este în format `.slnx`, deci o versiune recentă de Visual Studio 2022 sau Visual Studio 2026) cu componenta *Desktop development with C++*; alternativ, orice terminal cu `make` (Linux, WSL, MSYS2) |
| Compilator | MSVC (inclus în Visual Studio) sau `g++` cu suport C++17 (testat cu g++ 13.3 și GNU Make 4.3, Ubuntu 24.04) |
| Standard | C++17 |
| Bibliotecă terță: SQLite | **Windows / Visual Studio:** SQLite-ul inclus în Windows 10/11 (`winsqlite3`), cu header și bibliotecă din Windows SDK; nu se instalează nimic. **Linux / WSL:** `sudo apt install libsqlite3-dev`. **MSYS2:** `pacman -S mingw-w64-ucrt-x86_64-sqlite3`. **macOS:** `brew install sqlite` |
| Instrument pentru documentație (opțional) | [Doxygen](https://www.doxygen.nl/) – Windows: instalatorul de pe site; Linux: `sudo apt install doxygen` |
| Teste | Niciuna: se folosește un mini-cadru propriu din `tests/test.hpp` |

## Construirea aplicației

### Visual Studio

În folderul proiectului este pregătită soluția `Lab.6.slnx`. Soluția conține un singur proiect de consolă, `Lab.6`, în care sunt compilate fișierele aplicației și clasele `GameEngine` și `Storage`.

Deschideți `Lab.6.slnx` în Visual Studio 2022/2026 cu componenta **Desktop development with C++** și Windows SDK. Proiectul folosește C++17 și configurații x64/x86 Debug/Release. Pentru a porni jocul, selectați `Lab.6` ca Startup Project și apăsați **Ctrl+F5**. SQLite este legat prin biblioteca `winsqlite3` din Windows SDK; baza `tictactoe.db` se creează în directorul de lucru al aplicației.

Directorul `tests/` conține testele sursă descrise mai jos; acestea se pot construi și rula cu `make test` în Linux/WSL/MSYS2.
### Linux / WSL / MSYS2 (Makefile)

```bash
make CPPFLAGS=-I/cale/include SQLITE_LIBS="-L/cale/lib -lsqlite3"
```

Pașii manuali, cei pe care îi execută Makefile-ul:

```bash
g++ -std=c++17 -c GameEngine.cpp -o GameEngine.o
ar rcs libengine.a GameEngine.o

g++ -std=c++17 -c Storage.cpp -o Storage.o
ar rcs libstorage.a Storage.o

g++ -std=c++17 -c main.cpp Listener.cpp Renderer.cpp Computer.cpp
g++ main.o Listener.o Renderer.o Computer.o -L. -lstorage -lengine -lsqlite3 -o tictactoe
```

Ordinea la legare contează: fișierele obiect vin primele, apoi bibliotecile, iar `-lstorage` trebuie să fie înaintea `-lsqlite3`, de care depinde.

## Teste

Directorul `tests/` conține testele claselor care reprezintă datele:

| Fișier | Ce testează |
|---|---|
| `test_engine.cpp` | `GameEngine`: starea inițială, mutări valide și invalide, toate cele 8 linii câștigătoare plus victoria lui 0, egalitatea, `reset()`, copierea și comparația, `movesOf()`, ordinea mutărilor |
| `test_storage.cpp` | `Storage`: baza goală, salvarea și numărarea rezultatelor, persistența după redeschiderea bazei, o cale imposibilă pentru fișier |
| `test_main.cpp`, `test.hpp` | Mini-cadrul de testare (`CHECK`) și programul care rulează toate testele |

Testele pentru `Storage` creează fișierul `test_tictactoe.db` în folderul curent și îl șterg la sfârșit; `tictactoe.db` nu este atins.

## Documentația codului

Fiecare fișier antet are un comentariu Doxygen cu metainformații (`@file`, `@brief`, proiect, `@author`, `@date`), descrierea clasei sau a tipului de date și descrierea fiecărei metode (`@param`, `@return`). Documentația HTML se generează cu fișierul `Doxyfile`, din folderul proiectului:

```bash
doxygen Doxyfile
```

Pagina de start este `docs/html/index.html`, iar pagina principală a documentației este acest `README.md`; de aceea `README.md` trebuie să fie în același folder cu `Doxyfile`.



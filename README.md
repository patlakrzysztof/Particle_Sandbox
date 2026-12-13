# Particle Sandbox Simulator - Raport Projektu

## Autorzy

- **Patla Krzysztof** 
- **Pochwalski Paweł**

---

## 📋 Spis Treści

1. [Opis Projektu](#opis-projektu)
2. [Spójność i Kompletność](#spójność-i-kompletność)
3. [Wkład Własny](#wkład-własny)
4. [Wymagania Techniczne](#wymagania-techniczne)
5. [Instrukcja Obsługi](#instrukcja-obsługi)
6. [Architektura i Struktura Kodu](#architektura-i-struktura-kodu)
7. [Biblioteki Niestandardowe](#biblioteki-niestandardowe)
8. [Użycie AI](#użycie-ai)
9. [Instrukcja Instalacji](#instrukcja-instalacji)
10. [Jakość Kodu](#jakość-kodu)

---

## Opis Projektu

**Particle Sandbox Simulator** to interaktywny symulator cząsteczek typu "falling sand".
Użytkownik rysuje różne materiały (piasek, wodę, olej, lawę, kwas, gaz, ogień...) na planszy
i obserwuje, jak spadają, płyną, unoszą się i reagują ze sobą.

**Główna koncepcja:** każda komórka planszy to jedna cząsteczka. Sposób poruszania się wynika
z jej stanu skupienia i gęstości, a oddziaływania między materiałami są opisane w jednej tabeli reakcji.

### Funkcjonalności:

- **12 materiałów** - piasek, kamień, drewno, woda, olej, lawa, kwas, gaz, ogień, żar, dym, para
- **Fizyka oparta na gęstości** - piasek tonie w wodzie, olej pływa po wodzie, gaz unosi się nad dymem
- **Grawitacja z przyspieszeniem** - swobodnie spadające cząsteczki przyspieszają, w cieczy toną powoli
- **Reakcje** - ogień podpala drewno (które tli się jako żar), gaz wybucha, lawa z wodą zastyga w kamień
  i wytwarza parę, para skrapla się w krople wody, kwas rozpuszcza piasek, kamień i drewno
- **Czas życia** - ogień gaśnie w dym, dym znika, para wraca jako deszcz
- **Efekty wizualne** - każda cząsteczka ma własny odcień, ogień migocze i zmienia kolor, lawa się żarzy,
  dym i para płynnie zanikają
- **Pędzel** - regulowany promień (także kółkiem myszy), podgląd pędzla, rysowanie bez przerw
  przy szybkich ruchach, tryb zastępowania
- **Źródło u góry** - automatyczne sypanie/lanie wybranego materiału
- **Kontrola symulacji** - pauza, praca krokowa, prędkość x1-x8, limit FPS / VSync
- **Przykładowa scena** - gotowa scena pokazująca reakcje (płonący most nad lawą, wybuch gazu, kwas)
- **Zrzuty ekranu** do plików PNG
- **Zmiana rozmiaru świata i cząsteczek** w trakcie działania programu

---

## Spójność i Kompletność

### Wersja Od Początku Do Końca

Projekt jest **w pełni funkcjonalny i kompletny**:

1. **Inicjalizacja** - jedno okno SFML z panelem ImGui (przez ImGui-SFML)
2. **Pętla główna** - zdarzenia → pędzel → krok symulacji → rysowanie świata → panel UI
3. **Symulacja** - wszystkie materiały i reakcje działają na jednej planszy
4. **Interfejs użytkownika** - panel ImGui z paletą materiałów, ustawieniami pędzla, symulacji i świata
5. **Zakończenie** - zasoby zwalniane automatycznie (RAII, `std::unique_ptr`)

### Spójność Architektury

- **Każda klasa ma jedną odpowiedzialność** - `Simulation` liczy fizykę, `SimulationRenderer` rysuje,
  `App` obsługuje okno, wejście i panel
- **Dane zamiast warunków** - właściwości materiałów i reakcje są w tabelach, a nie w `if`-ach

---

## Wkład Własny

### 1. Materiały opisane danymi

Każdy materiał to jeden wiersz w tabeli [`kMaterials`](src/simulation/Material.h): kolor, stan skupienia
(ciało stałe / sypkie / ciecz / gaz), gęstość, rozpływanie się na boki, lepkość, czas życia
i w co zamienia się po jego upływie. Nowy materiał to zwykle jeden nowy wiersz.

### 2. Jedna reguła ruchu

Zamiast osobnych funkcji `canMoveToSand`, `canMoveToWater`, `canMoveToGas`... jest jedna reguła
[`canDisplace`](src/simulation/Simulation.cpp): cząsteczka może wejść w komórkę pustą albo w ciecz/gaz
o mniejszej gęstości (gazy: odwrotnie) i wtedy obie zamieniają się miejscami. Dzięki temu cząsteczki
nigdy się nie duplikują ani nie znikają.

### 3. Tabela reakcji

Wszystkie oddziaływania są w [`kReactions`](src/simulation/Reactions.h), np.:

```cpp
// a dotyka b  ->  a staje się aBecomes, b staje się bBecomes (z prawdopodobieństwem chance na krok)
{ParticleType::Lava, ParticleType::Water, ParticleType::Stone, ParticleType::Steam, 0.50f},
{ParticleType::Fire, ParticleType::Wood,  ParticleType::Fire,  ParticleType::Ember, 0.05f},
```

### 4. Aktualizacja w miejscu z "zegarem"

Jedna plansza zamiast dwóch buforów. Każda komórka pamięta, w którym kroku była ostatnio aktualizowana,
więc cząsteczka, która przesunęła się w nieodwiedzone jeszcze miejsce, nie zostanie przesunięta drugi raz.
Kierunek przechodzenia kolumn zmienia się co wiersz i co krok, więc żadna strona nie jest uprzywilejowana.

### 5. Szybki rendering

Cała plansza to jedna tekstura (jeden piksel na cząsteczkę) rozciągnięta na okno: jedno wysłanie tekstury
i jedno wywołanie rysowania na klatkę, niezależnie od liczby cząsteczek.

---

## Wymagania Techniczne

### Środowisko Kompilacji

- **Kompilator**: GCC 11+ (np. MinGW z CLion lub MSYS2 UCRT64), Clang lub MSVC
- **Standard**: C++20
- **System budowania**: CMake 3.28+
- **System operacyjny**: Windows / Linux / macOS

### Biblioteki (pobierane automatycznie przez CMake FetchContent)

- SFML 3.0.1 - okno, wejście, rendering
- Dear ImGui 1.91.9b - interfejs użytkownika
- ImGui-SFML 3.0 - połączenie ImGui z oknem SFML

---

## Instrukcja Obsługi

### Sterowanie

| Akcja                  | Przycisk               |
|------------------------|------------------------|
| Rysowanie              | Lewy przycisk myszy    |
| Ścieranie              | Prawy przycisk myszy   |
| Promień pędzla         | Kółko myszy            |
| Wybór materiału        | `1`-`9`, `0`           |
| Pauza / wznowienie     | `Spacja`               |
| Jeden krok symulacji   | `N`                    |
| Wyczyszczenie świata   | `R`                    |
| Źródło u góry          | `D`                    |
| Przykładowa scena      | `S`                    |
| Siatka                 | `G`                    |
| Zrzut ekranu (PNG)     | `F12`                  |

### Panel Sterowania

1. **Materiały** - paleta 12 materiałów (opis po najechaniu myszą)
2. **Pędzel** - promień, tryb zastępowania, źródło u góry z wyborem materiału
3. **Symulacja** - pauza, krok, czyszczenie, prędkość, VSync / limit FPS, siatka, przykładowa scena, zrzut ekranu
4. **Ustawienia świata** - rozmiar cząstki i wymiary świata (przycisk "Zastosuj")
5. **Statystyki** - FPS, czas kroku symulacji, liczba cząsteczek, materiał pod kursorem

---

## Architektura i Struktura Kodu

### Struktura Katalogów

```
src/
├── main.cpp                    # Punkt wejścia
├── App.h/App.cpp               # Okno, pętla główna, pędzel, panel ImGui
├── settings/
│   └── Settings.h              # Rozmiar świata i cząsteczek
├── simulation/
│   ├── Material.h              # Typy cząsteczek i tabela ich właściwości
│   ├── Reactions.h             # Tabela reakcji między materiałami
│   ├── Simulation.h/cpp        # Silnik symulacji (ruch, reakcje, czas życia)
│   ├── Scenes.h/cpp            # Przykładowa scena
│   └── Random.h                # Szybki generator liczb losowych (xorshift)
└── UI/
    ├── ParticleColors.h/cpp    # Kolory i efekty wizualne cząsteczek
    └── SimulationRenderer.h/cpp# Tekstura świata, siatka, zrzuty ekranu
```

Część `simulation/` i `UI/ParticleColors` nie zależy od SFML, więc można ją testować bez okna.

---

## Biblioteki Niestandardowe

### 1. SFML (Simple Fast Multimedia Library) - 3.0.1

**Cel**: okno, obsługa zdarzeń, rendering 2D

- `sf::RenderWindow` - okno aplikacji
- `sf::Texture`, `sf::VertexArray` - świat rysowany jako jedna tekstura
- `sf::Image` - zapis zrzutów ekranu do PNG

**Implementacja**: [src/App.cpp](src/App.cpp), [src/UI/SimulationRenderer.cpp](src/UI/SimulationRenderer.cpp)

---

### 2. Dear ImGui

**Cel**: panel sterowania

- Kolorowa paleta materiałów z podpowiedziami
- Slidery, przyciski, listy rozwijane, tabela skrótów
- Własny styl i systemowa czcionka z polskimi znakami

**Implementacja**: [src/App.cpp](src/App.cpp) - `App::drawUi()`

---

### 3. ImGui-SFML

**Cel**: rysowanie ImGui bezpośrednio w oknie SFML

Wcześniej projekt używał dwóch okien (GLFW dla ImGui i SFML dla symulacji) i ręcznie przełączał
konteksty OpenGL. ImGui-SFML pozwala mieć jedno okno i jedną pętlę główną.

**Implementacja**: [src/App.cpp](src/App.cpp) - `ImGui::SFML::Init/Update/Render`

---

## Użycie AI

### Gdzie i Jak Było Używane AI

#### 1. Losowa kolejność kolumn (wersja pierwotna)

- **Problem**: cząsteczki miały tendencję kierunkową (preferowały prawo)
- **Rozwiązanie AI**: `std::shuffle()` kolejności kolumn
- **Obecnie**: zastąpione naprzemiennym kierunkiem przechodzenia wierszy (tańsze, ten sam efekt)

#### 2. System budowania CMake

- **Gdzie**: [CMakeLists.txt](CMakeLists.txt)
- **Problem**: integracja wielu bibliotek z FetchContent
- **Rozwiązanie AI**: konfiguracja `FetchContent` i `target_link_libraries`

#### 3. Przegląd kodu i przebudowa silnika

- **Narzędzie**: Claude (Claude Code)
- **Przegląd** wskazał m.in.: wyciek pamięci (`unique_ptr::release()` zamiast `reset()`), odczyt poza tablicą
  po ponownym otwarciu symulacji (statyczny wektor w `App::runFrame`), duplikowanie wody pod pędzlem
  i znikanie cząsteczek nadpisywanych przez ogień
- **Przyczyna większości błędów**: dwa bufory planszy czytane niespójnie (część reguł czytała stary bufor,
  część nowy), przez co wynik zależał od kolejności `if`-ów
- **Zmiany**: jedna plansza z zamianą miejsc i "zegarem" komórek, tabela materiałów, tabela reakcji,
  przejście z GLFW + SFML na jedno okno ImGui-SFML, rendering przez teksturę,
  nowe materiały (kamień, olej, lawa, kwas, żar, dym, para), efekty wizualne, przykładowa scena, zrzuty ekranu

- **Narzędzia**: Claude Sonnet 4.6, Claude Opus 5.5, Chat GPT-5.5

---

## Instrukcja Instalacji

### Przedwarunki

- **Kompilator C++20**: np. `g++ --version` >= 11
- **CMake**: `cmake --version` >= 3.28
- **Git**: do pobrania zależności

### Krok 1: Przygotowanie MSYS2 (Windows, jeśli nie używasz CLion)

```bash
# W terminalu MSYS2:
pacman -S mingw-w64-ucrt64-cmake
pacman -S mingw-w64-ucrt64-gcc
pacman -S mingw-w64-ucrt64-ninja
```

### Krok 2: Klonowanie Projektu

```bash
git clone <REPOSITORY_URL>
cd Particle_Sandbox
```

### Krok 3: Budowanie

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Domyślnie budowana jest wersja Release: symulacja bez optymalizacji działa kilka razy wolniej.

### Krok 4: Uruchomienie

```bash
./build/bin/main        # Linux/Mac
./build/bin/main.exe    # Windows
```

### Rozwiązywanie Problemów

- **Błąd CMake**: upewnij się, że kompilator jest w PATH
- **Pierwsza konfiguracja trwa długo**: CMake pobiera SFML, ImGui i ImGui-SFML

---

## Jakość Kodu

### 1. Konwencja Nazewnictwa

```cpp
// Pola klas - podkreślnik na końcu
cells_, clock_, brushRadius_

// Funkcje - camelCase
step(), tryMove(), canDisplace(), paintStroke()

// Stałe - prefiks k
kMaterials, kReactions, kMaxBrushRadius

// Enumy - PascalCase
ParticleType::Sand, State::Liquid
```

### 2. Wcięcia i Formatowanie

Spójne 4 spacje, brak tabów.

### 3. Komentarze

Komentarze tłumaczą *dlaczego*, a nie *co*:

```cpp
// Alternate the column direction every row and every step: no side is preferred.
// The displaced particle has had its turn too.
// Loose materials are sprayed rather than stamped: it looks natural and pours while held.
```

### 4. Brak powtórzeń

- Ruch zależy od stanu skupienia (`movePowder`, `moveLiquid`, `moveGas`), a nie od typu cząsteczki
- Każde przesunięcie przechodzi przez jedną funkcję `tryMove`, a każda decyzja "kto kogo wypycha"
  przez jedną funkcję `canDisplace`
- Reakcje to dane w tabeli, a nie kod rozrzucony po funkcjach `update*`

### 5. Bezpieczeństwo pamięci

- `std::unique_ptr` dla symulacji i renderera, `std::vector` dla planszy
- Brak `new`/`delete` i surowych wskaźników posiadających zasoby
- Brak globalnego stanu (wcześniej `Utils` trzymał statyczną kopię ustawień)

### 6. Wydajność

- Brak alokacji pamięci w pętli symulacji
- Szybki generator xorshift zamiast `std::uniform_*_distribution`
- Siatka budowana raz, a nie co klatkę
- Domyślny świat 320×240: krok symulacji ok. 1 ms, kolorowanie ok. 0.35 ms

---

## Raport Podsumowujący

### Spełnienie Wymagań

| Wymóg                      | Notatka                                                                |
|----------------------------|------------------------------------------------------------------------|
| Spójność i kompletność     | Wersja od początku do końca, w pełni funkcjonalna                      |
| Wkład własny               | 12 materiałów, tabela reakcji, fizyka gęstości, efekty, scena demo     |
| Biblioteki niestandardowe  | SFML, Dear ImGui, ImGui-SFML                                           |
| Jakość kodu                | Wcięcia, nazewnictwo, komentarze, moduły, brak powtórzeń               |
| Repozytorium Git           | Dostępne w Git                                                         |
| Użycie AI                  | Udokumentowane powyżej                                                 |

---

## Licencja

Projekt wykorzystuje biblioteki open-source na licencji:

- SFML: zlib/libpng License
- Dear ImGui: MIT License
- ImGui-SFML: MIT License

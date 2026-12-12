# Football Tournament & Data Structures Engine (CF216)

An interactive **C++17** and **SFML 2.6.2** visual simulation engine demonstrating custom Data Structures, Heap Memory Management, Searching, and Sorting algorithms applied to a live football tournament management system.

## Course & Team Information
- **University:** Innovation University (جامعة الابتكار)
- **Course:** Data Structures (CF216)
- **Project Title:** Football Tournament & Data Structures Engine

### Team Members & University IDs
| # | Student Name | University ID |
| :-: | :--- | :---: |
| 1 | Abdelrahman Mohamed Hussein Ahmed Elwan | `25030550` |
| 2 | Omar Rabia | `25030328` |
| 3 | Marwan Ahmed | `25030501` |
| 4 | Amr Ayman | `25030473` |
| 5 | Mohamed Ahmed | `25030014` |

---

## Project Architecture (5-File Modular Design)
1. **`Models.h`** — Domain structs (`Team`, `Player`, `MatchEvent`), `Position` enum, 4-byte memory-sharing `union RoleStat`, and step-recording telemetry structs (`AnimStep`, `AlgoStats`).
2. **`ArrayDS.h`** — Custom templated `DynamicArray<T>` built from scratch with the **Rule of Three**, geometric capacity doubling (`enlarge`), `append`, `insert`, `erase` ($O(n)$), `eraseUnordered` ($O(1)$), `reverse`, `merge`, **4 Searching algorithms** (`Linear`, `Iterative Binary`, `Recursive Binary`, `First Occurrence`), and **5 Sorting algorithms** (`Bubble`, `Selection`, `Insertion`, `Merge`, `Quick Sort Lomuto`).
3. **`LinkedDS.h`** — Custom pointer-based Linked Lists:
   - `SinglyEventList`: Live match timeline with $O(1)$ `tail` insertion (`pushBack`) and $O(1)$ head removal (`deleteFirst`).
   - `DoublyRoundList`: Bidirectional matchday round browser (`movePrev` / `moveNext`).
   - `CircularFixtureList`: Round-robin fixture rotation wheel (`rotateNext`).
4. **`SfmlUI.h`** — 60 FPS SFML graphical renderer featuring smooth linear-interpolation (`Lerp`) card animations, color-coded algorithm state badges (`COMPARE`, `SWAP`, `SHIFT`, `MID / PIVOT`, `FOUND!`), interactive input box, and a real-time **Complexity & Memory HUD**.
5. **`main.cpp`** — Application entry point, dataset seeding, SFML window event loop, and UI button controller.

---

## How to Build & Run (Visual Studio 2022 + SFML 2.6.2)

### Prerequisites
- Windows OS (64-bit) with **Visual Studio 2022** (*Desktop development with C++* workload).
- **SFML 2.6.2 (Visual C++ 17 (2022) - 64-bit)** extracted to `C:\SFML-2.6.2`.

### Setup & Execution Steps
1. Open Visual Studio 2022 and create a new **Empty Project (C++)**, setting the active platform to **`x64`**.
2. Add `Models.h`, `ArrayDS.h`, `LinkedDS.h`, and `SfmlUI.h` under **Header Files**, and `main.cpp` under **Source Files**.
3. Open **Project Properties** (`Alt + Enter`) with **Configuration: `All Configurations`** and **Platform: `x64`**:
   - **C/C++ → General → Additional Include Directories:** Add `C:\SFML-2.6.2\include`
   - **C/C++ → Language → C++ Language Standard:** Select `ISO C++17 Standard (/std:c++17)`
   - **Linker → General → Additional Library Directories:** Add `C:\SFML-2.6.2\lib`
4. Switch **Configuration** to **`Debug`** (`x64`):
   - **Linker → Input → Additional Dependencies:** Add:
     ```text
     sfml-graphics-d.lib;sfml-window-d.lib;sfml-system-d.lib;
     ```
5. Build the solution (`Ctrl + Shift + B`), copy all `.dll` files from `C:\SFML-2.6.2\bin` into your project's `x64\Debug` folder, and run with **`Ctrl + F5`**.

# Game AI in C++: QUBIC and Connect Four

Two small games with a computer opponent based on **minimax search with alpha-beta pruning**, written in C++
as coursework at the Faculty of Science (PMF), University of Zagreb, in the 2022/23 academic year.

| Folder | Game | Course | Interface |
|---|---|---|---|
| [`qubic/`](qubic) | QUBIC, 4×4×4 tic-tac-toe | Artificial Intelligence (December 2022) | console + Jupyter notebook write-up |
| [`connect-four/`](connect-four) | Connect Four | Object-Oriented Programming (June 2023) | SFML window |

Identifiers, comments and the notebook text are in Croatian (e.g. *ploča* = board, *potez* = move,
*igrač* = player, *dubina* = depth).

---

## QUBIC (4×4×4 tic-tac-toe)

<!-- TODO: screenshot of a console game -->

Two players, **x** and **o**, take turns on a 4×4×4 board; whoever first gets four in a line (row, column,
pillar, plane diagonal or space diagonal, 76 lines in total) wins. If the board fills up, it is a draw.

### Features

- **Player vs computer**: choose to play as `x` or `o` (`o` always moves first).
- **Computer vs computer**: the program plays against itself and prints every position, which makes it
  easy to watch the search at work (used for testing and for the measurements below).
- Minimax search with **alpha-beta pruning**, limited to **6 plies**; positions at the horizon score 0.
  Since scores are only −1 / 0 / 1, the search also stops as soon as it finds a forced win.
- When the computer sees a forced win it re-runs the search with shorter horizons to play the
  **quickest** win; when it sees a forced loss it looks for the move that **delays** the loss the longest
  (the notebook calls this the *krvoločna modifikacija*).
- The board is printed as four 4×4 tables; the last move is shown in upper case (`X` / `O`).

### Usage

Start the program and choose `1` (play against the computer) or `2` (watch computer vs computer).
A move is entered as three numbers `a b c`, each `0`–`3`, e.g. `1 2 3`: `a` is the row, `b` the column inside
a table and `c` which of the four tables.

### Alpha-beta vs plain minimax

The notebook compares the number of nodes (calls of the recursive search) needed by plain minimax and by
minimax with alpha-beta pruning, using two identical computer-vs-computer games (the search is deterministic,
and pruning does not change the chosen moves):

| Moves already played | Plain minimax | With alpha-beta | Ratio |
|---:|---:|---:|---:|
| 0 | 930 444 545 | 253 953 | ≈ 3 664× |
| 1 | 857 999 836 | 242 110 | ≈ 3 544× |
| 2 | 790 139 285 | 263 417 | ≈ 3 264× |
| 3 | 726 641 822 | 234 904 | ≈ 3 093× |
| 4 | 667 293 601 | 253 569 | ≈ 2 632× |
| 5 | 611 536 760 | 241 056 | ≈ 2 537× |
| 6 | 559 553 677 | 243 475 | ≈ 2 298× |
| 7 | 511 161 794 | 224 701 | ≈ 2 274× |
| 8 | 466 161 129 | 224 062 | ≈ 2 081× |

On the empty board pruning cuts the work by a factor of about 3 600. The notebook also discusses further
improvements (move ordering / randomness, a heuristic evaluation function, playing immediate wins and blocks).

### Building

```sh
cd qubic
cmake -S . -B build
cmake --build build
./build/qubic
```

or directly: `g++ -std=c++17 -O2 krizic-kruzic.cpp -o qubic`. Only `krizic-kruzic.cpp` is compiled; it
`#include`s the other `.cpp` files.

### Code overview

| File | Contents |
|---|---|
| `qubic(krizic_kruzic).ipynb` | The write-up (Google Colab notebook): rules, minimax, alpha-beta, measurements, references. Its `%%writefile` cells produce the `.cpp` files below. |
| `tablica.cpp` | Board (`char tablica[4][4][4]`), initialisation, printing, full-board check |
| `pretrazivanje.cpp` | Win detection along rows, columns, pillars and diagonals |
| `rekurzija.cpp` | `krizic_kruzic()`: minimax with alpha-beta pruning, depth limit `D = 6` |
| `nacin_igre.cpp` | Game modes: `kompVsKomp()` and `igracVsKomp()` |
| `krizic-kruzic.cpp` | `main()` with the menu |

An earlier single-file draft of the program is in the git history (first commit).

### Known issues

- Typing something that is not a number (or closing the input) where a number is expected makes the
  program loop forever.

---

## Connect Four (SFML)

<!-- TODO: screenshot of the start screen and of a finished game -->

Classic Connect Four on a 7×6 board, drawn with [SFML 2.5](https://www.sfml-dev.org/).

### Features

- Start screen with two modes: **Player vs Player** and **Player vs Computer**.
- The computer (yellow) uses minimax with **alpha-beta pruning** to a depth of **10 plies**; red always
  starts.
- Win detection in all four directions after every move; *RED WINS* / *ZUTI WINS* (yellow wins) / *DRAW*
  end screens.
- F5 toggles fullscreen.

### Controls

| Input | Action |
|---|---|
| Mouse click | Choose a mode on the start screen |
| Left / Right arrow | Move the token above the board |
| Enter | Drop the token |
| F5 | Toggle fullscreen |

There is no restart; close the window to quit.

### Fonts (not included)

The game loads two fonts from its working directory. They are **not included** in this repository because
of their licences:

- `INVASION2000.TTF` (*Invasion2000* by Jakob Fischer, pizzadude.dk). The font file states that it may not
  be distributed without the author's permission. Used on the start screen.
- `gomarice_game_music_love.ttf` (*Game Music Love* by Gomarice). Used on the end screen.

Download them from their authors and put them in `connect-four/` before building; CMake copies them next to
the executable. Without them the game still works, but the text is not drawn.

### Building

Requires CMake ≥ 3.16, a C++17 compiler and SFML 2.5.

```sh
cd connect-four
cmake -S . -B build
cmake --build build
cd build && ./connect-four
```

On Windows, point CMake at your SFML install, e.g. `cmake -S . -B build -DSFML_DIR=C:/SFML-2.5.1/lib/cmake/SFML`,
and copy the SFML DLLs next to the executable.

### Code overview

All the code is in headers included by `Source.cpp`.

| File | Contents |
|---|---|
| `Source.cpp` | `main()` and the game loop |
| `Igra.h` | `Igra` (game): current phase (start screen / mode), dispatches update and render |
| `Prozor.h` | `Prozor` (window): SFML window, input handling, drawing of the menu, board and end screens |
| `Ploca.h` | `Ploca` (board): moves, win detection, and the alpha-beta search `najbolji_potez()` |
| `Polje.h` | Unused early draft of a board-cell class (not included anywhere, does not compile on its own) |

### Known issues

- If the very last free cell completes four in a row, the game reports a draw instead of a win
  (the full-board check runs before the win check).

---

## References

From the QUBIC notebook:

- Carl Felstiner, *Alpha-Beta Pruning*, 2019, https://www.whitman.edu/documents/Academics/Mathematics/2019/Felstiner-Guichard.pdf
- Saša Singer, *Igranje igara*, 2014, http://degiorgi.math.hr/~singer/ui/ui_1415/ch_05.pdf
- A. Bulj, J. Grgurić, S. Horvat, I. Šain Glibić, *Oblikovanje algoritama – Backtracking*, 2021,
  https://web.math.pmf.unizg.hr/nastava/spa/files/vjezbe/SPA-vjezbe14.pdf
- Bojana Dalbelo Bašić, Jan Šnajder, *Umjetna inteligencija – 4. Igranje igara*, 2013,
  http://degiorgi.math.hr/~singer/ui/ui_1415/UI-4-IgranjeIgara.pdf

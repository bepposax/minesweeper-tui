# Minesweeper-TUI

Minesweeper-TUI is a terminal-based [Minesweeper](https://en.wikipedia.org/wiki/Minesweeper_(video_game) "Minesweeper (video game) - Wikipedia") in C with ncurses, mouse support and move replay.

<img src="https://github.com/user-attachments/assets/06e40d84-5147-4fb6-85cf-143da5470c36" alt="menu" style="max-height:333; width:auto;">&emsp;
<img src="https://github.com/user-attachments/assets/c2f42ab5-c1b6-4b62-841c-4c2751e78a5c" alt="game" style="max-height:333; width:auto;">

## Instructions

### Running
1. Clone the repository
    ```bash
    git clone https://github.com/bepposax/minesweeper-tui && cd minesweeper-tui
    ```
    Or [download the executable](https://github.com/bepposax/minesweeper-tui/releases/)
2. Run the executable
    ```bash
    ./minesweeper
    ```
> [!NOTE]
> <details><summary>Doesn't run?</summary>
> The prebuilt executable may not work on all distros due to different or missing library versions:
>
> ```console
> $ ldd minesweeper
>       linux-vdso.so.1 (0x00007a6cbe1a1000)
>       libncursesw.so.6 => /lib/x86_64-linux-gnu/libncursesw.so.6 (0x00007a6cbe153000)
>       libtinfo.so.6 => /lib/x86_64-linux-gnu/libtinfo.so.6 (0x00007a6cbe11d000)
>       libc.so.6 => /lib/x86_64-linux-gnu/libc.so.6 (0x00007a6cbdf29000)
>       /lib64/ld-linux-x86-64.so.2 (0x00007a6cbe1a3000)
> ```
> 
> If it doesn't, recompile it with:
>
> ```bash
> make clean && make
> ```
>
> See [Compiling ↴](#compiling)
> </details>

### Compiling

1. Clone the repository
2. Make sure you have the necessary requirements installed on your system:
   - [Make](https://www.gnu.org/software/make/ "Make - GNU Project - Free Software Foundation") tool - `make`
   - [GCC](https://gcc.gnu.org/ "GCC, the GNU Compiler Collection - GNU Project") compiler - `gcc`
   - [NCURSES](https://invisible-island.net/ncurses/ "NCURSES - New Curses") library - `libncurses-dev`
  * Automate the installation with 
    ```bash
    ./install.sh
    ```
    (works with *apt* / *dnf* / *pacman* / *zypper* / *apk* / *xbps* package managers)
3. Usage (make commands):
   - `make`: Compiles the source code files and generates the executable file.
   - `make run`: Runs the program.
   - `make clean`: Deletes the executable file.
   - `make test`: Compiles and runs the program in testing mode.

### Optional

* Save the alias `mines` with
  ``` bash
  ./alias.sh
  ```
  and run it as a command from any folder

## Gameplay

![demo](https://github.com/user-attachments/assets/89b0d376-1262-429e-92b2-3e20afd2ac28)
- The board is a grid of cells, some containing mines.
- Numbers indicate how many mines are adjacent to that cell.
- Flag suspected mines to track them and avoid accidental clicks.
- Left-click on a numbered cell to quickly uncover surrounding cells if all adjacent mines are flagged.
- Uncover all empty cells to win. Hitting a mine ends the game.

## Features

* **Full Mouse Control**: left to play, right to flag, middle to mark
* **Four Difficulties**: Beginner, Intermediate, Expert, Custom

  <img src="https://github.com/user-attachments/assets/0540ec68-9993-46bf-b3bf-403b8d22a09c" alt="custom-game" style="max-height:500; width:auto;" />

  A full screen Custom game *[height: 100%, width: 100%, mines: 10%]*
* **Safe First Click**: the first move can never be a mine
* **Chording**: left-click a number cell to clear around it
* **Move History**: replay a finished game step by step with arrow keys
* **Adaptive UI**: responsive to window resizes in real time

## Controls

<table>
  <tr>
    <th rowspan="2">🖱️ <kbd>Left</kbd></th>
      <td>uncover an undiscovered cell ( <b>■</b> )</td>
      <tr>
        <td>clear around a numbered cell ( <b>2</b> ) if all its adjacent mines are flagged</td>
      </tr>
  </tr>
  <tr>
    <th>🖱️ <kbd>Right</kbd></th>
    <td>flag ( <b>⚑</b> ) an undiscovered cell as a mine spot</td>
  </tr>
  <tr>
    <th>🖱️ <kbd>Middle</kbd></th>
    <td>mark ( <b>?</b> ) an undiscovered cell as a possible mine spot</td>
  </tr>
  <tr>
    <th><kbd>H</kbd></th>
    <td>look at the history of the last played game</td>
  </tr>
  <tr>
    <th><kbd>R</kbd></th>
    <td>restart the current game</td>
  </tr>
  <tr>
    <th><kbd>N</kbd></th>
    <td>start a new game</td>
  </tr>
  <tr>
    <th><kbd>Q</kbd></th>
    <td>quit the game / exit the program</td>
  </tr>
</table>

## Notes

- *Requires a POSIX system (Linux, macOS, BSD, WSL). Tested on Linux, macOS and WSL.*  
- *To ensure proper rendering of the game board, it's recommended to use a monospace font that supports the Unicode symbols used by the game.*

Feel free to modify the code and customize the game according to your preferences.

---

<a href="https://polyformproject.org/licenses/noncommercial/1.0.0"><img src="https://polyformproject.org/noncommercial.png" alt="PolyForm Noncommercial License 1.0.0" height="60"></a>  
© 2023-2026 Ivano Izzo  
This work is licensed under the [PolyForm Noncommercial License 1.0.0](https://polyformproject.org/licenses/noncommercial/1.0.0).  
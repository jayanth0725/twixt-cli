# Twixt CLI

A terminal-based C implementation of the two-player board game **Twixt**, played on a 24×24 grid.

## How Twixt Works

- **Goal:** Connect your two opposite borders with an unbroken chain of linked pins.
  - **Red** moves first and connects the **top row (`0`)** to the **bottom row (`23`)**.
  - **Blue** moves second and connects the **left column (`A`)** to the **right column (`X`)**.
- **Placement:** On each turn, a player places one pin on an empty intersection.
  - The four corner spaces (`A0`, `X0`, `A23`, `X23`) are off-limits.
  - Only Red may play in rows `0` and `23`; only Blue may play in columns `A` and `X`.
- **Auto-Linking:** Whenever a newly placed pin is a chess knight's move away (2 spaces in one axis, 1 in the other) from another pin of the same color, a link is automatically formed—provided no existing link crosses its path.
- **Winning:** The game ends as soon as either player completes a continuous path of links between their two borders.

## Board Preview

Connected pins are marked `R` (Red) and `B` (Blue), unlinked pins are colored `*`, and empty spaces are uncolored `*`:

```text
    A     B  C  D  E  F  G  H  I  J  K  L  M  N  O  P  Q  R  S  T  U  V  W     X  

0         *  *  *  *  *  R  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  
        ____________________________________________________________________
1   *  |  *  *  *  R  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  |  *  
2   *  |  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  |  *  
3   *  |  *  *  *  *  R  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  |  *  
...
9   *  |  *  *  *  *  B  R  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  |  *  
10  *  |  *  B  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  |  *  
11  B  |  *  *  *  B  *  *  R  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  |  *  
...
21  *  |  *  *  *  *  *  *  *  *  *  R  B  *  *  *  *  *  *  *  *  *  *  *  |  *  
22  *  |  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  |  *  
        ____________________________________________________________________
23        *  *  *  *  *  *  *  *  *  *  R  *  *  *  *  *  *  *  *  *  *  *  

Player Red wins! Game over
```

> **Note:** A dark terminal theme is recommended so the ANSI red and blue pin colors are easy to read.

## Build & Run

Requires `gcc` and `make`:

```bash
make          # Compile the twixt binary
./twixt       # Start a game
make test     # Run automated game fixtures
make clean    # Remove object files, dependency files, and binary
```

## Controls

- **Place a pin:** Enter `<Letter><Number>` (case-insensitive column `A`–`X` and row `0`–`23`), e.g. `B1`, `b1`, or `G15`.
- **Inline commands** (entered at the turn prompt, case-insensitive):
  - `links` — List all active links for Red and Blue
  - `board` — Reprint the board
  - `help` / `?` — Show available commands
  - `resign` — Resign the current game (declares the opponent winner)
  - `quit` / `exit` — Exit immediately without declaring a winner

## Project Structure

- `main.c` — Game loop, turn handling, and win/resign prompts
- `board.c` / `board.h` — Board rendering and coordinate validation
- `connections.c` / `connections.h` — Knight's-move auto-linking and crossing-link checks
- `wincheck.c` / `wincheck.h` — Border pre-check and DFS win-path detection
- `tests/` — Stdin game fixtures (`tests/fixtures/*.in`) and test runner (`tests/run_tests.sh`)

## License

[MIT](LICENSE)

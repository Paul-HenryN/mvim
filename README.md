# mvim

A minimal Vim-like text editor built in C using ncurses. Created as a learning project.

## Build

```bash
make
```

## Usage

```bash
./mvim              # Start with empty buffer
./mvim filename.txt # Open a file
```

## Controls

| Mode   | Key       | Action                |
|--------|-----------|----------------------|
| NORMAL | `i`       | Enter INSERT mode    |
| NORMAL | `:`       | Enter COMMAND mode   |
| NORMAL | Arrows    | Move cursor          |
| INSERT | Text      | Type characters      |
| INSERT | Enter     | New line             |
| INSERT | Backspace | Delete character     |
| INSERT | Esc       | Return to NORMAL     |

## Commands

| Command      | Action                    |
|--------------|---------------------------|
| `:w`         | Save file                 |
| `:w filename`| Save as filename          |
| `:q`         | Quit                      |

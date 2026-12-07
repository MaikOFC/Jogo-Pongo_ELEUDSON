# Jogo-Pongo_ELEUDSON - Pong TUI

Jogo Pong em modo texto (TUI), desenvolvido em C99 com `bibtela` e `ncursesw`.

## Linux/WSL

Instale as dependencias:

```bash
sudo apt update
sudo apt install build-essential libncursesw5-dev
```

Compile e execute:

```bash
make
./pong
```

## Windows/MSYS2

Instale MSYS2 e os pacotes:

```bash
pacman -S --needed mingw-w64-x86_64-gcc mingw-w64-x86_64-ncurses make
```

Compile no terminal `MSYS2 MinGW 64-bit`:

```bash
make
./run-pong.sh
```

## Controles

- Jogador 1: `W` sobe, `S` desce
- Jogador 2: setas direcionais ou `I` sobe, `K` desce
- `ESC`: sair

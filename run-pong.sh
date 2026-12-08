#!/usr/bin/env bash

#!/usr/bin/env bash
# A linha acima pede ao sistema que execute este script com Bash.

# Acrescenta ao PATH os locais comuns do MinGW/MSYS para encontrar
# executáveis de compilação e bibliotecas no ambiente Windows.
export PATH=/mingw64/bin:/usr/bin:$PATH

# Define o tipo de terminal esperado pelo ncurses para habilitar cores
# e sequências de controle compatíveis com um terminal xterm.
export TERM=xterm-256color

# Muda para a pasta onde este script está localizado, independentemente
# da pasta de onde o usuário chamou o script.
cd "$(dirname "$0")"

# Substitui o processo do script pelo executável do jogo. "exec" também
# encaminha corretamente o encerramento e o código de saída do programa.
exec ./pong.exe

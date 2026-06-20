# EntregaGB_ProgramacaoGrafica

## Integrantes

- Gustavo Bender Dietrich
- Eduarda da Silva Cardoso
- Thais Martins Oliveira

## Tema do jogo

O protótipo se chama **Noite no Onsen**. O visual foi construído com assets simples e autorais, inspirados em elementos de uma fantasia japonesa com casa de banho, ponte vermelha, rio, lanternas e atmosfera noturna. Não foram usados personagens, imagens ou sprites originais de filmes/animes.

## Objetivo da atividade

Implementar um protótipo de jogo simples com **tilemap isométrico diamond**, mapa carregado por arquivo de configuração, personagem animado, movimentação em 8 direções, tiles caminháveis e não caminháveis, coleta de itens, perigo de lava, troca de tile e condição de vitória.

## Controles

- `W` ou seta para cima: norte
- `S` ou seta para baixo: sul
- `A` ou seta para esquerda: oeste
- `D` ou seta para direita: leste
- Duas teclas ao mesmo tempo fazem as diagonais: NE, NO, SE e SO
- `ESC`: fechar o jogo

## Como vencer

1. Colete todos os **selos dourados**.
2. Evite água e lava.
3. Depois de coletar todos os selos, chegue no tile final da ponte/portão.

A água não é caminhável. A lava é perigosa: se o personagem pisar nela, o jogo termina.

## Como o mapa está configurado

O arquivo principal do mapa é:

```txt
maps/map.txt
```

Formato usado:

```txt
resources/tilesetIso.png 7 64 32
15 15
TILES
... matriz 15x15 com ids dos tiles ...
WALKABLE
... matriz 15x15 com 1 para caminhável e 0 para bloqueado ...
OBJECTS 10
PLAYER col row
COIN col row
LAVA col row
EXIT col row
```

IDs dos tiles:

| ID | Tile | Função |
|---:|------|--------|
| 0 | Pedra/chão | caminhável |
| 1 | Grama/musgo | caminhável |
| 2 | Água | não caminhável |
| 3 | Ponte vermelha | caminhável |
| 4 | Lava/banho quente perigoso | caminhável, mas causa game over |
| 5 | Tile visitado | aparece quando o personagem pisa no tile |
| 6 | Saída/portão | objetivo final |

As posições dos objetos ficam no próprio `map.txt`, atendendo ao requisito de colocar a lógica de posicionamento no arquivo de configuração.

## Estrutura do projeto

```txt
EntregaGB_ProgramacaoGrafica/
├── main.cpp
├── TileMap.h
├── TilemapView.h
├── DiamondView.h
├── GameObject.h
├── gl_utils.cpp
├── gl_utils.h
├── stb_image.cpp
├── stb_image.h
├── maps/
│   └── map.txt
├── resources/
│   ├── tilesetIso.png
│   ├── player.png
│   ├── objects.png
│   ├── gameOver.png
│   └── win.png
├── shaders/
│   ├── vertex_shader.glsl
│   └── fragment_shader.glsl
├── docs/
│   └── Roteiro_Apresentacao_Programacao_Grafica.docx
├── run_msys2.bat
└── compile_ucrt64.sh
```

## Como rodar no MSYS2 UCRT64

### 1. Coloque a pasta no caminho pedido

A pasta principal deve ficar em:

```txt
C:\Unisinos\EntregaGB_ProgramacaoGrafica
```

### 2. Abra o terminal correto

Abra o **MSYS2 UCRT64**. Não use o terminal MSYS normal.

### 3. Instale as dependências, se ainda não tiver

No terminal UCRT64:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-glew mingw-w64-ucrt-x86_64-glfw
```

### 4. Compile e rode

Opção A, usando o script:

```bash
cd /c/Unisinos/EntregaGB_ProgramacaoGrafica
./compile_ucrt64.sh
```

Opção B, comando manual:

```bash
cd /c/Unisinos/EntregaGB_ProgramacaoGrafica
g++ main.cpp gl_utils.cpp stb_image.cpp -I. -IC:/msys64/ucrt64/include -LC:/msys64/ucrt64/lib -lglew32 -lglfw3 -lopengl32 -lgdi32 -o EntregaGB_ProgramacaoGrafica.exe
./EntregaGB_ProgramacaoGrafica.exe
```

Opção C, pelo Windows Explorer:

```txt
run_msys2.bat
```

Esse `.bat` só funciona se o MSYS2 estiver instalado em `C:\msys64`.

## Principais decisões de implementação

- O projeto manteve a estrutura dos exemplos das aulas: `main.cpp`, `TileMap.h`, `TilemapView.h`, `DiamondView.h`, `GameObject.h`, `gl_utils` e `stb_image`.
- O mapa é desenhado tile a tile usando uma única geometria base de losango e translação via uniforms `tx` e `ty`.
- O tileset é uma textura única com 7 tiles. O código calcula `u` e `v` com base no id do tile.
- O personagem usa spritesheet com 8 direções e 3 frames de animação.
- A movimentação usa a lógica de `tileWalking`, ou seja, o personagem se move entre posições da matriz, não por pixel livre.
- A matriz `WALKABLE` define a lógica de caminhabilidade diretamente no arquivo de configuração.
- A lista `OBJECTS` define posição do jogador, moedas/selos, lava e saída no arquivo de configuração.
- Ao pisar em tiles comuns, o tile vira o ID 5, mostrando o mecanismo de troca de tile.


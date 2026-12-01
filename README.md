# Braço Robótico

Este projeto é o firmware de um braço robótico de 4 servos que resolve a **Torre de Hanói** com 2 discos. O braço é controlado e calibrado pelo **Serial Monitor**, e a calibração fica gravada na EEPROM do Arduino.

## Modulos

A aplicação é separada em modulos de **funcionamento** para melhor entendimento do projeto.

- **Movement**: Movimentação das juntas, parada de emergência e a sequência da Torre de Hanói.
- **Config**: Configurações ajustáveis, gravação na EEPROM e captura de posições.
- **Menu**: Leitura do Serial, interpretação dos comandos e ajuda.

## Ferramentas

- **Git**: Para versionamento.
- **PlatformIO**: Para compilar, gravar a placa e abrir o monitor serial.
- **VSCode**: Como IDE, mas pode se utilizar qualquer uma.
- **Clang Format**: Utilizado para formatar o codigo (Arquivo de configuração: `.clang-format`).

## Stack

| **Componente**       |               **Tecnologias** |
| :------------------- | ----------------------------: |
| **Placa**            |  Arduino Nano (ATmega328)     |
| **Servos**           |                     4x SG92R  |
| **Linguagem**        |                 C++17 (gnu++) |
| **Framework**        |                       Arduino |
| **Bibliotecas**      |                Servo e EEPROM |
| **Sistema de Build** |                    PlatformIO |

## Hardware

A placa é de fabricação própria. Esta é a pinagem de fábrica:

| **Pino** | **Junta**  |            **Função** |
| :------- | :--------- | --------------------: |
| `D4`     | `base`     |   Gira entre as torres |
| `D5`     | `ombro`    |  Sobe e desce o braço |
| `D6`     | `cotovelo` |      Estende e recolhe |
| `D7`     | `garra`    |           Abre e fecha |

- Alimente os servos com uma fonte externa de **5 V**, **não** pelo pino 5V do Nano.
- Ligue o GND da fonte ao GND do Nano.
- Quatro servos SG92R podem passar de 1 A em pico.

## Arquitetura

Os cabeçalhos ficam em `inc/` e os fontes em `src/`, com a mesma estrutura de pastas. Os namespaces seguem as pastas (`core::movement`, `app::menu`) e todos os nomes usam `snake_case`.

```
braco-robotico/
├── inc/ e src/
│   ├── main.cpp            # cria os objetos e roda o programa (só em src/)
│   ├── core/               # hardware e memória
│   │   ├── movement/       # robot_arm, servo_joint, motion_guard, stop_signal
│   │   └── config/         # config, settings, settings_store
│   └── app/                # comportamento e interface
│       ├── movement/       # movement_commands, hanoi
│       ├── config/         # config_commands, parameters, setup_wizard
│       └── menu/           # serial_console, arguments, command_processor, ui
├── docs/
└── platformio.ini
```

Os pinos e valores de fábrica estão em `inc/core/config/config.hpp`.

## Build

Na raiz deste projeto (onde está localizado o arquivo `platformio.ini`), utilize os comandos abaixo:

- **Compilar:**

    ```bash
    pio run
    ```

- **Gravar na placa:**

    ```bash
    pio run -t upload
    ```

- **Abrir o monitor serial** (9600 baud):

    ```bash
    pio device monitor
    ```

Se o upload falhar com `not in sync`, troque para `board = nanoatmega328new` no `platformio.ini`.

## Comandos Seriais

Um comando por linha, em minúsculas. Juntas: `base`, `ombro`, `cotovelo`, `garra` (ou `b`, `o`, `c`, `g`).

| **Comando**                      |                                                     **Função** |
| :------------------------------- | -------------------------------------------------------------: |
| `ajuda`                          |                                               Lista os comandos |
| `b120`, `o85`, `c150`, `g140`    |                                        Atalho para mover a junta |
| `co140`                          |          Cotovelo vai ao ângulo; ombro compensa ao contrário |
| `set co.comp 90`                 |     Regula a compensação: ombro anda 90% do cotovelo (0 a 200) |
| `mover <junta> <angulo>`         |                                        Move a junta para o ângulo |
| `passo <junta> <valor>`          |                                    Ajuste fino, ex.: `passo ombro -2` |
| `p` ou `status`                  |                                          Mostra os ângulos atuais |
| `inicio`                         |                                         Vai para a posição inicial |
| `segurar`                        |                              Mantém o torque com o braço parado |
| `relaxar`                        |                    Corta o sinal com o braço parado (padrão) |
| `capturar <alvo>`                | `torre 1-3`, `nivel 1-3 0-1`, `acima 1-3`, `elevado`, `inicial`, `aberta`, `fechada` |
| `configurar [parte]`             |   Guia da Torre de Hanói: `poses`, `torres`, `garra`, `niveis`, `acima` |
| `ok`, `pular`, `voltar`, `sair`  |                               Navegam no guia do `configurar` |
| `listar`                         |                                         Mostra toda a configuração |
| `set <nome> <valor>`             |                                 Altera um item, ex.: `set vel 25` |
| `salvar` / `carregar`            |                                              Grava ou lê a EEPROM |
| `padrao`                         |                    Volta aos valores de fábrica (use `salvar` depois) |
| `hanoi`                          |                          Executa a Torre de Hanói completa |
| `hanoi 1`, `hanoi 2`, `hanoi 3`  |             Executa só um movimento da sequência, na ordem |
| `parar`                          |                                          **Parada de emergência** |

## Segurança

- Ao ligar ou reiniciar a placa, os servos **saltam** para a posição inicial. Esse salto não pode ser interrompido.
- `parar` é uma parada por software. Tenha um interruptor na alimentação dos servos.
- Meio segundo depois do último movimento, base, ombro e cotovelo ficam **sem torque**. A garra continua energizada.
- Depois de um `parar`, os servos continuam energizados até o próximo comando.

## Calibração

O passo a passo para calibrar o braço (limites, torres, níveis, garra e pinagem) está em `docs/CALIBRACAO.md`.

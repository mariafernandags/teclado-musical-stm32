# Teclado Musical – STM32F103C8

Teclado musical com ondas quadradas, escrito em **assembly ARM (Cortex-M3)** para o microcontrolador **STM32F103C8** (Blue Pill). Projeto avaliativo da disciplina **Laboratório de Microcontroladores (ELTD13A)** – UNIFEI.

## Funcionalidades

- **Notas musicais** tocadas por um buzzer, geradas por PWM (onda quadrada) no TIM3.
- **Oitavas** selecionáveis (0 a 3) com as teclas **SW1** e **SW2**.
- **Timbre** ajustável por meio do *duty cycle* da onda, de 5% a 95%, em passos de 5% com as teclas **SW3** e **SW4**.
- **Bending** com potenciômetro: o ADC1 lê o potenciômetro e varia a frequência da nota enquanto ela toca.
- **Display LCD** (modo 4 bits) mostrando o estado atual do teclado.
- **Melodia extra (SW12):** ao pressionar a **SW12**, toca o solo de **November Rain** (Guns N' Roses).

## Hardware

| Item | Ligação |
|---|---|
| Microcontrolador | STM32F103C8 |
| Buzzer | PB0 (TIM3_CH3) |
| Potenciômetro | PB1 (ADC1_IN9) |
| LCD (4 bits) | GPIOA (D4–D7, RS, EN) |
| Teclas SW1–SW12 | GPIOA, GPIOB e GPIOC |

> O PA15 é usado como GPIO, então o projeto faz o *remap* do JTAG pelo AFIO. A pinagem detalhada de cada tecla está em `perifericos.inc`.

## Estrutura do repositório

| Arquivo | Descrição |
|---|---|
| `main.s` | Programa principal e laço de execução (identifica tecla → toca nota / atualiza oitava e timbre → atualiza LCD) |
| `perifericos.inc` | Configuração do clock, GPIOs, TIM3, ADC1 e LCD |
| `teclado_som.inc` | Leitura do teclado, geração das notas, escala/timbre e melodia da SW12 |
| `PSCs.xlsx` | Planilha de apoio com os valores de prescaler (PSC) usados para as notas |
| `teclado_proj.uvprojx` / `.uvoptx` | Projeto do Keil uVision |
| `RTE/Device/STM32F103C8` | Arquivos de startup e dispositivo gerados pelo Keil |

## Como compilar e gravar

1. Instale o **Keil uVision (MDK-ARM)** com o pack **Keil::STM32F1xx_DFP**.
2. Clone o repositório:
   ```bash
   git clone https://github.com/mariafernandags/NOME_DO_REPOSITORIO.git
   ```
3. Abra o arquivo `teclado_proj.uvprojx` no Keil.
4. Compile com **F7** (*Build*).
5. Conecte a placa por um ST-Link e grave com **F8** (*Download*).

## Como usar

1. Ligue a placa; o LCD mostra o estado inicial.
2. Pressione as teclas de nota para tocar.
3. **SW1/SW2** mudam a oitava e **SW3/SW4** mudam o timbre.
4. Gire o potenciômetro durante uma nota para fazer o *bending*.
5. Pressione **SW12** para tocar November Rain.

## Autora

**Maria Fernanda** – Engenharia de Computação, UNIFEI

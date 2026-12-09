; Config_Clock: habilita clock de AFIO, GPIOA/B/C e ADC1
; e desabilita o JTAG (mantem SWD)

Config_Clock
        PUSH    {R0, R1, R2, LR}

        ;Habilitando clock das GPIOs
	;bit 0: AFIO
	;bit 2: GPIOA
	;bit 3: GPIOB
	;bit 4: GPIOC
	;bit 9: ADC1
	;  0000 0000 0000 0000 0000 0010 0001 1101
	;0x  0    0    0    0    0    2    1    D
	LDR R1, =RCC_APB2ENR
	LDR R0, [R1]
	LDR R2, =0x21D
	ORR R0, R0, R2
	STR R0, [R1]
	
	;desabilitando JTAG e liberando PA15, PB3 e PB4 para lcd e teclas
	;bits 26, 25, 24 ->SWJ_CFG: 010
	;  0000 0010 0000 0000 0000 0000 0000 0000
	LDR     R1, =AFIO_MAPR
     	LDR     R2, =0x02000000
     	STR     R2, [R1]

        POP     {R0, R1, R2, PC}

Config_GPIO
	PUSH    {R0, R1, LR}
	;---Direção GPIOC---
	;0x4: entrada flutuante/ 0x3: saida 50MHz pp
	;0x0: entrada analógica/ 0xB: saida 50MHz od altern
	LDR R1, =GPIOC_CRH
	LDR R0, =0x44444444	;PC13, PC14 e PC15: sw15, sw16, sw17
	STR R0, [R1]
	
	;---Direção GPIOB---
	;parte baixa
	LDR R1, =GPIOB_CRL
	LDR R0, =0x4444440B	;PB7, PB6, PB5, PB4, PB3 e PB2: sw5, sw6, sw7       /PB1:pot      /PB0:saída timer, buzzer
	STR R0, [R1]
	;parte alta
	LDR R1, =GPIOB_CRH
	LDR R0, =0x44444444	;PB8 a PB15: sw10, sw11, sw13, sw12, sw1, sw2, sw3, sw4
	STR R0, [R1]
	
	;---Direção GPIOA---
	;parte baixa
	LDR R1, =GPIOA_CRL
	LDR R0, =0x43344333	;PA7, PA4 e PA3: sw14, sw9, sw8
	STR R0, [R1]
	;parte alta
	LDR R1, =GPIOA_CRH
	LDR R0, =0x34433443	
	STR R0, [R1]
	POP     {R0, R1, PC}

Config_Timer
	PUSH    {R0, R1, R2, LR}
	; liga clock do TIM3: bit 1
        LDR     R1, =RCC_APB1ENR
        LDR     R0, [R1]
        LDR     R2, =0x2
        ORR     R0, R0, R2
        STR     R0, [R1]

        ; periodo de 100 passos
        LDR     R1, =TIM3_ARR
        LDR     R0, =99
        STR     R0, [R1]

        ; prescaler da nota (Do, oitava 1)
        LDR     R1, =TIM3_PSC
        LDR     R0, =2751
        STR     R0, [R1]

        LDR     R1, =TIM3_CCR3
        LDR     R0, =0
        STR     R0, [R1]

        ; canal 3 como saida, PWM modo 1 e preload (OC3M=110-bits 6:4),  hab saida(OC3PE=1-bit 3)
	;  0000 0000 0000 0000 0000 0000 0110 1000
	;0x  0    0    0    0    0    0    6    8
        LDR     R1, =TIM3_CCMR2
        LDR     R0, =0x68
        STR     R0, [R1]

        ; habilita a saida do canal 3 (CC3E = bit 8)
	;  0000 0000 0000 0000 0000 0001 0000 0000
        LDR     R1, =TIM3_CCER
        LDR     R0, =0x100
        STR     R0, [R1]

        ; gera update para carregar PSC e CCR3 (UG = bit 0)
        LDR     R1, =TIM3_EGR
        LDR     R0, =0x1
        STR     R0, [R1]

        ; liga o contador (CEN = bit 0)
        LDR     R1, =TIM3_CR1
        LDR     R0, =0x1
        STR     R0, [R1]

        POP     {R0, R1, R2, PC}

		
Config_ADC
        PUSH    {R0, R1, R2, LR}

        ; clock do ADC = 72/6 = 12 MHz (ADCPRE, bits 15:14 = 10). Maximo permitido: 14 MHz
	;  0000 0000 0000 0000 1000 0000 0000 0000
        LDR     R1, =RCC_CFGR
        LDR     R0, [R1]
        LDR     R2, =0xC000
        BIC     R0, R0, R2
        LDR     R2, =0x8000
        ORR     R0, R0, R2
        STR     R0, [R1]

        ; sequencia de 1 conversao, no canal 9 (PB1)
	; L = N-1
        LDR     R1, =ADC1_SQR1
        MOVS    R0, #0
        STR     R0, [R1]
        LDR     R1, =ADC1_SQR3
        MOVS    R0, #9
        STR     R0, [R1]

        ; tempo de amostragem do canal 9 = 239,5 ciclos (SMPR2 bits 29:27 = 111)
	;  0011 1000 0000 0000 0000 0000 0000 0000
        LDR     R1, =ADC1_SMPR2
        LDR     R0, =0x38000000
        STR     R0, [R1]

        ; liga o ADC em modo continuo (ADON = bit 0, CONT = bit 1)
        LDR     R1, =ADC1_CR2
        MOVS    R0, #3
        STR     R0, [R1]

        ; pequena espera para o ADC estabilizar
        MOVS    R2, #100
esp_adc SUBS    R2, R2, #1
        BNE     esp_adc

        ; calibracao: primeiro RSTCAL (bit 3), depois CAL (bit 2)
        LDR     R0, [R1]
        ORR     R0, R0, #8
        STR     R0, [R1]
esp_rst LDR     R0, [R1]
        TST     R0, #8
        BNE     esp_rst

        LDR     R0, [R1]
        ORR     R0, R0, #4
        STR     R0, [R1]
esp_cal LDR     R0, [R1]
        TST     R0, #4
        BNE     esp_cal

        ; ADON de novo, com o ADC ja ligado, inicia as conversoes
        MOVS    R0, #3
        STR     R0, [R1]

        POP     {R0, R1, R2, PC}


; Mostra_Melodia: grava a nota na CGRAM (caractere 0) e mostra o texto
Mostra_Melodia
        PUSH    {R0, R1, R2, R4, LR}

        MOVS    R4, #0x40               ; endereco 0 da CGRAM
        BL      lcd_command
        LDR     R1, =NOTA_CG
        MOVS    R2, #8			;serão enviados 8 valores
cg_loop LDRB    R4, [R1], #1
        BL      lcd_data		;envia para o lcd
        SUBS    R2, R2, #1
        BNE     cg_loop

        MOVS    R4, #0x01               ; limpa o display
        BL      lcd_command
        MOVS    R0, #3
        BL      delay_ms

        MOVS    R4, #0x80               ; linha 1, coluna 0
        BL      lcd_command
        LDR     R0, =TXT_NOVEMBER
        BL      lcd_texto		;escreve o texo
        MOVS    R4, #0                  ; caractere 0 = nota musical
        BL      lcd_data

        POP     {R0, R1, R2, R4, PC}

; Restaura_LCD: limpa e volta para a tela de oitava/timbre
Restaura_LCD
        PUSH    {R0, R4, LR}
        MOVS    R4, #0x01
        BL      lcd_command
        MOVS    R0, #3
        BL      delay_ms
        BL      Atualiza_LCD
        POP     {R0, R4, PC}


; D7=PA11 D6=PA5 D5=PA6 D4=PA8 | EN=PA12 | RS=PA15
; Comando ou caractere sempre em R4

; lcd_command: envia o comando de R4 (RS = 0)
lcd_command
        PUSH    {R4, R5, R7, R8, R10, LR}
        LDR     R8, =GPIOA_ODR

        ; nibble mais significativo
        AND     R5, R4, #0xF0
        LSR     R5, R5, #4
        AND     R7, R5, #0x08           ; bit 3 -> PA11 (D7)
        LSL     R10, R7, #8
        AND     R7, R5, #0x04           ; bit 2 -> PA5  (D6)
        LSL     R7, R7, #3
        ORR     R10, R10, R7
        AND     R7, R5, #0x02           ; bit 1 -> PA6  (D5)
        LSL     R7, R7, #5
        ORR     R10, R10, R7
        AND     R7, R5, #0x01           ; bit 0 -> PA8  (D4)
        LSL     R7, R7, #8
        ORR     R10, R10, R7            ; R10: dados nos pinos, EN = 0, RS = 0
        STR     R10, [R8]
        BL      delay
        ORR     R10, R10, #LCD_EN       ; EN = 1
        STR     R10, [R8]
        BL      delay
        BIC     R10, R10, #LCD_EN       ; EN = 0 (o LCD le na descida)
        STR     R10, [R8]
        BL      delay

        ; nibble menos significativo
        AND     R5, R4, #0x0F
        AND     R7, R5, #0x08
        LSL     R10, R7, #8
        AND     R7, R5, #0x04
        LSL     R7, R7, #3
        ORR     R10, R10, R7
        AND     R7, R5, #0x02
        LSL     R7, R7, #5
        ORR     R10, R10, R7
        AND     R7, R5, #0x01
        LSL     R7, R7, #8
        ORR     R10, R10, R7
        STR     R10, [R8]
        BL      delay
        ORR     R10, R10, #LCD_EN
        STR     R10, [R8]
        BL      delay
        BIC     R10, R10, #LCD_EN
        STR     R10, [R8]
        BL      delay_40us              ; tempo de execucao do comando

        POP     {R4, R5, R7, R8, R10, PC}

;escreve o caractere de R4 (RS = 1)
lcd_data
        PUSH    {R4, R5, R7, R8, R10, R11, LR}
        LDR     R8, =GPIOA_ODR
        LDR     R11, =LCD_RS

        ; nibble mais significativo
        AND     R5, R4, #0xF0
        LSR     R5, R5, #4
        AND     R7, R5, #0x08
        LSL     R10, R7, #8
        AND     R7, R5, #0x04
        LSL     R7, R7, #3
        ORR     R10, R10, R7
        AND     R7, R5, #0x02
        LSL     R7, R7, #5
        ORR     R10, R10, R7
        AND     R7, R5, #0x01
        LSL     R7, R7, #8
        ORR     R10, R10, R7
        ORR     R10, R10, R11           ; RS = 1
        STR     R10, [R8]
        BL      delay
        ORR     R10, R10, #LCD_EN
        STR     R10, [R8]
        BL      delay
        BIC     R10, R10, #LCD_EN
        STR     R10, [R8]
        BL      delay

        ; nibble menos significativo
        AND     R5, R4, #0x0F
        AND     R7, R5, #0x08
        LSL     R10, R7, #8
        AND     R7, R5, #0x04
        LSL     R7, R7, #3
        ORR     R10, R10, R7
        AND     R7, R5, #0x02
        LSL     R7, R7, #5
        ORR     R10, R10, R7
        AND     R7, R5, #0x01
        LSL     R7, R7, #8
        ORR     R10, R10, R7
        ORR     R10, R10, R11           ; RS = 1
        STR     R10, [R8]
        BL      delay
        ORR     R10, R10, #LCD_EN
        STR     R10, [R8]
        BL      delay
        BIC     R10, R10, #LCD_EN
        STR     R10, [R8]
        BL      delay_40us

        POP     {R4, R5, R7, R8, R10, R11, PC}


; lcd_init
lcd_init
        PUSH    {R0, R4, LR}
        MOVS    R0, #20
        BL      delay_ms                ; espera > 15 ms apos ligar
        MOVS    R4, #0x33
        BL      lcd_command
        MOVS    R0, #5
        BL      delay_ms
        MOVS    R4, #0x32               ; passa para 4 bits
        BL      lcd_command
        MOVS    R0, #5
        BL      delay_ms
       	MOVS    R4, #0x28               ; repetido para garantir
        BL      lcd_command
        MOVS    R4, #0x0C               ; display ligado, sem cursor
        BL      lcd_command
        MOVS    R4, #0x01               ; limpa o display
        BL      lcd_command
        MOVS    R0, #3                  
        BL      delay_ms
        MOVS    R4, #0x06               ; cursor anda para a direita
        BL      lcd_command
        POP     {R0, R4, PC}


; escreve a string apontada por R0 (termina em 0)
lcd_texto
        PUSH    {R0, R4, LR}
l_txt   LDRB    R4, [R0], #1            ; le um caractere e avanca o ponteiro
        CMP     R4, #0
        BEQ     l_fim
        BL      lcd_data
        B       l_txt
l_fim   POP     {R0, R4, PC}


Atualiza_LCD
        PUSH    {R0, R1, R2, R3, R4, LR}

        MOVS    R4, #0x80               ; linha 1, coluna 0
        BL      lcd_command
        LDR     R0, =TXT_OITAVA
        BL      lcd_texto
        LDR     R1, =oitava
        LDR     R4, [R1]
        ADD     R4, R4, #'0'            ; numero -> caractere ASCII
        BL      lcd_data

        LDR     R0, =TXT_TIMBRE
        BL      lcd_texto
        LDR     R1, =timbre
        LDR     R1, [R1]
        MOVS    R2, #10
        UDIV    R3, R1, R2              ; R3 = dezena
        MLS     R1, R3, R2, R1          ; R1 = unidade (timbre - dezena*10)
        ADD     R4, R3, #'0'
        BL      lcd_data
        ADD     R4, R1, #'0'
        BL      lcd_data
        LDR     R0, =TXT_PORC
        BL      lcd_texto

        POP     {R0, R1, R2, R3, R4, PC}


; Atrasos
delay                                   ; ~3 us (pulso do EN)
        PUSH    {R0, LR}
        MOVS    R0, #50
d_curto SUBS    R0, R0, #1
        BNE     d_curto
        POP     {R0, PC}

delay_40us                              ; ~50 us (entre bytes)
        PUSH    {R0, LR}
        LDR     R0, =1000
d_40us  SUBS    R0, R0, #1
        BNE     d_40us
        POP     {R0, PC}

delay_ms                                ; R0 = numero de milissegundos
        PUSH    {R0, R1, LR}
d_ms1   LDR     R1, =18000
d_ms2   SUBS    R1, R1, #1
        BNE     d_ms2
        SUBS    R0, R0, #1
        BNE     d_ms1
        POP     {R0, R1, PC}

	LTORG

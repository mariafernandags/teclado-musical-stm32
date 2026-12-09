;devolve em R0 o numero da tecla (1 a 17) ou 0 se nenhuma estiver apertada
Identifica_Tecla
        PUSH    {R1, R2, R3, R4, LR}
        LDR     R1, =TAB_TECLAS		
        MOVS    R0, #1                  

proxima
	; cada entrada de TAB_TECLAS tem 8 bytes
	; 4 bytes(HIGH): endereço / 4 bytes(LOW): n da tecla
        LDR     R2, [R1]                
        LDR     R3, [R1, #4]            ; R3=numero do pino
        LDR     R4, [R2]                
        LSR     R4, R4, R3              ;desloca R3 pos
        ANDS    R4, R4, #1              ;se retornar 0->achou
        BEQ     achou                   

        ADD     R1, R1, #8		;prox tecla              
        ADD     R0, R0, #1             
        CMP     R0, #18                 
        BNE     proxima			
        MOVS    R0, #0                  

achou
        POP     {R1, R2, R3, R4, PC}

        LTORG

Toca_Nota
        PUSH    {R1, R2, R3, R4, R5, LR}

        CMP     R0, #0			
        BEQ     silencio		

	;tecla - 1
	;oitava - 1
	;oitava * 17
	;(tecla - 1)+((oitava-1)*17)
	;calcula a posicao da tecla dentro das tabelas
        SUB     R1, R0, #1		;R1=tecla -1	
        LDR     R2, =oitava
        LDR     R2, [R2]		
        SUB     R2, R2, #1		;R2=oitava-1
        MOVS    R3, #17			
        MUL     R2, R2, R3		;R2=R2*17
        ADD     R1, R1, R2              ;R1=ind da nota

	;consulta a freq das notas
        LDR     R2, =TAB_PSC
        LDR     R3, [R2, R1, LSL #2]    ; indice tecla * 4 (DCD) + R2
        CMP     R3, #0			; teclas 1, 2, 3 e 4
        BEQ     silencio

        LDR     R2, =TAB_PASSOS
        LDR     R4, [R2, R1, LSL #2]    ; R4 = passo do bending
        LDR     R2, =ADC1_DR
        LDR     R5, [R2]                ; R5 = potenciometro 
        MUL     R4, R4, R5              ; passo * leitura
        LSR     R4, R4, #12             ; R4 = R4/ 4096
        SUB     R3, R3, R4              ; PSC final

        LDR     R1, =TIM3_PSC
        STR     R3, [R1]
        LDR     R2, =timbre
        LDR     R2, [R2]
        LDR     R1, =TIM3_CCR3
        STR     R2, [R1]
        B       fim_nota

silencio
        LDR     R1, =TIM3_CCR3
        MOVS    R2, #0 
        STR     R2, [R1]

fim_nota
        POP     {R1, R2, R3, R4, R5, PC}

Atualiza_Escala_Timbre
        PUSH    {R1, R2, R3, LR}

        CMP     R0, #1
        BEQ     oit_menos
        CMP     R0, #2
        BEQ     oit_mais
        CMP     R0, #3
        BEQ     tim_menos
        B       tim_mais                

oit_menos
        LDR     R1, =oitava
        LDR     R2, [R1]
        CMP     R2, #1		;verifica se esta na oitava 1
        BLE     espera                  
        SUB     R2, R2, #1
        STR     R2, [R1]
        B       espera

oit_mais
        LDR     R1, =oitava
        LDR     R2, [R1]
        CMP     R2, #4		;verifica se chegou a 4
        BGE     espera                  
        ADD     R2, R2, #1
        STR     R2, [R1]
        B       espera

tim_menos
        LDR     R1, =timbre
        LDR     R2, [R1]
        CMP     R2, #5		;verifica se esta em 5
        BLE     espera
        SUB     R2, R2, #5
        STR     R2, [R1]
        B       espera

tim_mais
        LDR     R1, =timbre
        LDR     R2, [R1]
        CMP     R2, #95		;verifica se chegou a 95
        BGE     espera
        ADD     R2, R2, #5
        STR     R2, [R1]

espera                                
  	MOVS	R0, #20		;espera 20ms
	BL	delay_ms

esp_sol BL      Identifica_Tecla	
        CMP     R0, #0
        BNE     esp_sol
        MOVS     R0, #20      
	BL	delay_ms
        POP     {R1, R2, R3, PC}


;R0 = tecla, R1 = pot   
Calc_PSC
        PUSH    {R1, R2, R3, R4, LR}
        SUB     R2, R0, #1		;R2=tecla - 1
        LDR     R3, =oitava
        LDR     R3, [R3]
        SUB     R3, R3, #1		;R3=oitava-1
        MOVS    R4, #17
        MUL     R3, R3, R4		
        ADD     R2, R2, R3              ; indice da nota

        LDR     R3, =TAB_PSC
        LDR     R0, [R3, R2, LSL #2]    ; PSC da nota
        LDR     R3, =TAB_PASSOS

        LDR     R3, [R3, R2, LSL #2]    ; passo do bending
        MUL     R3, R3, R1              ; passo * pot
        LSR     R3, R3, #12             ; / 4096
        SUB     R0, R0, R3
        POP     {R1, R2, R3, R4, PC}  

; R0 = PSC inicial, R1 = PSC final, R2 = duracao 
; segura o inicio (1/4), desliza (1/2, curva ease-out) e segura o fim (1/4)
Toca_Glide
        PUSH    {R0, R1, R2, R3, R4, R5, R6, R7, LR}
        MOV     R4, R0			;R0=nota inicial
        MOV     R5, R1			;R5=nota final
        MOV     R6, R2			;R6=duração

        MOV     R0, R4                  ; fase 1: segura o inicio
        BL      Seta_Tom
        LSR     R7, R6, #2		;1/4 da duracao

gl_ini  MOVS    R0, #1
        BL      delay_ms
        SUBS    R7, R7, #1
        BNE     gl_ini

        LSR     R7, R6, #1              ; fase 2: tempo/2
        MOVS    R3, #0
gl_pas  ADD     R3, R3, #1		
        LSL     R0, R7, #1		; 2N
        MUL     R0, R0, R3              ; 2*N*i
        MUL     R1, R3, R3              ; i*i
        SUB     R0, R0, R1		; 2Ni-i*i
        SUB     R2, R4, R5              ; diferenca PSC ini e fin
        MUL     R0, R0, R2		;multiplica pela diferença
        MUL     R1, R7, R7              ; N*N
        SDIV    R0, R0, R1		;divide por N*N
        SUB     R0, R4, R0		;PSC intermediário
        BL      Seta_Tom
        MOVS    R0, #1
        BL      delay_ms
        CMP     R3, R7
        BNE     gl_pas

        LSR     R0, R6, #2              ; fase 3: segura o fim por 1/4      
        LSR     R7, R6, #1
        ADD     R0, R0, R7
        SUB     R7, R6, R0
gl_fim  MOVS    R0, #1
        BL      delay_ms
        SUBS    R7, R7, #1
        BNE     gl_fim

        POP     {R0, R1, R2, R3, R4, R5, R6, R7, PC}

        LTORG

Toca_Melodia
        PUSH    {R0, R1, R2, R3, R4, R5, R6, R7, LR}
        LDR     R6, =MELODIA

mel_prox
        LDR     R0, [R6, #0]            ; R0=tecla inicial
        CMP     R0, #255
        BEQ     mel_fim           
       
        LDR     R1, [R6, #4]            ; R1=pot inicial
        BL      Calc_PSC
        MOV     R4, R0                  ; R4 = PSC inicial

        LDR     R0, [R6, #8]            ; tecla final
        LDR     R1, [R6, #12]           ; pot final
        BL      Calc_PSC
        MOV     R5, R0                  ; R5 = PSC final

	;R0= valor inicial da nota, R1= valor final da nota, R2=duração da nota
        MOV     R0, R4
        MOV     R1, R5
        LDR     R2, [R6, #16]           ; duracao
        BL      Toca_Glide

        LDR     R7, [R6, #20]           ; pausa depois da nota
        ADD     R6, R6, #24             ; proxima linha
        CMP     R7, #0
        BEQ     mel_prox     
           
        MOVS    R0, #0			
        BL      Toca_Nota               ; silencio
        MOV     R0, R7
        BL      delay_ms
        B       mel_prox

mel_fim
        MOVS    R0, #0
        BL      Toca_Nota               ; buzzer mudo
        POP     {R0, R1, R2, R3, R4, R5, R6, R7, PC}

        LTORG

; R0 = PSC  
Seta_Tom
        PUSH    {R1, R2, LR}
        LDR     R1, =TIM3_PSC
        STR     R0, [R1]
        LDR     R1, =timbre
        LDR     R1, [R1]
        LDR     R2, =TIM3_CCR3
        STR     R1, [R2]
        POP     {R1, R2, PC}

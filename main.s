;--------------------------------------------
;MARIA FERNANDA GUIMARÃES SOARES - 2024001894
;--------------------------------------------

; 1) CONSTANTES 
;rcc
RCC_BASE	EQU 0x40021000
RCC_APB2ENR	EQU RCC_BASE + 0x18
RCC_APB1ENR	EQU RCC_BASE + 0x1C


;GPIOs
GPIOA_BASE      EQU 0x40010800
GPIOB_BASE      EQU 0x40010C00
GPIOC_BASE      EQU 0x40011000

GPIOA_CRL       EQU GPIOA_BASE + 0x00	
GPIOA_CRH       EQU GPIOA_BASE + 0x04	
GPIOA_IDR       EQU GPIOA_BASE + 0x08	
GPIOA_ODR       EQU GPIOA_BASE + 0x0C	

GPIOB_CRL       EQU GPIOB_BASE + 0x00
GPIOB_CRH       EQU GPIOB_BASE + 0x04
GPIOB_IDR       EQU GPIOB_BASE + 0x08
GPIOB_ODR       EQU GPIOB_BASE + 0x0C

GPIOC_CRL       EQU GPIOC_BASE + 0x00
GPIOC_CRH       EQU GPIOC_BASE + 0x04
GPIOC_IDR       EQU GPIOC_BASE + 0x08
GPIOC_ODR       EQU GPIOC_BASE + 0x0C



;MODE: 
;00-input/	01-out/10MHz	10-out/2MHz/	11-out/50MHz
;CNF p MODE=00
;00-analog/	01-floating/	10-input pu/pd/	11-reservado
;CNF p MODE=!0
;00-saida pp/	01-saida od/	10-alternada pp/	11-alternada od


;afio
AFIO_BASE	EQU 0x40010000
AFIO_MAPR	EQU AFIO_BASE + 0x04

;TIM3
TIM3_BASE    EQU 0x40000400

TIM3_CR1     EQU TIM3_BASE + 0x00	;controle do temporizador
TIM3_CCMR2   EQU TIM3_BASE + 0x1C	;conf dos canais 3 e 4
TIM3_CCER    EQU TIM3_BASE + 0x20	;hab das polaridades 
TIM3_PSC     EQU TIM3_BASE + 0x28
TIM3_ARR     EQU TIM3_BASE + 0x2C
TIM3_EGR     EQU TIM3_BASE + 0x14	;geração de eventos
TIM3_CCR3    EQU TIM3_BASE + 0x3C	;comparação

;adc pot
RCC_CFGR    EQU RCC_BASE + 0x04

ADC1_BASE   EQU 0x40012400
ADC1_SR     EQU ADC1_BASE + 0x00
ADC1_CR2    EQU ADC1_BASE + 0x08
ADC1_SMPR2  EQU ADC1_BASE + 0x10
ADC1_SQR1   EQU ADC1_BASE + 0x2C
ADC1_SQR3   EQU ADC1_BASE + 0x34
ADC1_DR     EQU ADC1_BASE + 0x4C

; LCD (GPIOA)
LCD_EN      EQU 0x00001000          ; PA12
LCD_RS      EQU 0x00008000          ; PA15
	
POT_MAX     EQU 4095


; 2) PROGRAMA PRINCIPAL
        EXPORT  __main
        AREA    codigo, CODE, READONLY

__main
        BL      Config_Clock	
        BL      Config_GPIO		
        BL      Config_Timer	
        BL      Config_ADC		

        LDR     R1, =oitava
        MOVS    R0, #2
        STR     R0, [R1]                
        LDR     R1, =timbre
        MOVS    R0, #25
        STR     R0, [R1]                

        BL      lcd_init
        BL      Atualiza_LCD

varre   BL      Identifica_Tecla	
        CMP     R0, #0				
		BEQ     toca          		
        CMP     R0, #12
		BEQ		tocamel
		CMP		R0, #4			;>4?
        BHI     toca                    
        BL      Atualiza_Escala_Timbre  
        BL      Atualiza_LCD
        B       varre
toca    BL      Toca_Nota
        B       varre
		
tocamel BL      Mostra_Melodia          
        BL      Toca_Melodia
        BL      Restaura_LCD            
solta12 BL      Identifica_Tecla        
        CMP     R0, #0
        BNE     solta12
        B       varre
		
        LTORG

        INCLUDE perifericos.inc
        INCLUDE teclado_som.inc

; 3) DADOS 
	AREA dados, DATA, READONLY
	ALIGN


TAB_PSC
	DCD		0, 0, 0, 0, 2751, 2451, 2183, 2061, 1836, 1635, 1457, 0, 2597, 2313, 1945, 1733, 1544	; oitava 1
	DCD     0, 0, 0, 0, 1375, 1225, 1091, 1030,  917,  817,  728, 0, 1298, 1156,  972,  866,  771   ; oitava 2
	DCD     0, 0, 0, 0,  687,  612,  545,  514,  458,  408,  363, 0,  648,  578,  485,  432,  385   ; oitava 3
	DCD     0, 0, 0, 0,  343,  305,  272,  257,  229,  204,  181, 0,  324,  288,  242,  216,  192   ; oitava 4


TAB_TECLAS
		DCD     GPIOB_IDR, 12       ; SW1  = PB12
        DCD     GPIOB_IDR, 13       ; SW2  = PB13
        DCD     GPIOB_IDR, 14       ; SW3  = PB14
        DCD     GPIOB_IDR, 15       ; SW4  = PB15
        DCD     GPIOB_IDR, 5        ; SW5  = PB5
        DCD     GPIOB_IDR, 4        ; SW6  = PB4
        DCD     GPIOB_IDR, 3        ; SW7  = PB3
        DCD     GPIOA_IDR, 3        ; SW8  = PA3
        DCD     GPIOA_IDR, 4        ; SW9  = PA4
        DCD     GPIOB_IDR, 8        ; SW10 = PB8
        DCD     GPIOB_IDR, 9        ; SW11 = PB9
        DCD     GPIOB_IDR, 11       ; SW12 = PB11
        DCD     GPIOB_IDR, 10       ; SW13 = PB10
        DCD     GPIOA_IDR, 7        ; SW14 = PA7
        DCD     GPIOC_IDR, 15       ; SW15 = PC15
        DCD     GPIOC_IDR, 14       ; SW16 = PC14
        DCD     GPIOC_IDR, 13       ; SW17 = PC13

TAB_PASSOS
		DCD    0, 0, 0, 0, 300, 268, 238, 225, 201, 178, 159, 0, 284, 252, 212, 190, 169   ; oitava 1
		DCD    0, 0, 0, 0, 150, 134, 119, 113, 100,  89,  80, 0, 142, 126, 106,  95,  84   ; oitava 2
		DCD    0, 0, 0, 0,  75,  67,  60,  56,  50,  45,  39, 0,  70,  64,  53,  47,  42   ; oitava 3
		DCD    0, 0, 0, 0,  38,  33,  30,  28,  25,  23,  20, 0,  36,  31,  26,  24,  21   ; oitava 4

MELODIA
		;tecla inicial, valor inicial do pot, tecla final, valor final do pot, duração, pausa após a nota
        DCD     8, 0, 9, 0, 700, 10         
        DCD     9, 0, 8, 0, 200, 0          
        DCD     8, 0, 9, 0, 300, 10         
        DCD     16, POT_MAX, 16, POT_MAX, 150, 10   
        DCD     8, POT_MAX, 8, 0, 350, 10   
        DCD     14, 0, 14, 0, 350, 10       

        DCD     8, 0, 9, 0, 700, 20         
        DCD     9, 0, 8, 0, 200, 0          
        DCD     8, 0, 9, 0, 300, 20        
        DCD     16, POT_MAX, 16, POT_MAX, 150, 20
        DCD     8, POT_MAX, 8, 0, 600, 20
        DCD     14, 0, 14, 0, 385, 20
        DCD     6, 0, 6, 0, 600, 20         
        DCD     10, 0, 17, 0, 600, 20      
		
		DCD	17, 0, 17, 0, 150, 10
		DCD	17, 0, 17, 0, 150, 10
		DCD	17, 0, 17, 0, 150, 10
		
		DCD	10, 0, 10, 0, 150, 10
		DCD	10, 0, 10, 0, 150, 10
		DCD	10, 0, 10, 0, 150, 10
		
		DCD	9, 0, 9, 0, 150, 10
		DCD	9, 0, 9, 0, 150, 10
		DCD	9, 0, 9, 0, 150, 10
		
		
		DCD	8, 0, 8, 0, 150, 10
		DCD	8, 0, 8, 0, 150, 10
		DCD	8, 0, 8, 0, 150, 10
		
		DCD	14, 0, 14, 0, 150, 10
		DCD	14, 0, 14, 0, 150, 10
		DCD	14, 0, 14, 0, 400, 10
		
		DCD	6, 0, 6, 0, 385, 10
		DCD	14, 0, 14, 0, 400, 10
		
		DCD	5, 0, 5, 0, 150, 10
		DCD	6, 0, 6, 0, 150, 10
		DCD	14, 0, 14, 0, 150, 10
		DCD	8, 0, 8, 0, 150, 10
		DCD	9, 0, 9, 0, 150, 10
		DCD	14, 0, 14, 0, 150, 10
		DCD	8, 0, 8, 0, 150, 10
		DCD	6, 0, 6, 0, 150, 10
		DCD	14, 0, 14, 0, 150, 10
		DCD	8, 0, 8, 0, 150, 10
		DCD	14, 0, 14, 0, 150, 10
		DCD	6, 0, 6, 0, 150, 10
		DCD	5, 0, 5, 0, 150, 10
		DCD	6, 0, 6, 0, 600, 10
		DCD 10, 0, 17, 0, 600, 30
	
		DCD 255
		
TXT_NOVEMBER DCB "November Rain ", 0
NOTA_CG     DCB     0x02, 0x03, 0x02, 0x0E, 0x1E, 0x0C, 0x00, 0x00   ; desenho da nota
			
TXT_OITAVA  DCB "Oit: ", 0
TXT_TIMBRE  DCB "  Timb: ", 0
TXT_PORC    DCB "%  ", 0
    ALIGN

	AREA    dados_ram, DATA, READWRITE
oitava  DCD     2
timbre  DCD     25
bending	DCD		1

        END
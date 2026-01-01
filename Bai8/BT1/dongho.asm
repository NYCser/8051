
SEGMENT_PORT EQU P0
SELECT_PINS  EQU P2

; O NHO DU LIEU
SEC_UNIT DATA 30H    ; Giay hang don vi
SEC_TEN  DATA 31H    ; Giay hang chuc
MIN_UNIT DATA 32H    ; Phut hang don vi
MIN_TEN  DATA 33H    ; Phut hang chuc
TICKS    DATA 34H    ; Bien tao tre 1 giay

ORG 0000H
    SJMP MAIN

ORG 0030H
MAIN:
    MOV SEC_UNIT, #0
    MOV SEC_TEN,  #0
    MOV MIN_UNIT, #0
    MOV MIN_TEN,  #0
    MOV TICKS, #100      ; 100 chu ky quet x 10ms = 1 giay

CLOCK_LOOP:
    ; BUOC 1: QUET 4 LED TREN PHAN CUNG 
    
    ; LED 0 (Giay don vi) - Chon Y0 cua U9
    ANL SELECT_PINS, #11100011B ; Xoa P2.2, P2.3, P2.4 -> Ma 000 (Y0)
    MOV A, SEC_UNIT
    ACALL SHOW_AND_WAIT

    ; LED 1 (Giay hang chuc) - Chon Y1 cua U9
    ORL SELECT_PINS, #00000100B ; P2.4=0, P2.3=0, P2.2=1 -> Ma 001 (Y1)
    MOV A, SEC_TEN
    ACALL SHOW_AND_WAIT

    ; LED 2 (Phut don vi) - Chon Y2 cua U9
    MOV A, SELECT_PINS
    ANL A, #11100011B
    ORL A, #00001000B           ; Ma 010 (Y2)
    MOV SELECT_PINS, A
    MOV A, MIN_UNIT
    ACALL SHOW_AND_WAIT

    ; LED 3 (Phut hang chuc) - Chon Y3 cua U9
    MOV A, SELECT_PINS
    ANL A, #11100011B
    ORL A, #00001100B           ; Ma 011 (Y3)
    MOV SELECT_PINS, A
    MOV A, MIN_TEN
    ACALL SHOW_AND_WAIT

    ; --- BUOC 2: KIEM TRA DU 1 GIAY CHUA ---
    DJNZ TICKS, CLOCK_LOOP
    MOV TICKS, #100             ; Reset bien dem giay

    ; --- BUOC 3: TANG THOI GIAN ---
    INC SEC_UNIT
    MOV A, SEC_UNIT
    CJNE A, #10, CLOCK_LOOP
    MOV SEC_UNIT, #0

    INC SEC_TEN
    MOV A, SEC_TEN
    CJNE A, #6, CLOCK_LOOP
    MOV SEC_TEN, #0

    INC MIN_UNIT
    MOV A, MIN_UNIT
    CJNE A, #10, CLOCK_LOOP
    MOV MIN_UNIT, #0

    INC MIN_TEN
    MOV A, MIN_TEN
    CJNE A, #6, CLOCK_LOOP
    MOV MIN_TEN, #0

    SJMP CLOCK_LOOP

; HAM HIEN THI VA TRE DE MAT NGUOI KIP NHIN 
SHOW_AND_WAIT:
    MOV DPTR, #DIGIT_PATTERNS
    MOVC A, @A+DPTR
    MOV SEGMENT_PORT, A
    ACALL DELAY_2MS
    MOV SEGMENT_PORT, #00H      ; Chong lem (Clear display)
    RET

;  HAM TRE 2MS 
DELAY_2MS:
    MOV R2, #4
D2: MOV R1, #250
    DJNZ R1, $
    DJNZ R2, D2
    RET

DIGIT_PATTERNS:
    ; Ma cho LED Cathode Chung (0-9)
    DB 3FH, 06H, 5BH, 4FH, 66H, 6DH, 7DH, 07H, 7FH, 6FH

END
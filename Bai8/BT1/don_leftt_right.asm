ORG 0000H

BEGIN_ENTRY:
    MOV R0, #00H
    
LOOP_PATTERN:
    MOV A, R0
    MOV DPTR, #PATTERN_TABLE
    MOVC A, @A+DPTR
    
    MOV P1, A
    CALL DELAY200ms
    
    INC R0
    CJNE R0, #38, LOOP_PATTERN  ; Gi? nguyên 38 bu?c nhu cu
    
    MOV R0, #00H
    JMP LOOP_PATTERN
    
DELAY200ms:
    MOV R2, #200
LAP2:
    MOV R1, #200
LAP1:
    NOP
    NOP
    NOP
    DJNZ R1, LAP1
    DJNZ R2, LAP2
    RET

PATTERN_TABLE:
    DB 11111111B  ; 0: T?t h?t
    DB 11111110B  ; 1: B?t d?u t? bit th?p (P2.0)
    DB 11111101B  ; 2
    DB 11111011B  ; 3
    DB 11110111B  ; 4
    DB 11101111B  ; 5
    DB 11011111B  ; 6
    DB 10111111B  ; 7
    DB 01111111B  ; 8: Ch?m bit cao (P2.7)
    DB 01111110B  ; 9: D?n bit 0
    DB 01111101B  ; 10
    DB 01111011B  ; 11
    DB 01110111B  ; 12
    DB 01101111B  ; 13
    DB 01011111B  ; 14
    DB 00111111B  ; 15: D?n du?c 2 LED bên trái
    DB 00111110B  ; 16
    DB 00111101B  ; 17
    DB 00111011B  ; 18
    DB 00110111B  ; 19
    DB 00101111B  ; 20
    DB 00011111B  ; 21: D?n du?c 3 LED
    DB 00011110B  ; 22
    DB 00011101B  ; 23
    DB 00011011B  ; 24
    DB 00010111B  ; 25
    DB 00001111B  ; 26: D?n du?c 4 LED
    DB 00001110B  ; 27
    DB 00001101B  ; 28
    DB 00001011B  ; 29
    DB 00000111B  ; 30: D?n du?c 5 LED
    DB 00000110B  ; 31
    DB 00000101B  ; 32
    DB 00000011B  ; 33: D?n du?c 6 LED
    DB 00000010B  ; 34
    DB 00000001B  ; 35: D?n du?c 7 LED
    DB 00000000B  ; 36: Sáng h?t c? 8 LED
    DB 11111111B  ; 37: Reset t?t h?t

END
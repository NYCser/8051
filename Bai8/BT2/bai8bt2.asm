;---------------------------------------------
; TH?I GIAN [MM:SS] TRÊN 4 LED 7 ÐO?N (CATHODE CHUNG)
; M?C TIÊU: T?i uu hi?n th? 4 LED quét (Scanning Display)
;---------------------------------------------

; Ð?nh nghia port
SEGMENT_PORT EQU P0     ; Port di?u khi?n các do?n LED (P0)
SELECT_PORT  EQU P2     ; Port ch?n LED (P2.0 - P2.3)
DP_BIT       EQU 80H    ; Giá tr? c?a bit Decimal Point (bit 7)

; Bi?n RAM (Dùng vùng 30H-34H cho Ð?ng h?)
MM           DATA 30H   ; Phút ch?c
MN           DATA 31H   ; Phút don v?
SS           DATA 32H   ; Giây ch?c
SN           DATA 33H   ; Giây don v?
TICK_COUNT   DATA 34H   ; Bi?n d?m d? t?o 1 giây

; Bi?n RAM T?M cho Hi?u ?ng LED (S? d?ng vùng 2AH-2DH, tránh Bank 3)
TEMP_R6      DATA 2AH   ; Luu giá tr? R6 t?m th?i
TEMP_R7      DATA 2BH   ; Luu giá tr? R7 t?m th?i
TEMP_R4      DATA 2CH   ; Luu giá tr? R4 t?m th?i
TEMP_R5      DATA 2DH   ; Luu giá tr? R5 t?m th?i (Dùng cho DELAY_1MS)

;---------------------------------------------
ORG 0000H
LJMP MAIN               
ORG 000BH
LJMP TIMER0_ISR         

; B?ng LED 7 do?n (CATHODE CHUNG, ACTIVE LOW - ON=0)
; Mã: P G F E D C B A DP=P0.7
; 0: 1100 0000B (0C0H)
; 1: 1111 1001B (0F9H)
; ...
DIGIT_PATTERNS:
    DB 0C0H, 0F9H, 0A4H, 0B0H, 099H, 092H, 082H, 0F8H, 080H, 090H ; M? s? t? 0 ??n 9

;---------------------------------------------
ORG 0030H
MAIN:
    ; CHU?N: Chuy?n sang Bank 3 (RS1=1, RS0=1) d? b?o v? vùng RAM 30H-37H
    SETB PSW.3 ; RS0 = 1
    SETB PSW.4 ; RS1 = 1
    
    ; Kh?i t?o bi?n
    MOV MM, #0
    MOV MN, #0
    MOV SS, #0
    MOV SN, #0
    MOV TICK_COUNT, #0

    ; Setup Timer0: Dùng ng?t Timer0 d? t?o xung 1 giây (12MHz)
    ; TMOD = 01H: Timer0 Mode 1 (16-bit)
    ; 12MHz -> Xung máy là 1MHz (1/12 Tcy)
    ; 50ms = 50000 chu k? máy (1/1,000,000)
    ; Giá tr? n?p: 65536 - 50000 = 15536 (3CB0H)
    MOV TMOD, #01H      ; Timer0 mode1 (16-bit)
    MOV TH0, #03CH      ; Cao (3C)
    MOV TL0, #0B0H      ; Th?p (B0)
    
    SETB ET0            ; B?t ng?t Timer0
    SETB EA             ; B?t ng?t toàn c?c
    SETB TR0            ; Ch?y Timer0

MAIN_LOOP:
    ACALL DISPLAY_TIME  ; Liên t?c quét hi?n th? 4 LED
    
    ; * Có th? g?i các hi?u ?ng t?i dây d? test *
    ; ACALL EFFECT_LIGHT_IN
    ; ACALL EFFECT_FLASH
    ; ACALL EFFECT_SHIFT_LEFT
    ; ACALL EFFECT_DASH
    ; ACALL EFFECT_COUNT_UP
    
    SJMP MAIN_LOOP

;================================================
; HÀM HI?N TH? VÀ DELAY
;================================================

;---------------------------------------------
; Quét hi?n th? 4 LED
;---------------------------------------------
DISPLAY_TIME:
    PUSH ACC
    PUSH PSW
    
    ; T?t t?t c? LED tru?c khi quét (d? tránh Ghosting)
    MOV SELECT_PORT, #0FFH

    ; 1. Digit 0: MM (Phút ch?c) - LED 0 (P2.0)
    MOV A, MM
    ACALL DISPLAY_DIGIT_SCAN
    MOV SELECT_PORT, #0FEH ; Select LED 0 (0FEH = 1111 1110)
    ACALL DELAY_1MS

    ; 2. Digit 1: MN (Phút don v?) - LED 1 (P2.1) (C?n thêm DP)
    MOV A, MN
    ACALL DISPLAY_DIGIT_SCAN
    ; Thêm DP vào mã do?n (A=80H, bit 7) d? t?o d?u hai ch?m (MM:SS)
    ORL SEGMENT_PORT, #80H 
    MOV SELECT_PORT, #0FDH ; Select LED 1 (0FDH = 1111 1101)
    ACALL DELAY_1MS

    ; 3. Digit 2: SS (Giây ch?c) - LED 2 (P2.2)
    MOV A, SS
    ACALL DISPLAY_DIGIT_SCAN
    MOV SELECT_PORT, #0FBH ; Select LED 2 (0FBH = 1111 1011)
    ACALL DELAY_1MS

    ; 4. Digit 3: SN (Giây don v?) - LED 3 (P2.3)
    MOV A, SN
    ACALL DISPLAY_DIGIT_SCAN
    MOV SELECT_PORT, #0F7H ; Select LED 3 (0F7H = 1111 0111)
    ACALL DELAY_1MS

    ; T?t t?t c? LED sau khi quét (0FFH an toàn)
    MOV SELECT_PORT, #0FFH

    POP PSW
    POP ACC
    RET

;---------------------------------------------
; Xu?t s? lên LED 7 do?n (A = giá tr? 0-9)
;---------------------------------------------
DISPLAY_DIGIT_SCAN:
    PUSH DPH
    PUSH DPL
    
    MOV DPTR, #DIGIT_PATTERNS
    MOVC A, @A+DPTR
    MOV SEGMENT_PORT, A  ; Xu?t mã lên P0
    
    POP DPL
    POP DPH
    RET

;---------------------------------------------
; Delay ~1ms (T?I UU HÓA: Gi?m R5 t? 120 xu?ng 100 ?? tang t?c ?? quét)
; Gi?m giá tr? d?m R5 giúp tang t?c d? quét, làm hi?n th? rõ nét hon
;---------------------------------------------
DELAY_1MS:
    PUSH TEMP_R5        ; PUSH d?a ch? RAM 2DH
    
    MOV R5, #100        ; Dùng R5 làm bi?n d?m (100 là giá tr? t?i uu)
D1_LOOP:
    DJNZ R5, D1_LOOP
    
    POP TEMP_R5         ; POP d?a ch? RAM 2DH
    RET

;================================================
; HÀM NG?T VÀ TH?I GIAN
;================================================

;---------------------------------------------
; Ng?t Timer0 (50ms)
;---------------------------------------------
TIMER0_ISR:
    PUSH ACC
    PUSH PSW

    ; Tái n?p giá tr? cho Timer0 (50ms)
    MOV TH0, #03CH
    MOV TL0, #0B0H

    INC TICK_COUNT
    MOV A, TICK_COUNT
    CJNE A, #20, END_TICK ; 20 * 50ms = 1000ms = 1s
    
    MOV TICK_COUNT, #0
    ACALL INCREMENT_TIME  ; Tang th?i gian (giây/phút)

END_TICK:
    POP PSW
    POP ACC
    RETI

;---------------------------------------------
; Tang giây và phút
;---------------------------------------------
INCREMENT_TIME:
    PUSH ACC
    PUSH PSW

    INC SN
    MOV A, SN
    CJNE A, #10, END_INC ; SN (Giây don v?) d?t 10? -> Chuy?n sang SS
    MOV SN, #0
    INC SS
    MOV A, SS
    CJNE A, #6, END_INC  ; SS (Giây ch?c) d?t 6? -> Chuy?n sang MN
    MOV SS, #0
    INC MN
    MOV A, MN
    CJNE A, #10, END_INC ; MN (Phút don v?) d?t 10? -> Chuy?n sang MM
    MOV MN, #0
    INC MM
    MOV A, MM
    CJNE A, #6, END_INC  ; MM (Phút ch?c) d?t 6? -> Reset v? 00:00
    MOV MM, #0

END_INC:
    POP PSW
    POP ACC
    RET

;================================================
; HÀM PH? TR? CHO HI?U ?NG (ÐÃ S?A L?I A22)
;================================================

;-------------------------------------
; Delay ng?n (~50ms) - S? d?ng TEMP_R7 thay cho PUSH/POP R7 (FIXED A22)
;-------------------------------------
DELAY_SHORT:
    PUSH TEMP_R7        ; PUSH d?a ch? RAM 2BH thay vì PUSH R7
    
    MOV R7, #50  ; 50 l?n g?i DELAY_1MS (~50ms)
DS_INNER:
    ACALL DELAY_1MS
    DJNZ R7, DS_INNER
    
    POP TEMP_R7         ; POP d?a ch? RAM 2BH thay vì PUSH R7
    RET

;-------------------------------------
; Hàm con t?t t?t c? các LED (An toàn)
;-------------------------------------
TURN_OFF_ALL:
    PUSH ACC
    CLR A             ; A = 00H
    CPL A             ; A = FFH
    MOV SEGMENT_PORT, A ; T?t t?t c? các do?n (Active LOW)
    MOV SELECT_PORT, A  ; T?t t?t c? các LED (FFH)
    POP ACC
    RET

;================================================
; 5 HI?U ?NG LED 7 ÐO?N (ÐÃ FIX L?I A22 VÀ A45)
;================================================

;-------------------------------------
; HI?U ?NG 1: Sáng d?n (t? a d?n g) trên LED 3
;-------------------------------------
LIGHT_IN_PATTERNS:
    DB 0FEH, 0FDH, 0FBH, 0F7H, 0EFH, 0DFH, 0BFH, 07FH ; a -> a-g
    
EFFECT_LIGHT_IN:
    PUSH TEMP_R6          
    PUSH TEMP_R7
    PUSH DPH
    PUSH DPL
    
    MOV R6, #02H          ; R6: L?p 2 l?n
    
OUTER_LIV:
    MOV DPTR, #LIGHT_IN_PATTERNS
    
    MOV R7, #08H          ; R7: 8 bu?c
    
LIV_LOOP:
    ACALL TURN_OFF_ALL    ; T?t dèn tru?c
    
    ; Luu R7 vào RAM tru?c khi g?i MOVC A, @A+DPTR (d? A không b? ghi dè)
    MOV TEMP_R7, R7
    
    MOV A, #00H
    MOVC A, @A+DPTR       ; A = segment pattern
    MOV SEGMENT_PORT, A   ; Xu?t ra P0
    
    MOV SELECT_PORT, #0F7H ; Ch?n LED 3 (SN)
    ACALL DELAY_SHORT
    
    INC DPTR              ; Chuy?n sang mã ti?p theo
    
    MOV R7, TEMP_R7       ; L?y R7 t? RAM
    DJNZ R7, LIV_LOOP
    
    DJNZ R6, OUTER_LIV
    
    POP DPL
    POP DPH
    POP TEMP_R7
    POP TEMP_R6
    RET

;-------------------------------------
; HI?U ?NG 2: Ch?p t?t toàn b? 4 LED (Flash)
;-------------------------------------
EFFECT_FLASH:
    PUSH TEMP_R6        
    PUSH ACC
    
    MOV R6, #10H        ; 16 l?n ch?p t?t
    
FLASH_LOOP:
    ; 1. T?t h?t (Flash OFF)
    ACALL TURN_OFF_ALL
    ACALL DELAY_SHORT
    
    ; 2. Sáng h?t (Flash ON)
    MOV A, #07FH        ; Mã sáng h?t (a-g ON)
    MOV SEGMENT_PORT, A
    MOV SELECT_PORT, #00H ; Sáng h?t 4 LED (0000)
    ACALL DELAY_SHORT
    
    DJNZ R6, FLASH_LOOP
    
    POP ACC
    POP TEMP_R6
    RET

;-------------------------------------
; HI?U ?NG 3: D?ch chuy?n s? 8 sang trái (Shift Left)
;-------------------------------------
EFFECT_SHIFT_LEFT:
    PUSH TEMP_R5        ; R5 (Outer)
    PUSH TEMP_R7        ; R7 (Select Mask)
    PUSH ACC            
    PUSH TEMP_R4        ; R4 (Inner)
    
    MOV R5, #02H        ; R5: L?p 2 l?n
    
SHIFT_OUTER:
    ; Mã '8' (080H) 
    MOV A, #080H
    MOV SEGMENT_PORT, A
    
    MOV R7, #0F7H       ; R7: B?t d?u t? LED 3
    
    MOV R4, #04H        ; R4: Ð?m 4 bu?c d?ch chuy?n
    
SHIFT_INNER:
    ACALL TURN_OFF_ALL    ; T?t LED tru?c
    
    MOV SEGMENT_PORT, A   ; Hi?n th? s? 8
    MOV SELECT_PORT, R7   ; Ch?n LED hi?n t?i
    ACALL DELAY_SHORT
    
    ; D?ch Select Mask sang trái (F7 -> FB -> FD -> FE)
    MOV A, R7
    RL A
    MOV R7, A
    
    ; Inner Loop Control
    DJNZ R4, SHIFT_INNER ; L?p l?i
    
    ; Outer Loop Control
    DJNZ R5, SHIFT_OUTER ; L?p l?i
    
    POP TEMP_R4
    POP ACC
    POP TEMP_R7
    POP TEMP_R5
    RET

;-------------------------------------
; HI?U ?NG 4: Hi?n th? d?u g?ch ngang (-) và Quét
;-------------------------------------
EFFECT_DASH:
    PUSH TEMP_R5        ; R5 (Outer)
    PUSH TEMP_R7        ; R7 (Select Mask)
    PUSH ACC
    PUSH TEMP_R4        ; R4 (Inner scan)
    
    MOV R5, #0AH        ; R5: L?p 10 l?n hi?u ?ng
    
DASH_LOOP:
    ; Mã do?n ngang 'g' (0BFH: bit g=0)
    MOV A, #0BFH
    
    MOV R7, #0FEH       ; R7: Select LED 0
    
    MOV R4, #04H        ; R4: Ð?m 4 bu?c quét
    
DASH_SCAN_LOOP:
    ACALL TURN_OFF_ALL
    
    MOV SEGMENT_PORT, A ; Xu?t d?u g?ch ngang
    MOV SELECT_PORT, R7
    ACALL DELAY_1MS     
    
    ; D?ch Select Mask sang trái
    MOV A, R7
    RL A
    MOV R7, A
    
    ; Inner Loop Control
    DJNZ R4, DASH_SCAN_LOOP
    
    ACALL DELAY_SHORT   
    
    ; Outer Loop Control
    DJNZ R5, DASH_LOOP
    
    ACALL TURN_OFF_ALL
    
    POP TEMP_R4
    POP ACC
    POP TEMP_R7
    POP TEMP_R5
    RET
    
;-------------------------------------
; HI?U ?NG 5: Ð?m nhanh t? 0000 d?n 9999 (Count Up)
;-------------------------------------
EFFECT_COUNT_UP:
    PUSH TEMP_R6        ; R6: Outer loop counter
    PUSH ACC
    
    ; Kh?i t?o d?m v? 00:00
    MOV MM, #0
    MOV MN, #0
    MOV SS, #0
    MOV SN, #0
    
    MOV R6, #0A0H       ; Ð?m kho?ng 160 bu?c (d? nó không ch?y quá lâu)
    
COUNT_LOOP:
    ; Tang gi? l?p
    ACALL INCREMENT_TIME 
    
    ; Hi?n th? (Display Time s? quét 4 LED)
    ACALL DISPLAY_TIME
    
    DJNZ R6, COUNT_LOOP
    
    POP ACC
    POP TEMP_R6
    RET

END
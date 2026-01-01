; Ð?nh nghia các port
SEGMENT_PORT EQU P0     ; Port di?u khi?n các do?n LED
SELECT_PORT EQU P2     ; Port ch?n LED
; T?o 2 bi?n trong RAM n?i
LED7SEG DATA 30H       ; Ð?a ch? ô nh? ch?a v? trí c?a
                       ; do?n mu?n hi?n th?
VALUE DATA 31H         ; Ð?a ch? ô nh? ch?a giá tr? mu?n hi?n th?

ORG 0000H              ; Ði?m b?t d?u c?a chuong trình
JMP MAIN               ; Nh?y d?n chuong trình chính

ORG 0030H              ; B?t d?u t? d?a ch? 0030h
MAIN:
MOV LED7SEG, #0        ; kh?i t?o ; Ch?n led th? 0
MOV VALUE, #0          ; Ch?n giá tr? hi?n th? là 0
LOOP:
; Ch?n Led7SEG mu?n hi?n th? (Bu?c 1)
MOV A, LED7SEG         ; Ch?n led 7seg mu?n hi?n th?
RL A                   ; Shift left 2 l?n (n << 2)
RL A
MOV SELECT_PORT, A     ; Ch?n LED d?u tiên(bit th?p nh?t = 0)

; Ch?n mã tuong ?ng giá tr? mu?n hi?n th? (Bu?c 2)
MOV DPTR, #DIGIT_PATTERNS
MOV A, VALUE
MOVC A, @A+DPTR        ; L?y mã tuong ?ng
MOV SEGMENT_PORT, A    ; Xu?t ra port do?n LED
CALL DELAY_2MS         ; Delay 2ms d? luu hi?n th?

; C?p nh?t v? trí led hi?n th? và giá tr?
INC LED7SEG            ; Tang v? trí led7seg mu?n
                       ; hi?n th?
MOV A, LED7SEG
ANL A, #07H            ; Gi?i h?n giá tr? t? 0 d?n 7
MOV LED7SEG, A         ; Luu l?i giá tr? m?i

INC VALUE              ; Tang giá tr? mu?n hi?n th?
MOV A, VALUE
ANL A, #07H            ; Gi?i h?n giá tr? t? 0 d?n 7
MOV VALUE, A           ; Luu l?i giá tr? m?i

JMP LOOP               ; Vòng l?p d? gi? hi?n th?

; Delay kho?ng 2ms @12MHZ
DELAY_2MS:
MOV R2, #4             ; S? l?n l?p ngoài
D2_OUTER:
MOV R1, #250           ; S? l?n l?p trong
D2_INNER:
DJNZ R1, D2_INNER
DJNZ R2, D2_OUTER
RET

DIGIT_PATTERNS:
	DB 03Fh, 006h, 05Bh, 04Fh, 066h, 06Dh, 07Dh, 007h, 07Fh, 06Fh
	 END
	 

; *Luu ý*: Ðo?n mã này thi?u b?ng mã LED 7 do?n (DIGIT_PATTERNS)
; d? có th? biên d?ch và ch?y thành công.

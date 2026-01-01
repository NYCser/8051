; CHUONG TRINH NHAP NHAY LED P1.0 T=500ms DUNG TIMER 1
; Thach anh su dung: 12MHz => 1 chu ky may = 1us

    ORG 0000h
    LJMP MAIN

    ORG 0030h
MAIN:
    ; Khoi tao ban dau
    SETB P1.0           ; Tat LED ban dau (neu LED noi Anode chung)

LOOP:
    CPL P1.0            ; Dao trang thai LED tai chan P1.0
    ACALL DELAY_250MS   ; Goi ham tre 250ms
    SJMP LOOP           ; Lap lai vong lap vo han

; --- Chuong trinh con Delay 250ms dung Timer 1 ---
; Su dung Timer 1 o Che do 1 (16-bit)
; De co 250ms, ta can lap 5 lan moi lan 50ms (5 * 50ms = 250ms)
DELAY_250MS:
    MOV R7, #5          ; Su dung R7 de lap 5 lan
AGAIN:
    MOV TMOD, #10h      ; Timer 1, Che do 1 (16-bit)
    ; Nap gia tri cho 50ms (50000 xung): 65536 - 50000 = 15536 = 3CB0h
    MOV TH1, #3Ch
    MOV TL1, #0B0h
    SETB TR1            ; Khoi dong Timer 1

WAIT:
    JNB TF1, WAIT       ; Cho cho den khi Timer 1 tran (TF1=1)
    CLR TR1             ; Dung Timer 1
    CLR TF1             ; Xoa co tran
    DJNZ R7, AGAIN      ; Lap lai cho den khi du 5 lan (250ms)
    RET

    END                 ; Ket thuc chuong trinh
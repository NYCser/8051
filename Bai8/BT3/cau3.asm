; Dinh nghia cac port
SEGMENT_PORT EQU P0     ; Port dieu khien cac doan LED
SELECT_PORT  EQU P2     ; Port chon LED

; Tao 2 bien trong RAM noi
LED7SEG      DATA 30h   ; Dia chi o nho chua vi tri cua led 7 doan muon hien thi
VALUE        DATA 31h   ; Dia chi o nho chua gia tri muon hien thi

ORG 0000h               ; Diem bat dau cua chuong trinh
    JMP MAIN            ; Nhay den chuong trinh chinh

ORG 0030h               ; Bat dau tu dia chi 0030h
MAIN:
    ; Khoi tao
    MOV LED7SEG, #0     ; Chon led thu 0
    MOV VALUE, #0       ; Chon gia tri hien thi la 0

; Vong lap vo han
LOOP:
    ; Chon Led7seg muon hien thi (Buoc 1)
    MOV A, LED7SEG      ; Chon led 7seg muon hien thi
    RL  A               ; Shift left 2 lan (n << 2)
    RL  A
    MOV SELECT_PORT, A  ; Chon LED dau tien (bit thap nhat = 0)

    ; Chon ma tuong ung gia tri muon hien thi (Buoc 2)
    MOV DPTR, #DIGIT_PATTERNS ; Tro den bang ma
    MOV A, VALUE
    MOVC A, @A+DPTR     ; Lay ma tuong ung
    MOV SEGMENT_PORT, A ; Xuat ra port doan LED
    CALL DELAY_2MS      ; Delay 2ms de luu hien thi

    ; Cap nhat vi tri Led hien thi va gia tri hien thi
    INC LED7SEG         ; Tang vi tri led7seg muon hien thi
    MOV A, LED7SEG
    ANL A, #07h         ; Gioi han gia tri tu 0 den 7
    MOV LED7SEG, A      ; Luu lai gia tri moi

    INC VALUE           ; Tang gia tri muon hien thi
    MOV A, VALUE
    ANL A, #07h         ; Gioi han gia tri tu 0 den 7
    MOV VALUE, A        ; Luu lai gia tri moi

    JMP LOOP            ; Vong lap de giu hien thi

; Delay khoang 2ms @12MHz
DELAY_2MS:
    MOV R2, #4          ; So lan lap ngoai
D2_OUTER:
    MOV R1, #250        ; So lan lap trong
D2_INNER:
    DJNZ R1, D2_INNER
    DJNZ R2, D2_OUTER
    RET

; Bang ma cho cac chu so (LED Cathode chung)
DIGIT_PATTERNS:
    DB 03Fh, 006h, 05Bh, 04Fh, 066h, 06Dh, 07Dh, 007h, 07Fh, 06Fh

END                     ; Ket thuc chuong trinh
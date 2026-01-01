
    ORG 00H             ; Dia chi bat dau chuong trinh

BEGIN_ENTRY:
    MOV A, #01111111B   ; Khoi tao: Bit 7 muc thap (P2.7 tat), cac bit khac muc cao
    
MAIN_LOOP:
    MOV P1, A           ; Xuat gia tri trong A ra Port 2 de hien thi
    ACALL DELAY200MS    ; Goi chuong trinh con tao tre 200ms
    RR A                ; Xoay phai thanh ghi A (Dich bit 0 sang vi tri ben phai)
    SJMP MAIN_LOOP      ; Quay lai vong lap chinh

; --- CHUONG TRINH CON TAO TRE (DELAY) ---
DELAY200MS:
    PUSH 02H            ; Cat gia tri R2 vao Stack
    PUSH 01H            ; Cat gia tri R1 vao Stack
    MOV R2, #200        ; Vong lap ngoai (200 lan)
LAP2:
    MOV R1, #250        ; Vong lap trong (250 lan)
LAP1:
    NOP                 ; Lenh rong ton thoi gian
    NOP
    DJNZ R1, LAP1       ; Giam R1, neu khac 0 thi quay lai LAP1
    DJNZ R2, LAP2       ; Giam R2, neu khac 0 thi quay lai LAP2
    POP 01H             ; Lay lai gia tri R1 tu Stack
    POP 02H             ; Lay lai gia tri R2 tu Stack
    RET                 ; Quay ve noi goi ACALL

    END                 ; Ket thuc tap ma nguon
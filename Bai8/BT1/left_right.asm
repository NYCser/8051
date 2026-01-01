
    ORG 00H             ; Dia chi bat dau chuong trinh

BEGIN_ENTRY:
    MOV A, #11111110B   ; Khoi tao: Bit 0 muc thap (P2.0 sang), cac bit khac muc cao
    
MAIN_LOOP:
    MOV P1, A           ; Xuat gia tri trong A ra Port 2 de hien thi
    ACALL DELAY200MS    ; Goi chuong trinh con tao tre 200ms
    RL A                ; Xoay trai thanh ghi A (Dich bit 0 sang vi tri ke tiep)
    SJMP MAIN_LOOP      ; Quay lai vong lap chinh de tiep tuc

; --- CHUONG TRINH CON TAO TRE ---
DELAY200MS:
    PUSH 02H            ; Luu gia tri hien tai cua R2 vao Stack
    PUSH 01H            ; Luu gia tri hien tai cua R1 vao Stack
    MOV R2, #200        ; Vong lap ngoai (200 lan)
LAP2:
    MOV R1, #250        ; Vong lap trong (250 lan)
LAP1:
    NOP                 ; Lenh rong (tieu ton thoi gian)
    NOP
    DJNZ R1, LAP1       ; Giam R1, neu khac 0 thi tiep tuc LAP1
    DJNZ R2, LAP2       ; Giam R2, neu khac 0 thi tiep tuc LAP2
    POP 01H             ; Khoi phuc gia tri R1 tu Stack
    POP 02H             ; Khoi phuc gia tri R2 tu Stack
    RET                 ; Quay ve noi goi ACALL

    END                 ; Ket thuc tap ma nguon
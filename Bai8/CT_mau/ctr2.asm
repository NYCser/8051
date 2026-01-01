ORG 00h             ; Bat dau chuong trinh tai d/c 0

START:
    ; Khoi tao
    SETB P2.0           ; Tat LED ban dau
    SETB P3.0           ; Thiet lap P3.0 la input (nut bat)
    SETB P3.1           ; Thiet lap P3.1 la input (nut tat)

MAIN_LOOP:
    ; Kiem tra nut bat (P3.0)
    JB P3.0, CHECK_OFF  ; Neu P3.0 = 1 (chua nhan), kiem tra tiep nut tat
    
    CLR P2.0            ; Neu P3.0 = 0 (duoc nhan), bat LED
    SJMP MAIN_LOOP      ; Quay lai vong lap chinh

CHECK_OFF:
    ; Kiem tra nut tat (P3.1)
    JB P3.1, MAIN_LOOP  ; Neu P3.1 = 1 (chua nhan), quay lai kiem tra
    
    SETB P2.0           ; Neu P3.1 = 0 (duoc nhan), tat LED
    SJMP MAIN_LOOP      ; Quay lai vong lap chinh

    END                 ; Ket thuc chuong trinh
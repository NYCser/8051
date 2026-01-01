ORG 00h             ; Bat dau chuong trinh tai d/c 0

BEGIN_ENTRY:
    ; Thiet lap ban dau
    SETB P2.3           ; Dat P2.3 = 1 (tat Led vi LED noi anode chung)

MAIN_LOOP:
    CPL P2.3            ; Dao trang thai P2.3 de chop tat
    CALL DELAY1S        ; Goi chuong trinh con tao tre 1 giay
    SJMP MAIN_LOOP      ; Lap lai vong lap vo han

; --- Chuong trinh con Delay 1s ---
DELAY1S:
    MOV R3, #5          ; Lap lai 5 lan khoang tre 200ms de duoc 1s
S1BACK:
    CALL DELAY200ms     ; Goi tre 200ms
    DJNZ R3, S1BACK     ; Giam R3, neu chua bang 0 thi tiep tuc lap
    RET                 ; Tro ve chuong trinh chinh

; --- Chuong trinh con Delay ~200ms (Thach anh 12MHz) ---
DELAY200ms:
    MOV R2, #200        ; Khoi tao vong lap ngoai
LAP2:
    MOV R1, #200        ; Khoi tao vong lap trong
LAP1:
    NOP                 ; Cac lenh khong lam gi de tieu ton thoi gian
    NOP
    NOP
    DJNZ R1, LAP1       ; Lap vong lap trong
    DJNZ R2, LAP2       ; Lap vong lap ngoai
    RET                 ; Tro ve

    END                 ; Ket thuc chuong trinh
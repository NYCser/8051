    ORG 00H             ; Dia chi bat dau chuong trinh

MAIN:
    ; --- BUOC 1: GHI 8 BYTE DU LIEU VAO RAM NGOAI ---
    RAMLOC EQU 7FFAH    ; Dinh nghia dia chi bat dau cua SRAM ngoai
    COUNT  EQU 8        ; So luong byte can xu ly

    MOV DPTR, #RAMLOC   ; Tro DPTR vao dia chi SRAM ngoai
    MOV R3, #COUNT      ; Bien dem so lan lap (8 lan)
    MOV A, #01H         ; Gia tri khoi dau: 0000 0001 (nhi phan)

REP1: 
    MOVX @DPTR, A       ; Ghi gia tri trong A vao SRAM tai dia chi DPTR
    RL A                ; Xoay trai thanh ghi A (tao hieu ung LED chay)
    INC DPTR            ; Tang dia chi SRAM len 1
    DJNZ R3, REP1       ; Lap lai cho den khi ghi du 8 byte

    ; --- BUOC 2: DOC DU LIEU TU SRAM VA HIEN THI QUA P1 ---
    MOV DPTR, #RAMLOC   ; Dat lai DPTR ve dia chi bat dau
    MOV R3, #COUNT      ; Dat lai bien dem

REP2:
    MOVX A, @DPTR       ; Doc du lieu tu SRAM tai dia chi DPTR vao A
    MOV P1, A           ; Xuat gia tri vua doc ra Port 1 de hien thi
    CALL DELAY          ; Goi ham tre de kip quan sat LED
    INC DPTR            ; Tang dia chi SRAM len 1
    DJNZ R3, REP2       ; Lap lai cho den khi doc het 8 byte

    JMP MAIN            ; Quay lai bat dau (vong lap vo tan)


DELAY:
    MOV R1, #200        ; Vong lap ngoai
LAP1: 
    MOV R0, #200        ; Vong lap trong
LAP:
    NOP                 ; Khong lam gi (ton thoi gian)
    NOP
    DJNZ R0, LAP        ; Giam R0 den 0
    DJNZ R1, LAP1       ; Giam R1 den 0
    RET                 ; Quay tro ve noi goi ham
    
    END                 ; Ket thuc chuong trinh
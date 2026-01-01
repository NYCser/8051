

    ORG 0000H           ; Dia chi bat dau chuong trinh

    MOV DPTR, #TABLE    ; Tro thanh ghi DPTR vao dia chi cua bang TABLE

    ; Doc hang so thu nhat (Index 0)
    MOV A, #00H         ; Nap chi so offset = 0 vao thanh ghi A
    MOVC A, @A+DPTR     ; Lay du lieu tai ROM (A + DPTR), ket qua A = 0Ah
    MOV R0, A           ; Luu gia tri vao R0 (R0 = 10)

    ; Doc hang so thu hai (Index 1)
    MOV A, #01H         ; Nap chi so offset = 1 vao thanh ghi A
    MOVC A, @A+DPTR     ; Lay du lieu tai ROM (A + DPTR), ket qua A = 03h
    MOV R1, A           ; Luu gia tri vao R1 (R1 = 3)

 
    MOV A, R0           ; Dua so bi tru R0 vao thanh ghi A
    CLR C               ; Xoa co muon de phep tru chinh xac
    SUBB A, R1          ; Thuc hien phep tru: A = A - R1 = 10 - 3 = 7

    ; --- BUOC 3: XUAT KET QUA ---
    MOV P1, A           ; Xuat ket qua hieu (07h) ra Port 1

    SJMP $              ; Vong lap tai cho de dung chuong trinh

    ORG 0100H           ; Dat bang du lieu tai dia chi 0100h

TABLE:
    DB 0AH, 03H         ; Khai bao 2 hang so: 10 (0Ah) va 3 (03h)

    END                 ; Ket thuc chuong trinh
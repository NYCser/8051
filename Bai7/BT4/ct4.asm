

    ORG 0000H           ; Dia chi bat dau chuong trinh

    ; --- CHUONG TRINH CHINH ---
    MOV R0, #30H        ; Dung R0 lam con tro dia chi o nho 30H
    MOV A, #20          ; Nap so bi chia (20 thap phan = 14h) vao A
    MOV @R0, A          ; Luu 20 vao o nho 30H

    MOV R1, #31H        ; Dung R1 lam con tro dia chi o nho 31H
    MOV A, #6           ; Nap so chia (6 thap phan = 06h) vao A
    MOV @R1, A          ; Luu 6 vao o nho 31H

    CALL DIVIDE         ; Goi chuong trinh con thuc hien phep chia
    
    JMP $               ; Vong lap vo han de dung chuong trinh

DIVIDE: 
    MOV R0, #30H        ; Tro ve o nho 30H
    MOV A, @R0          ; Lay so bi chia vao thanh ghi A (A = 20)
    
    MOV R1, #31H        ; Tro ve o nho 31H
    MOV B, @R1          ; Lay so chia vao thanh ghi B (B = 6)
    
    DIV AB              ; Thuc hien phep chia A / B
                        ; Ket qua: A = Thuong so, B = So du
    
    MOV P1, A           ; Xuat thuong so ra Port 1
    MOV P2, B           ; Xuat so du ra Port 2
    
    RET                 ; Quay tro ve chuong trinh chinh
    
    END                 ; Ket thuc tap ma nguon
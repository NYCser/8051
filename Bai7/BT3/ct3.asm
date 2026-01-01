	ORG 0000H           ; Dia chi bat dau chuong trinh

    MOV 30H, #05H       ; Nap gia tri bat dau (n=5) vao o nho 30H
    
    ; --- KHOI TAO ---
    MOV R1, 30H         ; Dung R1 lam bien dem vong lap (R1 = 5)
    MOV R2, #00H        ; Dung R2 de luu tru tong tich luy (R2 = 0)
    CLR A               ; Xoa thanh ghi A ve 0

LOOP: 
    MOV A, R1           ; Dua gia tri bien dem vao A
    ADD A, R2           ; Cong gia tri tich luy hien tai vao A
    MOV R2, A           ; Cap nhat lai tong vao R2
    DJNZ R1, LOOP       ; Giam R1 di 1, neu R1 khac 0 thi quay lai LOOP
    
    ; --- SAU KHI CONG XONG (Ket qua R2 = 0Fh hoac 15 thap phan) ---
    
    MOV 40H, R2         ; Luu ket qua cuoi cung vao o nho 40H
    MOV P1, R2          ; Xuat ket qua ra Port 1 de hien thi LED

    JMP $               ; Dung chuong trinh tai day
        
    END                 ; Ket thuc tap ma nguon
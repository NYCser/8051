

    ORG 0000H           ; Ð?a ch? b?t d?u chuong trình
    MOV R0, #0AH        ; R0 = 10 (th?p phân)
    MOV R1, #05H        ; R1 = 5  (th?p phân)

    MOV A, R0           ; Chuy?n giá tr? R0 vào thanh ghi A
    ADD A, R1           ; A = A + R1 = 10 + 5 = 15 (0Fh)
    MOV P0, A           ; Xu?t k?t qu? t?ng ra Port 0


    MOV A, R0           ; Ðua R0 tr? l?i thanh ghi A
    CLR C               ; Xóa c? mu?n (d?m b?o phép tr? chính xác)
    SUBB A, R1          ; A = A - R1 - C = 10 - 5 = 5 (05h)
    MOV P1, A           ; Xu?t k?t qu? hi?u ra Port 1

   
    MOV A, R0           ; A = 10 (0Ah)
    MOV B, R1           ; B = 5  (05h)
    MUL AB              ; Nhân A v?i B (10 * 5 = 50, t?c 32h)
    MOV P2, A           ; P2 nh?n 8-bit th?p c?a tích (32h)
    MOV P3, B           ; P3 nh?n 8-bit cao c?a tích (00h)

    
    SJMP $              ; Vòng l?p vô h?n t?i ch? d? d?ng chuong trình
    END                 ; K?t thúc t?p mã ngu?n
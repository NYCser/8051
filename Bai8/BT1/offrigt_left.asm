;-----------------------------------------------------------
; CHUONG TRÌNH: LED T?T D?N T? TRÁI SANG PH?I (P2.7 -> P2.0)
; VI ÐI?U KHI?N: 8051 (PORT 2)
;-----------------------------------------------------------

ORG 0000H

BEGIN_ENTRY:
    MOV A, #00000000B   ; Ban d?u t?t c? 8 LED d?u SÁNG (m?c 0)
    MOV R1, #9          ; B? d?m 9 l?n (8 LED + 1 l?n reset)

MAIN_LOOP:
    DJNZ R1, OFF_LED_STEP 
    
  
    MOV P1, #11111111B  
    ACALL DELAY200MS
    SJMP BEGIN_ENTRY    

OFF_LED_STEP:
    MOV P1, A           
    ACALL DELAY200MS
    
  
    RR A                
    ORL A, #10000000B   

    
    SJMP MAIN_LOOP

;--- HÀM TR? (DELAY) 200MS ---
DELAY200MS:
    MOV R2, #200
LAP2:
    MOV R3, #250
LAP1:
    NOP
    NOP
    DJNZ R3, LAP1
    DJNZ R2, LAP2
    RET

END
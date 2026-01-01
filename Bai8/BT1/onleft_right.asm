ORG 0000H
MAIN:
        MOV A, #01111111B    
        MOV R0, #8        

NEXT_STEP:
        MOV P1, A         
        ACALL DELAY
        MOV R1, A         
        RR A           
        ANL A, R1          
        MOV P1 , A 
        DJNZ R0, NEXT_STEP
        SJMP MAIN          
DELAY:
        MOV R2, #200
DL2:
        MOV R1, #200
DL1:
        NOP
        NOP
        DJNZ R1, DL1
        DJNZ R2, DL2
        RET

        END
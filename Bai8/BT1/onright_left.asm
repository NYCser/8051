ORG 0000H

MAIN:
    MOV A, #11111110B    
    MOV R0, #8           

NEXT_STEP:
    MOV P1, A            
    ACALL DELAY
    MOV R1, A            
    RL A                 
    ANL A, R1            
    DJNZ R0, NEXT_STEP
    
    SJMP MAIN            

DELAY:
    MOV R2, #200
DL2:
    MOV R3, #200         
DL1:
    NOP
    NOP
    DJNZ R3, DL1         
    DJNZ R2, DL2
    RET

END

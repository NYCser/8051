        ORG 0000H
        SJMP  MAIN         

        ORG 0003H        
        JMP INT0_ISR     

        ORG 0013H         
        JMP INT1_ISR     
        ORG 0030H
MAIN:
        MOV P2, #0FFH     
        
        MOV IE, #10000101B 

       
        MOV TCON, #00000101B

HERE:   JMP HERE        
        

INT0_ISR:
        CLR P2.0           
        RETI

INT1_ISR:
        SETB P2.0          
        RETI

        END

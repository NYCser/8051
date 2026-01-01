
            ORG     0000H
            LJMP    MAIN          


            ORG     001BH         
            LJMP    TIMER1_ISR   


MAIN:
            
            MOV     P2, #0FFH        
            CLR     P2.0            

          
            MOV     R7, #0

            
            MOV     TMOD, #10H      

           
            MOV     TH1, #0x3C
            MOV     TL1, #0xB0

            
            MOV     IE, #88H        
         
            SETB    TR1

MAIN_LOOP:
            SJMP    MAIN_LOOP       


TIMER1_ISR:
            
            MOV     TH1, #0x3C
            MOV     TL1, #0xB0

          
            INC     R7

            
            MOV     A, R7
            CJNE    A, #60, SKIP_LED

       
            CPL     P2.0
           
            MOV     R7, #0

SKIP_LED:
            RETI                    

            END

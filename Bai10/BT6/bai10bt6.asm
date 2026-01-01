            ORG     0000H
            LJMP    MAIN           


            ORG     0003H          
            LJMP    INT0_ISR       
			
            ORG     0030H
MAIN:       
            MOV     P2, #00H       
            MOV     IE, #10000001B 

           
            SETB    IT0            
            MOV     R0, #00H       

HERE:       
            MOV     P2, R0         
            SJMP    HERE           

INT0_ISR:   
            INC     R0             
            RETI                   
            END

#include <REGX51.H>

#define SEGMENT_PORT P0    
#define SELECT_PORT P2     

// Bang ma cho LED 7 doan loai Cathode chung
unsigned char digit_patterns[] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 
    0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

unsigned int counter = 0;      // Bien dem gia tri tu 0-999
unsigned int refresh_count = 0; // Bien ho tro toc do dem

// Ham tao do tre ms
void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 123; j++);
}

void main(void) {
    unsigned char digit0, digit1, digit2;
    
    SEGMENT_PORT = 0x00; 
    SELECT_PORT = 0x00;  
    
    while (1) {
        // Tach so counter thanh 3 chu so rieng biet
        digit0 = counter % 10;            // Hang don vi
        digit1 = (counter / 10) % 10;     // Hang chuc
        digit2 = (counter / 100) % 10;    // Hang tram
        
        // Quet LED 1 (Hang don vi)
        SELECT_PORT = 0x00 << 2;          
        SEGMENT_PORT = digit_patterns[digit0];
        delay_ms(5);                      
        
        // Quet LED 2 (Hang chuc) 
        SELECT_PORT = 0x01 << 2;          
        SEGMENT_PORT = digit_patterns[digit1];
        delay_ms(5);
        
        // Quet LED 3 (Hang tram)
        SELECT_PORT = 0x02 << 2;          
        SEGMENT_PORT = digit_patterns[digit2];
        delay_ms(5);
        
        // Tang gia tri dem
        refresh_count++;
        if (refresh_count >= 1) {         
            refresh_count = 0;
            counter++;
            
            if (counter > 999) {          
                counter = 0;
            }
        }
    }
}
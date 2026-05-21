#include <LPC17xx.h>

#define BUZZER      (1<<0)
#define ADC_CHANNEL 1

void delay_ms(int ms) {
    int i, j;
    for(i = 0; i < ms; i++)
        for(j = 0; j < 6000; j++);
}

void ADC_Init(void) {
    LPC_SC->PCONP         |= (1<<12);          // Enable ADC peripheral clock
    LPC_PINCON->PINSEL1   &= ~(3<<16);         // Clear pin mode bits
    LPC_PINCON->PINSEL1   |= (1<<16);          // Set P0.24 as AD0.1
    LPC_ADC->ADCR          = (1<<ADC_CHANNEL)  // Select channel 1
                           | (5<<8)            // Clock divider
                           | (1<<21);          // Enable ADC
}

unsigned int ADC_Read(void) {
    LPC_ADC->ADCR &= ~(7<<24);
    LPC_ADC->ADCR |=  (1<<24);                 // Software trigger start
    while(!(LPC_ADC->ADGDR & (1U<<31)));       // Wait for DONE bit
    return ((LPC_ADC->ADGDR >> 4) & 0xFFF);   // Extract 12-bit result
}

void Buzzer_Init(void) { LPC_GPIO2->FIODIR |= BUZZER; }
void Buzzer_On(void)   { LPC_GPIO2->FIOSET  = BUZZER; }
void Buzzer_Off(void)  { LPC_GPIO2->FIOCLR  = BUZZER; }

int main(void) {
    unsigned int adc_value;
    ADC_Init();
    Buzzer_Init();

    while(1) {
        adc_value = ADC_Read();
        if(adc_value < 2000) {
            Buzzer_On();
        } else {
            Buzzer_Off();
        }
        delay_ms(200);
    }
}

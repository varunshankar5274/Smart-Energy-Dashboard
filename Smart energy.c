#include <lpc213x.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>  // for rand()
#define PI 3.14159265
void init_uart0(void);
void uart_send_string(const char* str);
void delay_ms(unsigned int ms);
float read_adc(void);
int main(void) {
    float VOLTAGE_RMS, TARIFF_RATE, total_kwh;
    int num_samples, i;
    float sum_of_squares, current_amps, current_rms, power_watts, total_cost;
    char data_buffer[100];
    VPBDIV = 0x01;          // PCLK = 12MHz
    VOLTAGE_RMS = 230.0f;
    TARIFF_RATE = 7.0f;
    total_kwh = 0.0f;
    num_samples = 300;
uart_send_string("System Ready...\r\n");
    while(1) {
        sum_of_squares = 0.0f;
        for(i = 0; i < num_samples; i++) {
            current_amps = read_adc();
            sum_of_squares += current_amps * current_amps;
        }
        current_rms = sqrt(sum_of_squares / (float)num_samples);
        power_watts = VOLTAGE_RMS * current_rms;
        total_kwh += (power_watts / 1000.0f) * (1.0f / 3600.0f); // W->kWh per second
        total_cost = total_kwh * TARIFF_RATE;

        // Using integers temporarily to avoid float issues in Keil
        sprintf(data_buffer,
            "Power: %d W\r\n"
            "Total kWh: %d\r\n"
            "Cost: %d Rs\r\n"
            "-------------------------\r\n",
            (int)power_watts,
            (int)(total_kwh*10000),   // multiply to show 4 decimals
(int)(total_cost*10000)
        );
        uart_send_string(data_buffer);

        delay_ms(1000);
    }
}
void init_uart0(void){
    PINSEL0 |= 0x00000005; // P0.0=TXD0, P0.1=RXD0
    U0LCR = 0x83;           // 8-bit, 1 stop, no parity, DLAB=1
    U0DLL = 78;             // 9600 baud @12MHz
    U0DLM = 0;
    U0LCR = 0x03;           // DLAB=0
}
void uart_send_string(const char* str){
    while(*str){
        while(!(U0LSR & 0x20)); // Wait for THR empty
        U0THR = *str++;
    }
}
void delay_ms(unsigned int ms){
    volatile unsigned int i,j;
for(i=0;i<ms;i++)
        for(j=0;j<4800;j++);
}
float read_adc(void){
    static float t = 0.0f;
    float current;
    // Sine wave 0-5A for simulation
    current = 2.5f + 2.5f * sin(2 * PI * t / 100.0f);
    t += 1.0f;
    if(t >= 100.0f) t = 0.0f;
    return current;






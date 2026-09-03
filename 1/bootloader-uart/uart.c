#include <stdint.h>

#define RCC_APB2ENR (*(volatile uint32_t *)0x40021018)
#define GPIOA_CRH (*(volatile uint32_t *)0x40010804)
#define USART1_SR (*(volatile uint32_t *)0x40013800)
#define USART1_DR (*(volatile uint32_t * )0x40013804)
#define USART1_BRR (*(volatile uint32_t *)0x40013808)
#define USART1_CR1 (*(volatile uint32_t *)0x4001380C)

void uart_init(void){
    RCC_APB2ENR |= (1<<2) | (1<<14);
    //pa9 = TX
    GPIOA_CRH &= ~(0xF<<4);
    GPIOA_CRH |= (0xB<<4);//altermate function of push-pull ,output

    //pa10 = RX
    GPIOA_CRH &= ~(0xF<<8);
    GPIOA_CRH |= (0x4<<8);//floating function ,input

    //cmd: sudo picocom -b 115200 /dev/ttyUSB0
/*
 * [0] 8MHz - Hello!
 * BRR = 0x0045  (十进制 69)
 * 系统时钟 = 8MHz
 * 波特率 = 115200
 */
    USART1_BRR = 0x0045;

    USART1_CR1 |= (1<<13)|(1<<3)|(1<<2);

    }

void uart_send(uint8_t c){
    while(!(USART1_SR & (1<<7)));
    USART1_DR =c;
}
void uart_sendstr(const char * str){
    while(*str){
        uart_send(*str++);
    }
    uart_send('\r');
    uart_send('\n');
}
uint8_t uart_recv(void){
    while(!(USART1_SR & (1<<5)));
    return (uint8_t)USART1_DR;
}

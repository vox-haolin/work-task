#include <stdint.h>
#define RCC_APB2ENR (*(volatile uint32_t *)0x40021018)
#define GPIOA_CRH (*(volatile uint32_t *)0x40010804)
#define GPIOA_ODR (*(volatile uint32_t *)0x4001080C)

static void delay(uint32_t n){while(n--);}

int main(void){
    RCC_APB2ENR |= (1<<2);
    GPIOA_CRH = 0x44444344;
    while(1){
        GPIOA_ODR &= ~(1<<10);
        delay(500000);
        GPIOA_ODR |= (1<<10);
        delay(500000);
    }
}

#include <stdint.h>
#define RCC_APB2ENR (*(volatile uint32_t *)0x40021018)
#define GPIOB_CRL (*(volatile uint32_t *)0x40010C00)
#define GPIOB_ODR (*(volatile uint32_t *)0x40010C0C)

static void delay(uint32_t n){while(n--);}

int main(void){
    RCC_APB2ENR |= (1<<3);
    GPIOB_CRL &= ~(0xF << 20);
    GPIOB_CRL |= (0x20<<20);
    while(1){
        GPIOB_ODR |= (1<<5);
        delay(500000);
        GPIOB_ODR &= ~(1<<5);
        delay(500000);
    }
}

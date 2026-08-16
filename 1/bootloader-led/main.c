#include <stdint.h>
#define SCB_VTOR (*(volatile uint32_t *)0xE000ED08)

void jump_to_app(uint32_t app_addr){
    uint32_t app_sp = *(volatile uint32_t *)app_addr;
    uint32_t app_pc = *(volatile uint32_t *)(app_addr +4);
    __asm volatile("cpsid i");
    SCB_VTOR = app_addr;
    __asm volatile ("msr msp, %0" : : "r"(app_sp));
    ((void(*)(void))app_pc)();
}

int main(void){
    jump_to_app(0x08008000);
    while(1){
    }
}

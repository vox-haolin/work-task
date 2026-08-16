#include <stdint.h>

// ============================================
// 寄存器定义
// ============================================
#define RCC_APB2ENR (*(volatile uint32_t *)0x40021018)
#define GPIOA_CRH   (*(volatile uint32_t *)0x40010804)
#define GPIOC_CRH   (*(volatile uint32_t *)0x40011004)
#define GPIOC_ODR   (*(volatile uint32_t *)0x4001100C)
#define USART1_SR   (*(volatile uint32_t *)0x40013800)
#define USART1_DR   (*(volatile uint32_t *)0x40013804)
#define USART1_BRR  (*(volatile uint32_t *)0x40013808)
#define USART1_CR1  (*(volatile uint32_t *)0x4001380C)

// ============================================
// 延时函数
// ============================================
static void delay(uint32_t n) {
    while(n--);
}

// ============================================
// 串口发送函数
// ============================================
void uart_send(char c) {
    while (!(USART1_SR & (1 << 7)));
    USART1_DR = c;
}

void uart_send_str(const char *str) {
    while (*str) {
        uart_send(*str++);
    }
}

// 发送数字
void uart_send_num(uint32_t num) {
    char buf[16];
    int i = 0;
    if (num == 0) {
        uart_send('0');
        return;
    }
    while (num > 0) {
        buf[i++] = '0' + (num % 10);
        num /= 10;
    }
    while (i > 0) {
        uart_send(buf[--i]);
    }
}

// ============================================
// 主函数 - 自动测试所有波特率
// ============================================
int main(void) {
    // 1. LED 初始化 (PC13) - 用于调试
    RCC_APB2ENR |= (1 << 4);
    GPIOC_CRH &= ~(0xF << 20);
    GPIOC_CRH |= (0x3 << 20);

    // 闪烁 3 次表示程序启动
    for(int i = 0; i < 3; i++) {
        GPIOC_ODR |= (1 << 13);
        delay(200000);
        GPIOC_ODR &= ~(1 << 13);
        delay(200000);
    }

    // 2. 串口初始化 (GPIO 配置)
    RCC_APB2ENR |= (1 << 2);   // GPIOA
    RCC_APB2ENR |= (1 << 14);  // USART1

    // PA9 (TX) - 复用推挽输出
    GPIOA_CRH &= ~(0xF << 4);
    GPIOA_CRH |= (0xB << 4);

    // PA10 (RX) - 浮空输入
    GPIOA_CRH &= ~(0xF << 8);
    GPIOA_CRH |= (0x4 << 8);

    // 使能 USART1 (先不设波特率)
    USART1_CR1 |= (1 << 13);  // UE
    USART1_CR1 |= (1 << 3);   // TE
    USART1_CR1 |= (1 << 2);   // RE

    // 3. 定义要测试的 BRR 值
    // 对应 8MHz 晶振的不同系统时钟
    uint32_t brr_values[] = {
        0x0045,  // 8MHz
        0x008B,  // 16MHz
        0x00D0,  // 24MHz
        0x0115,  // 32MHz
        0x0138,  // 36MHz
        0x015A,  // 40MHz
        0x01A0,  // 48MHz
        0x01E4,  // 56MHz
        0x022C,  // 64MHz
        0x0271   // 72MHz
    };

    const char *names[] = {
        "8MHz",
        "16MHz",
        "24MHz",
        "32MHz",
        "36MHz",
        "40MHz",
        "48MHz",
        "56MHz",
        "64MHz",
        "72MHz"
    };

    // 4. 循环测试
    while(1) {
        for(int i = 0; i < 10; i++) {
            // LED 快速闪烁表示正在测试
            GPIOC_ODR ^= (1 << 13);

            // 设置波特率
            USART1_BRR = brr_values[i];

            // 等待稳定
            delay(100000);

            // 发送测试信息
            uart_send_str("\r\n[");
            uart_send_num(i);
            uart_send_str("] ");
            uart_send_str(names[i]);
            uart_send_str(" - ");

            // 发送一些可识别的字符
            uart_send('H');
            uart_send('e');
            uart_send('l');
            uart_send('l');
            uart_send('o');
            uart_send('!');
            uart_send('\r');
            uart_send('\n');

            // 等待 1.5 秒
            delay(1000000);
        }
    }
}

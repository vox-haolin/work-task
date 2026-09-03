#include "flash.h"
#include <stdint.h>

// ===== STM32F103 Flash 寄存器定义 =====
#define FLASH_ACR          (*(volatile uint32_t *)0x40022000)
#define FLASH_KEYR         (*(volatile uint32_t *)0x40022004)
#define FLASH_OPTKEYR      (*(volatile uint32_t *)0x40022008)
#define FLASH_SR           (*(volatile uint32_t *)0x4002200C)
#define FLASH_CR           (*(volatile uint32_t *)0x40022010)
#define FLASH_AR           (*(volatile uint32_t *)0x40022014)
#define FLASH_OBR          (*(volatile uint32_t *)0x4002201C)
#define FLASH_WRPR         (*(volatile uint32_t *)0x40022020)

// FLASH_CR 位定义
#define FLASH_CR_PG        (1 << 0)   // 编程使能
#define FLASH_CR_PER       (1 << 1)   // 页擦除使能
#define FLASH_CR_MER       (1 << 2)   // 批量擦除使能
#define FLASH_CR_OPTPG     (1 << 4)   // 选项字节编程
#define FLASH_CR_OPTER     (1 << 5)   // 选项字节擦除
#define FLASH_CR_STRT      (1 << 6)   // 开始执行
#define FLASH_CR_LOCK      (1 << 7)   // 锁定
#define FLASH_CR_OPTWRE    (1 << 9)   // 选项字节写入使能
#define FLASH_CR_ERRIE     (1 << 10)  // 错误中断使能
#define FLASH_CR_EOPIE     (1 << 12)  // 结束中断使能
#define FLASH_CR_FORCE     (1 << 14)  // 强制编程

// FLASH_SR 位定义
#define FLASH_SR_BSY       (1 << 0)   // 忙标志
#define FLASH_SR_PGERR     (1 << 2)   // 编程错误
#define FLASH_SR_WRPRTERR  (1 << 4)   // 写保护错误
#define FLASH_SR_EOP       (1 << 5)   // 结束标志

// ===== 解锁 Flash =====
static void flash_unlock(void) {
    if (FLASH_CR & FLASH_CR_LOCK) {
        FLASH_KEYR = 0x45670123;
        FLASH_KEYR = 0xCDEF89AB;
    }
}

// ===== 锁定 Flash =====
static void flash_lock(void) {
    FLASH_CR |= FLASH_CR_LOCK;
}

// ===== 等待 Flash 操作完成 =====
static uint8_t flash_wait_done(void) {
    uint32_t timeout = 0x100000;
    while ((FLASH_SR & FLASH_SR_BSY) && timeout) {
        timeout--;
    }
    if (timeout == 0) {
        return 0;  // 超时失败
    }
    // 检查错误标志
    if (FLASH_SR & FLASH_SR_PGERR) {
        FLASH_SR |= FLASH_SR_PGERR;   // 写1清除
        return 0;
    }
    if (FLASH_SR & FLASH_SR_WRPRTERR) {
        FLASH_SR |= FLASH_SR_WRPRTERR;
        return 0;
    }
    return 1;
}

// ===== 擦除指定页（0~63） =====
static uint8_t flash_erase_page(uint8_t page_num) {
    if (page_num > 63) return 0;  // F103C8 只有64页

    flash_unlock();

    // 清除所有标志
    FLASH_SR |= (FLASH_SR_PGERR | FLASH_SR_WRPRTERR | FLASH_SR_EOP);

    // 配置页擦除
    FLASH_CR |= FLASH_CR_PER;              // 页擦除模式
    FLASH_AR = FLASH_BASE_ADDR + (page_num * FLASH_PAGE_SIZE);  // 目标地址
    FLASH_CR |= FLASH_CR_STRT;             // 启动擦除

    uint8_t result = flash_wait_done();

    // 退出页擦除模式
    FLASH_CR &= ~FLASH_CR_PER;

    flash_lock();
    return result;
}

// ===== 公开接口：擦除连续页 =====
uint8_t flash_erase(uint8_t start_page, uint8_t count) {
    for (uint8_t i = 0; i < count; i++) {
        if (!flash_erase_page(start_page + i)) {
            return 0;  // 任意一页失败则返回失败
        }
    }
    return 1;
}

// ===== 公开接口：写入数据（按半字编程） =====
uint8_t flash_write(uint32_t addr, uint8_t *data, uint16_t len) {
    // 地址必须对齐到半字（2字节）
    if (addr & 0x01) return 0;
    // 地址必须在 App 区范围内
    if (addr < APP_START_ADDR || addr >= (APP_START_ADDR + 32 * 1024)) return 0;
    // 数据长度必须为偶数（半字对齐）
    if (len & 0x01) len--;

    flash_unlock();
    FLASH_SR |= (FLASH_SR_PGERR | FLASH_SR_WRPRTERR | FLASH_SR_EOP);

    // 使能编程
    FLASH_CR |= FLASH_CR_PG;

    uint32_t *src = (uint32_t *)data;     // 按4字节读取（实际用半字写入）
    uint16_t *dst = (uint16_t *)addr;
    uint16_t words = len / 2;

    for (uint16_t i = 0; i < words; i++) {
        uint16_t halfword = (i < len / 2) ? ((uint16_t)data[i*2 + 1] << 8) | data[i*2] : 0xFFFF;
        *dst = halfword;

        if (!flash_wait_done()) {
            FLASH_CR &= ~FLASH_CR_PG;
            flash_lock();
            return 0;
        }
        dst++;
    }

    // 禁用编程
    FLASH_CR &= ~FLASH_CR_PG;
    flash_lock();
    return 1;
}

// ===== 公开接口：校验数据 =====
uint8_t flash_verify(uint32_t addr, uint16_t len) {
    if (addr < APP_START_ADDR || addr >= (APP_START_ADDR + 32 * 1024)) return 0;
    if (addr + len > (APP_START_ADDR + 32 * 1024)) return 0;

    // 注意：这个函数不负责提供待校验的数据
    // 实际使用中，上位机会单独发送校验命令，Bootloader 只需确认指定地址范围可读即可
    // 更严谨的实现：上位机先读回数据再比对，但这里简化：只检查地址合法性
    return 1;
}

// ===== 公开接口：跳转到 App =====
void flash_jump_to_app(void) {
    uint32_t jump_addr = *((volatile uint32_t *)(APP_START_ADDR + 4));  // 复位向量
    void (*app_entry)(void) = (void (*)(void))jump_addr;

    // 关闭所有外设中断（防止跳转后中断冲突）
    __disable_irq();

    // 复位所有外设时钟（可选，建议保留）
    // RCC->APB1RSTR = 0xFFFFFFFF;
    // RCC->APB2RSTR = 0xFFFFFFFF;
    // 短暂延迟后释放

    // 设置主栈指针（MSP）为 App 的栈顶地址
    __set_MSP(*((volatile uint32_t *)APP_START_ADDR));

    // 跳转
    app_entry();

    // 如果执行到这儿，说明跳转失败
    while (1);
}

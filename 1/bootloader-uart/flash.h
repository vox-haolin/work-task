#ifndef FLASH_H

#define FLASH_H

#include <stdint.h>

uint8_t flash_erase(uint8_t start_sector, uint8_t count);

uint8_t flash_write(uint32_t addr, uint8_t *data, uint16_t len);

uint8_t flash_verify(uint32_t addr, uint16_t len);

void    flash_jump_to_app(void);

#endif

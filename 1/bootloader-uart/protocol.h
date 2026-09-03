#ifndef PROTOCOL_H
#define PROTOCOL_H

#define CMD_PING 0x01
#define CMD_ERASE 0x02
#define CMD_WRITE 0x03
#define CMD_VERIFY 0x04
#define CMD_JUMP 0x05
#define APP_START_ADDR 0x08008000UL
#define MAX_DATE_LEN 240

void protocol_init(void);
void protocol_feed(uint8_t byte);


#endif

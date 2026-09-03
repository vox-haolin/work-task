/*
#include "protocol.h"
#include "uart.h"
#include "flash.h"
#include <stdint.h>

static uint8_t rx_buf[256];
static uint8_t rx_len,rx_idx;
typedef enum {WAIT_HEAD1,WAIT_HEAD2,WAIT_CMD,
    WAIT_LEN,WAIT_DATA,WAIT_CRC
}rx_state_t ;

static rx_state_t state;
uint8_t crc8(int8_t *buf,uint8_t len){
    uint8_t crc=0x00;



 }
*/

 #include "protocol.h"

 #include "uart.h"

 #include "flash.h"

 static uint8_t rx_buf[256];

 static uint8_t rx_len, rx_idx;

 typedef enum { WAIT_HEAD1, WAIT_HEAD2, WAIT_CMD, WAIT_LEN, WAIT_DATA, WAIT_CRC } rx_state_t;

 static rx_state_t state;

 uint8_t crc8(uint8_t *buf, uint8_t len){

     uint8_t crc = 0x00;

     for(uint8_t i = 0; i < len; i++){

         crc ^= buf[i];

         for(uint8_t j = 0; j < 8; j++){

             if(crc & 0x80) crc = (crc << 1) ^ 0x07;

             else           crc <<= 1;

         }

     }

     return crc;

 }

 static void send_ack(uint8_t cmd, uint8_t ok){

     uint8_t f[5] = {0xAA, 0x55, (uint8_t)(ok ? (0x80|cmd) : (0x90|cmd)), 0x00, 0x00};

     f[4] = crc8(&f[2], 2);

     for(uint8_t i = 0; i < 5; i++) uart_send(f[i]);

 }

 static void execute_cmd(uint8_t cmd, uint8_t *data, uint8_t len){

     switch(cmd){

         case CMD_PING:

             send_ack(CMD_PING, 1);

             break;

         case CMD_ERASE: {

             uint8_t start = data[0], cnt = data[1];

             send_ack(CMD_ERASE, flash_erase(start, cnt));

             break;

         }

         case CMD_WRITE: {

             uint32_t addr = (data[0]<<24)|(data[1]<<16)|(data[2]<<8)|data[3];

             send_ack(CMD_WRITE, flash_write(addr, &data[4], len-4));

             break;

         }

         case CMD_VERIFY: {

             uint32_t addr = (data[0]<<24)|(data[1]<<16)|(data[2]<<8)|data[3];

             uint16_t n = (data[4]<<8)|data[5];

             send_ack(CMD_VERIFY, flash_verify(addr, n));

             break;

         }

         case CMD_JUMP:

             send_ack(CMD_JUMP, 1);

             flash_jump_to_app();

             break;

         default:

             send_ack(cmd, 0);

             break;

     }

 }

 void protocol_init(void){ state = WAIT_HEAD1; }

 void protocol_feed(uint8_t byte){

     switch(state){

         case WAIT_HEAD1:

             if(byte == 0xAA) state = WAIT_HEAD2;

             break;

         case WAIT_HEAD2:

             state = (byte == 0x55) ? WAIT_CMD : WAIT_HEAD1;

             break;

         case WAIT_CMD:

             rx_buf[0] = byte; state = WAIT_LEN;

             break;

         case WAIT_LEN:

             rx_buf[1] = byte; rx_len = byte; rx_idx = 0;

             state = (byte > MAX_DATA_LEN) ? WAIT_HEAD1 : WAIT_DATA;

             break;

         case WAIT_DATA:

             rx_buf[2 + rx_idx++] = byte;

             if(rx_idx >= rx_len) state = WAIT_CRC;

             break;

         case WAIT_CRC:

             if(crc8(rx_buf, 2 + rx_len) == byte)

                 execute_cmd(rx_buf[0], &rx_buf[2], rx_len);

             state = WAIT_HEAD1;

             break;

     }

 }

#include "uart.h"
#include "protocol.h"

int main(void){

    uart_init();

    protocol_init();

    while(1){

        if(uart_data_available()){

            protocol_feed(uart_recv());

        }

    }

}

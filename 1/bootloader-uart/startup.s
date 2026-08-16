.syntax unified
.cpu cortex-m3
.thumb
.global Reset_Handler
.section .isr_vector , "a" , %progbits
.word _estack
.word Reset_Handler
.section .text
.thumb_func
.type Reset_Handler , %function
Reset_Handler:
    bl main
    b .

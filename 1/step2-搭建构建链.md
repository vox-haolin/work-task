The SRAM start address is 0x2000 0000.  

写bootloader和app,主要写.ld和main.c  
startup.s都一样  

bootloader就是一个启动自检系统，和电脑的BIOS一样，进行程序的自我检查  
起始地址是0x08000000  
而app就是需要的程序代码，地址从0x08008000开始
GPIOA的时钟使能在0x40021018（1<<2）处，使能  

引脚（8-15）高八位，需要从GPIOA——CRH处控制，输入输出（mode），开漏推挽（cnf）  
引脚（0-7）低八位，从GPIOA——CHL控制  
输出引脚的高低电平，从GPIOA——ODR控制，0=低电平，1=高电平 

GPIOA——CRH ： 0x40010804   
GPIOA——CHL : 0x40010800  
GPIOA——ODR : 0x4001080C

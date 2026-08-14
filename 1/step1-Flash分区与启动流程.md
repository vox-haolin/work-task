    STM32F103C8T6
    Flash内存地址从0x0800 0000开始一直到0x0801 FFFF
    system memory ：0x1FFF F000 -0x1FFF F2FF
    boot0=0 : flash memory
    boot1=0,boo0=1 : system memory
    

```mermaid
graph TB
  subgraph mapping
    0x08000000-->Flash_start-->0-31page
    0x08008000-->app_start  -->32-127page
  end  
```

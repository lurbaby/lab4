#include <stdint.h>

extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;
extern uint32_t _estack;

extern int main(void);
extern void SysTick_Handler(void);
extern void TIM2_IRQHandler(void);
extern void TIM3_IRQHandler(void);

void Reset_Handler(void) {
    uint32_t *data_rom = &_sidata;
    uint32_t *data_ram = &_sdata;
    
    while (data_ram < &_edata) {
        *data_ram++ = *data_rom++;
    }
    
    uint32_t *bss = &_sbss;
    while (bss < &_ebss) {
        *bss++ = 0;
    }
    
    main();
    while (1);
}

void Default_Handler(void) {
    while (1);
}

__attribute__((section(".isr_vector")))
const void (*VectorTable[])(void) = {
    (const void (*)(void))&_estack,
    Reset_Handler,
    Default_Handler, // NMI
    Default_Handler, // HardFault
    Default_Handler, // MemManage
    Default_Handler, // BusFault
    Default_Handler, // UsageFault
    0, 0, 0, 0,      // Reserved
    Default_Handler, // SVC
    Default_Handler, // DebugMon
    0,               // Reserved
    Default_Handler, // PendSV
    SysTick_Handler, // SysTick
    
    // External Interrupts
    Default_Handler, // WWDG (16)
    Default_Handler, // PVD (17)
    Default_Handler, // TAMP_STAMP (18)
    Default_Handler, // RTC_WKUP (19)
    Default_Handler, // FLASH (20)
    Default_Handler, // RCC (21)
    Default_Handler, // EXTI0 (22)
    Default_Handler, // EXTI1 (23)
    Default_Handler, // EXTI2 (24)
    Default_Handler, // EXTI3 (25)
    Default_Handler, // EXTI4 (26)
    Default_Handler, // DMA1_Stream0 (27)
    Default_Handler, // DMA1_Stream1 (28)
    Default_Handler, // DMA1_Stream2 (29)
    Default_Handler, // DMA1_Stream3 (30)
    Default_Handler, // DMA1_Stream4 (31)
    Default_Handler, // DMA1_Stream5 (32)
    Default_Handler, // DMA1_Stream6 (33)
    Default_Handler, // ADC (34)
    Default_Handler, // CAN1_TX (35)
    Default_Handler, // CAN1_RX0 (36)
    Default_Handler, // CAN1_RX1 (37)
    Default_Handler, // CAN1_SCE (38)
    Default_Handler, // EXTI9_5 (39)
    Default_Handler, // TIM1_BRK_TIM9 (40)
    Default_Handler, // TIM1_UP_TIM10 (41)
    Default_Handler, // TIM1_TRG_COM_TIM11 (42)
    Default_Handler, // TIM1_CC (43)
    TIM2_IRQHandler, // TIM2 (44)
    TIM3_IRQHandler  // TIM3 (45)
};

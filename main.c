#include "stm32f4xx.h"

// ---------------------------------------------------------
// Регістри SysTick для відліку часу
// ---------------------------------------------------------
typedef struct {
    __IO uint32_t CTRL;
    __IO uint32_t LOAD;
    __IO uint32_t VAL;
    __IO uint32_t CALIB;
} SysTick_TypeDef;

#define SysTick_BASE (0xE000E010UL)
#define SysTick      ((SysTick_TypeDef *)SysTick_BASE)

volatile uint32_t msTicks = 0;
volatile uint32_t tim2_count = 0;
volatile uint32_t tim3_count = 0;

void SysTick_Handler(void) {
    msTicks++;
}

void SysTick_Init(uint32_t ticks) {
    SysTick->LOAD = ticks - 1;
    SysTick->VAL = 0;
    SysTick->CTRL = 7;
}

uint32_t get_tick(void) {
    return msTicks;
}

// ---------------------------------------------------------
// Обробники переривань таймерів
// ---------------------------------------------------------

void TIM2_IRQHandler(void) {
    if (TIM2->SR & TIM_SR_UIF) {
        TIM2->SR &= ~TIM_SR_UIF;
        tim2_count++;
        
        if (GPIOC->ODR & (1UL << 13)) {
            GPIOC->BSRR = (1UL << (13 + 16));
        } else {
            GPIOC->BSRR = (1UL << 13);
        }
    }
}

void TIM3_IRQHandler(void) {
    if (TIM3->SR & TIM_SR_UIF) {
        TIM3->SR &= ~TIM_SR_UIF;
        tim3_count++;
        
        if (GPIOA->ODR & (1UL << 0)) {
            GPIOA->BSRR = (1UL << (0 + 16));
        } else {
            GPIOA->BSRR = (1UL << 0);
        }
    }
}

// ---------------------------------------------------------
// Допоміжні функції USART
// ---------------------------------------------------------

void uart_send_char(char c) {
    while (!(USART2->SR & USART_SR_TXE));
    USART2->DR = c;
}

void uart_send_string(const char* s) {
    while (*s) uart_send_char(*s++);
}

void uart_send_num(uint32_t num) {
    char buf[10];
    int i = 0;
    if (num == 0) {
        uart_send_char('0');
        return;
    }
    while (num > 0) {
        buf[i++] = (num % 10) + '0';
        num /= 10;
    }
    while (i > 0) {
        uart_send_char(buf[--i]);
    }
}

// ---------------------------------------------------------
// Головна функція
// ---------------------------------------------------------

int main(void) {
    /* 1. Тактування */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOCEN;
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN | RCC_APB1ENR_TIM3EN | RCC_APB1ENR_USART2EN;

    /* 2. SysTick */
    SysTick_Init(16000000 / 1000);

    /* 3. GPIO */
    GPIOC->MODER &= ~(3UL << (13 * 2)); 
    GPIOC->MODER |= (1UL << (13 * 2));  
    GPIOA->MODER &= ~(3UL << (0 * 2));
    GPIOA->MODER |= (1UL << (0 * 2));

    // UART2 (PA2 TX)
    GPIOA->MODER &= ~(3UL << (2 * 2));
    GPIOA->MODER |= (2UL << (2 * 2));
    GPIOA->AFR[0] &= ~(0xFUL << (2 * 4)); 
    GPIOA->AFR[0] |= (7UL << (2 * 4));

    /* 4. USART2 (9600 бод) */
    USART2->BRR = 0x0683;
    USART2->CR1 = USART_CR1_UE | USART_CR1_TE;

    /* 5. Налаштування таймерів */
    TIM2->PSC = 1600 - 1; // 10kHz
    TIM2->ARR = 100 - 1;  // 10ms interrupt (100Hz toggles)
    TIM2->DIER |= TIM_DIER_UIE;
    TIM2->CR1 |= TIM_CR1_CEN;

    TIM3->PSC = 1600 - 1; // 10kHz
    TIM3->ARR = 200 - 1;  // 20ms interrupt (50Hz toggles)
    TIM3->DIER |= TIM_DIER_UIE;
    TIM3->CR1 |= TIM_CR1_CEN;

    /* 6. NVIC */
    NVIC->ISER[0] |= (1UL << 28) | (1UL << 29);

    uint32_t last_report = 0;

    while (1) {
        if (get_tick() - last_report >= 1000) {
            last_report = get_tick();
            
            // Розрахунок частоти: частота = кількість перемикань / 2
            uint32_t f2 = tim2_count / 2;
            uint32_t f3 = tim3_count / 2;
            
            uart_send_string("TIM2 (PC13): ");
            uart_send_num(f2);
            uart_send_string(" Hz | TIM3 (PA0): ");
            uart_send_num(f3);
            uart_send_string(" Hz\r\n");
            
            tim2_count = 0;
            tim3_count = 0;
        }
    }
}

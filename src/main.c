#include "stm32f4xx_hal.h"
#include "../inc/ws2812.h"

/* On the Nucleo-F401RE, the user LED LD2 is connected to PA5. */
#define LED_PORT  GPIOA
#define LED_PIN   GPIO_PIN_5

static void SystemClock_Config(void);
static void GPIO_Init(void);
static void Error_Handler(void);

int main(void) {
    HAL_Init();
    SystemClock_Config();
    GPIO_Init();
    ws2812_init();

    
    uint8_t r, g, b;
    r = 20;
    g = b = 0;
    while (1) {
        ws2812_set(0, r, g, b);
        ws2812_set(1, b, r, g);
        ws2812_set(2, g, b, r);

        ws2812_show();
        uint8_t gold = g;
        g = r;
        r = b;
        b = gold;

        HAL_Delay(500);
    }
}

/*
 * Clock config for Nucleo-F401RE: HSE 8 MHz from MCO of ST-LINK,
 * PLL up to 84 MHz SYSCLK (max for F401RE).
 */
static void SystemClock_Config(void) {
    RCC_OscInitTypeDef osc = {0};
    RCC_ClkInitTypeDef clk = {0};

    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

    osc.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    osc.HSEState       = RCC_HSE_BYPASS;   /* MCO from ST-LINK */
    osc.PLL.PLLState   = RCC_PLL_ON;
    osc.PLL.PLLSource  = RCC_PLLSOURCE_HSE;
    osc.PLL.PLLM       = 8;
    osc.PLL.PLLN       = 336;
    osc.PLL.PLLP       = RCC_PLLP_DIV4;    /* 8/8 * 336 / 4 = 84 MHz */
    osc.PLL.PLLQ       = 7;
    if (HAL_RCC_OscConfig(&osc) != HAL_OK) Error_Handler();

    clk.ClockType      = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                       | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    clk.SYSCLKSource   = RCC_SYSCLKSOURCE_PLLCLK;
    clk.AHBCLKDivider  = RCC_SYSCLK_DIV1;
    clk.APB1CLKDivider = RCC_HCLK_DIV2;    /* APB1 max 42 MHz */
    clk.APB2CLKDivider = RCC_HCLK_DIV1;    /* APB2 max 84 MHz */
    if (HAL_RCC_ClockConfig(&clk, FLASH_LATENCY_2) != HAL_OK) Error_Handler();
}

static void GPIO_Init(void) {
    GPIO_InitTypeDef g = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();

    g.Pin   = LED_PIN;
    g.Mode  = GPIO_MODE_OUTPUT_PP;
    g.Pull  = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(LED_PORT, &g);
}

static void Error_Handler(void) {
    __disable_irq();
    while (1) { }
}

/* HAL needs SysTick at 1 kHz for HAL_Delay */
void SysTick_Handler(void) {
    HAL_IncTick();
}

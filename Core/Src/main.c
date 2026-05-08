/**
 * ============================================================
 *  主程序 — 机械臂控制系统
 *  STM32F411CEU6, HAL, HSI 16MHz → 96MHz
 *
 *  @外设分配
 *    TIM1: 微秒延时 (motor_delay_us)
 *    TIM2: 电机 PWM CH1=PA0, CH2=PA1
 *    TIM3: 电机 PWM CH1=PA6
 *    USART1: ESP8266 + 调试 (PA9=TX, PA10=RX)
 *    USART2: 预留 (PA2, PA3)
 *    USART6: 预留 (PA11, PA12)
 * ============================================================
 */

#include "main.h"
#include "tim.h"
#include "gpio.h"
#include "Delay.h"
#include "Motors.h"
#include "Key.h"
#include "usart.h"
#include "ESP8266.h"

static void SystemClock_Config(void);

int main(void)
{
	HAL_Init();
	SystemClock_Config();
	Delay_Init();           /* DWT 周期计数器, 提前于所有模块 */

	MX_GPIO_Init();         /* CubeMX 静态 GPIO  */
	MX_TIM1_Init();         /* TIM1 微秒延时      */
	Motor_Init();           /* 电机 GPIO + PWM    */
	Key_Init();             /* 按键 B12/B13       */
	MX_USART1_UART_Init();  /* USART1 PA9/PA10    */
	ESP8266_Init();         /* Wi-Fi AT 初始化    */

	while (1)
	{
	}
}

/* ================================================================
 *  时钟配置
 *  HSI 16MHz → PLL 96MHz
 *  HCLK=96MHz, APB1=48MHz(定时器×2=96MHz), APB2=96MHz
 *
 *  若改用 HSE 25MHz: PLLM=25, PLLN=200, PLLP=2 → 100MHz
 *  则 PWM PSC 需改为 100-1
 * ================================================================ */

static void SystemClock_Config(void)
{
	RCC_OscInitTypeDef RCC_OscInitStruct = {0};
	RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

	__HAL_RCC_PWR_CLK_ENABLE();
	__HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

	RCC_OscInitStruct.OscillatorType      = RCC_OSCILLATORTYPE_HSI;
	RCC_OscInitStruct.HSIState            = RCC_HSI_ON;
	RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
	RCC_OscInitStruct.PLL.PLLState        = RCC_PLL_ON;
	RCC_OscInitStruct.PLL.PLLSource       = RCC_PLLSOURCE_HSI;
	RCC_OscInitStruct.PLL.PLLM            = 16;
	RCC_OscInitStruct.PLL.PLLN            = 192;
	RCC_OscInitStruct.PLL.PLLP            = RCC_PLLP_DIV2;
	RCC_OscInitStruct.PLL.PLLQ            = 4;
	HAL_RCC_OscConfig(&RCC_OscInitStruct);

	RCC_ClkInitStruct.ClockType      = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
	                                 | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
	RCC_ClkInitStruct.SYSCLKSource   = RCC_SYSCLKSOURCE_PLLCLK;
	RCC_ClkInitStruct.AHBCLKDivider  = RCC_SYSCLK_DIV1;
	RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
	RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
	HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3);

	SystemCoreClockUpdate();
}

/* HAL 滴答回调（TIM1 提供时基） */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if (htim->Instance == TIM1)
		HAL_IncTick();
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line) { }
#endif

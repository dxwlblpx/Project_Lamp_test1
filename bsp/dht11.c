#include "main.h"
#include "dht11.h"

// 切换为输出
static void DHT11_SetOutput(void)
{
    GPIO_InitTypeDef gpio = {0};
    gpio.Pin = GPIO_PIN_1;
    gpio.Mode = GPIO_MODE_OUTPUT_PP;
    gpio.Pull = GPIO_PULLUP;
    gpio.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &gpio);
}
// 切换为输入（上拉）
static void DHT11_SetInput(void)
{
    GPIO_InitTypeDef gpio = {0};
    gpio.Pin = GPIO_PIN_1;
    gpio.Mode = GPIO_MODE_INPUT;
    gpio.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOA, &gpio);
}

uint8_t DHT11_Read(uint8_t *temp, uint8_t *humi)
{
    uint8_t buf[5] = {0};        //初始化
    uint8_t i, j;

    // 1. 主机发起：拉低至少 18ms
    DHT11_SetOutput();
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_RESET);
    HAL_Delay(20);   // 20ms，HAL_Delay 是 ms 级，够用

    // 2. 释放总线，拉高
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_SET);
    delay_us(30);    // 20~40µs，用微秒延时

    // 3. 切换为输入
    DHT11_SetInput();

    // 4. 等 DHT11 响应：先等它拉低（80µs），再等它拉高（80µs）
    if (DHT11_Wait(0, 100) != 0) return 1;  // 等低电平超时，失败
    if (DHT11_Wait(1, 100) != 0) return 1;  // 等高电平超时，失败
    if (DHT11_Wait(0, 100) != 0) return 1;  // 等数据开始低电平

    // 5. 读 40 位（5 字节）
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 8; j++) {
            // 每个 bit 先有 50µs 低电平，然后高电平长度区分 0/1
            if (DHT11_Wait(1, 100) != 0) return 2;  // 等高电平开始
            delay_us(40);                   // 高电平持续 26~28µs 是 0，70µs 是 1
            if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_1) == GPIO_PIN_SET) {
                buf[i] |= (1 << (7 - j));           // 还是高 → 1
            }
            // 等这个 bit 的高电平结束
            if (DHT11_Wait(0, 100) != 0) return 2;
        }
    }

    // 6. 校验
    if ((uint8_t)(buf[0] + buf[1] + buf[2] + buf[3]) != buf[4]) return 3;

    *humi = buf[0];
    *temp = buf[2];
    return 0;
}

// 等待指定电平，超时返回 1
static uint8_t DHT11_Wait(uint8_t level, uint16_t timeout_us)
{
    while (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_1) != level) {
        if (--timeout_us == 0) return 1;
        delay_us(1);
    }
    return 0;
}

void delay_us(uint32_t us)
{
    uint32_t start = DWT->CYCCNT;
    uint32_t ticks = us * (SystemCoreClock / 1000000);
    while ((DWT->CYCCNT - start) < ticks);
}

//DWT使能
void DWT_Init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;  // 允许访问 DWT
    DWT->CYCCNT = 0;                                  // 计数器清零
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;              // 启动周期计数器
}

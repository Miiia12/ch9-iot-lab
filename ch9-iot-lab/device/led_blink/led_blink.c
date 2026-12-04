/*
 * led_blink.c -- BearPi-HM Nano 第 1 章实验：LED 闪烁 + 串口日志
 *
 * 功能：
 *   1. 初始化 GPIO2 为用户 LED 输出；
 *   2. 以 500 ms 周期闪烁，串口每次翻转打印一条日志；
 *   3. 演示“改一行代码 -> 重新编译 -> 重新烧录 -> 观察现象”的闭环。
 *
 * 说明：
 *   - BearPi-HM Nano 的用户 LED 默认接 GPIO2，具体以板卡原理图为准；
 *   - 若板载 LED 为低电平点亮，交换 LED_ON 与 LED_OFF 的取值；
 *   - hi_gpio_set_ouput_val 为 Hi3861 SDK 的原生拼写，不是笔误。
 */

#include <stdio.h>
#include <unistd.h>

#include "ohos_init.h"
#include "cmsis_os2.h"
#include "hi_gpio.h"
#include "hi_io.h"

#define LED_GPIO_IDX     HI_GPIO_IDX_2
#define LED_GPIO_FUNC    HI_IO_NAME_GPIO_2

/* 若 LED 低电平点亮，改为 LED_ON = HI_GPIO_VALUE0 / LED_OFF = HI_GPIO_VALUE1 */
#define LED_ON           HI_GPIO_VALUE1
#define LED_OFF          HI_GPIO_VALUE0

/* 第 38 页实验：把 500000 改成 1000000，观察闪烁变慢 */
#define BLINK_PERIOD_US  1000000

static void LedTask(void *arg)
{
    (void)arg;
    hi_u32 level = LED_OFF;

    hi_gpio_init();
    hi_io_set_func(LED_GPIO_FUNC, HI_IO_FUNC_GPIO_2_GPIO);
    hi_gpio_set_dir(LED_GPIO_IDX, HI_GPIO_DIR_OUT);

    printf("[led] task started, gpio=%d, period=%d us\r\n",
           LED_GPIO_IDX, BLINK_PERIOD_US);
    printf("[led] group=G01 build=blink_1s_v1\r\n");

    while (1) {
        level = (level == LED_ON) ? LED_OFF : LED_ON;
        hi_gpio_set_ouput_val(LED_GPIO_IDX, level);
        printf("[led] level=%d\r\n", level);
        usleep(BLINK_PERIOD_US);
    }
}

static void LedEntry(void)
{
    osThreadAttr_t attr = {0};

    attr.name = "LedTask";
    attr.attr_bits = 0U;
    attr.cb_mem = NULL;
    attr.cb_size = 0U;
    attr.stack_mem = NULL;
    attr.stack_size = 4096;
    attr.priority = 25;

    if (osThreadNew((osThreadFunc_t)LedTask, NULL, &attr) == NULL) {
        printf("[led] failed to create LedTask\r\n");
    }
}

APP_FEATURE_INIT(LedEntry);

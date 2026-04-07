#include "main.h"
#include "delay.h"
#include "milis.h"
#include "uart1.h"
#include <stdbool.h>
#include <stdio.h>
#include <stm8s.h>

#define ECHO_PORT GPIOD
#define ECHO_PIN GPIO_PIN_4
#define TRIG_PORT GPIOB
#define TRIG_PIN GPIO_PIN_6

void init(void) {
    CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV1); // taktovani MCU na 16MHz

    GPIO_Init(LED_PORT, LED_PIN, GPIO_MODE_OUT_PP_LOW_SLOW);
    GPIO_Init(TRIG_PORT, TRIG_PIN, GPIO_MODE_OUT_PP_LOW_SLOW);
    GPIO_Init(ECHO_PORT, ECHO_PIN, GPIO_MODE_IN_FL_NO_IT);

    init_milis();
    init_uart1();

    TIM2_TimeBaseInit(TIM2_PRESCALER_16, 0xFFFF);
    TIM2_Cmd(ENABLE);
}
uint16_t get_echo_time(void) {

    uint16_t time1_rise = 0;
    uint16_t time2_fall = 0;
    uint32_t time = milis(); // pamatuju si čas kdy byla funkce zavolána

    // trigger pulse
    HIGH(TRIG);
    delay_us(12);
    LOW(TRIG);

    // čekám na náběžnou hranu
    while (READ(ECHO) == 0) {
        if (milis() - time > 65) {
            return 0; // pokud funkce trvá déle než 65.535 ms vrátím 0
        }
    }

    time1_rise = TIM2_GetCounter();

    // čekám na sestupnou hranu
    while (READ(ECHO) == 1)
        if (milis() - time > 65) {
            return 1;
        }
    time2_fall = TIM2_GetCounter();

    return time2_fall - time1_rise;
}
uint32_t time = 0;
uint16_t time1_rise = 0;
uint16_t time2_fall = 0;
uint16_t time_echo = 0;
uint16_t length = 0;

int main(void) {

    init();

    while (1) {
        if (milis() - time > 1000) {
            time = milis();

            time_echo = get_echo_time();

            length = ((uint32_t)343 * time_echo + 1000) / 2000;

            printf("echo-time: %u; length: %u mm \n", time_echo, length);
        }
    }
}

/*-------------------------------  Assert -----------------------------------*/
#include "__assert__.h"

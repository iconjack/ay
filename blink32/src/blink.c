
#include <stdio.h>
#include <esp_random.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/rmt_tx.h"
#include "led_strip.h"
#include "esp_log.h"

#define LED          GPIO_NUM_2          // on-module LED on GPIO2
#define USER_BUTTON  GPIO_NUM_0  // user button on GPIO0
#define LED_STRIP    GPIO_NUM_16
#define LED_COUNT    1

void set_led(int led_state)   // 0 or 1
{
    gpio_set_level(LED, led_state);
}

void app_main(void)
{
    led_strip_handle_t strip;
    uint8_t color[3];

    // configure on-board LED  (not the NeoPixel)
    gpio_reset_pin(LED);
    gpio_set_direction(LED, GPIO_MODE_OUTPUT);
    
    // configure user button
    gpio_reset_pin(USER_BUTTON);
    gpio_set_direction(USER_BUTTON, GPIO_MODE_INPUT);
    gpio_set_pull_mode(USER_BUTTON, GPIO_PULLUP_ONLY);

    led_strip_config_t strip_cfg = {
        .strip_gpio_num = LED_STRIP,
        .max_leds = LED_COUNT,
        .led_model = LED_MODEL_WS2812,
        .color_component_format = LED_STRIP_COLOR_COMPONENT_FMT_GRB,
        .flags.invert_out = false,
    };

    led_strip_rmt_config_t rmt_cfg = {
        .clk_src = RMT_CLK_SRC_DEFAULT,
        .resolution_hz = 10000000,
        .mem_block_symbols = 64,
        .flags.with_dma = false,
    };

    ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_cfg, &rmt_cfg, &strip));

    while (1) {
        color[0] = (uint8_t) esp_random();
        color[1] = (uint8_t) esp_random();
        color[2] = (uint8_t) esp_random();

        led_strip_set_pixel(strip, 0, color[0], color[1], color[2]);
        led_strip_refresh(strip);

        //  wait for user button press
        while (gpio_get_level(USER_BUTTON) == 1) {
            vTaskDelay(pdMS_TO_TICKS(10));
        }
        
        //  wait for user button release
        while (gpio_get_level(USER_BUTTON) == 0) {
            vTaskDelay(pdMS_TO_TICKS(10));
        }
    }
}

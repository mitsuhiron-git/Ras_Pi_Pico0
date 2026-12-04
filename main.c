#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"

float read_onboard_temperature() {
    const float conversion_factor = 3.3f / (1 << 12);
    uint16_t raw = adc_read();
    float voltage = raw * conversion_factor;
    return 27.0f - (voltage - 0.706f) / 0.001721f;
}

int main() {
    stdio_init_all();

    const uint LED_PIN = PICO_DEFAULT_LED_PIN;
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    adc_init();
    adc_set_temp_sensor_enabled(true);
    adc_select_input(4);

    int interval_ms = 500;
    bool led_enabled = true;
    bool led_state = false;
    absolute_time_t next_toggle = make_timeout_time_ms(interval_ms);

    while (true) {
        int ch = getchar_timeout_us(0);
        if (ch != PICO_ERROR_TIMEOUT) {
            switch (ch) {
                case '1':
                    led_enabled = true;
                    interval_ms = 100;
                    printf("\r\n[CMD] Mode 1: Fast (100ms)\r\n");
                    break;
                case '2':
                    led_enabled = true;
                    interval_ms = 500;
                    printf("\r\n[CMD] Mode 2: Normal (500ms)\r\n");
                    break;
                case '0':
                    led_enabled = false;
                    gpio_put(LED_PIN, 0);
                    printf("\r\n[CMD] Mode 0: OFF\r\n");
                    break;
                case 't':
                    printf("\r\n[TEMP] %.2f C\r\n", read_onboard_temperature());
                    break;
                case 's':
                    printf("\r\n[STATUS] LED:%s (%dms) | Temp:%.2fC | Up:%lus\r\n",
                           led_enabled ? "ON" : "OFF",
                           interval_ms,
                           read_onboard_temperature(),
                           (unsigned long)(to_ms_since_boot(get_absolute_time()) / 1000));
                    break;
            }
        }

        if (led_enabled && time_reached(next_toggle)) {
            led_state = !led_state;
            gpio_put(LED_PIN, led_state);
            next_toggle = make_timeout_time_ms(interval_ms);
        }
    }
}

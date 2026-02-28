#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"

#define BUTTON_GPIO GPIO_NUM_34
#define LED_GPIO    GPIO_NUM_25

#define DEBOUNCE_DELAY_MS 30

static const char *TAG = "BUTTON_DEBOUNCE";

void app_main(void)
{
    // ---------------- BUTTON CONFIG ----------------
    gpio_config_t btn_config = {
        .pin_bit_mask = (1ULL << BUTTON_GPIO),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,  // External pull-down used
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&btn_config);

    // ---------------- LED CONFIG ----------------
    gpio_set_direction(LED_GPIO, GPIO_MODE_OUTPUT);

    int press_count = 0;
    bool last_state = 0;

    while (1)
    {
        bool current_state = gpio_get_level(BUTTON_GPIO);

        // Detect rising edge (button press)
        if (current_state == 1 && last_state == 0)
        {
            // Debounce delay
            vTaskDelay(pdMS_TO_TICKS(DEBOUNCE_DELAY_MS));

            // Check again after delay
            if (gpio_get_level(BUTTON_GPIO) == 1)
            {
                press_count++;
                gpio_set_level(LED_GPIO, 1);

                ESP_LOGI(TAG, "Valid Press Count: %d", press_count);

                // Wait until button is released
                while (gpio_get_level(BUTTON_GPIO) == 1)
                {
                    vTaskDelay(pdMS_TO_TICKS(10));
                }

                gpio_set_level(LED_GPIO, 0);
            }
        }

        last_state = current_state;

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
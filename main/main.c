//#include <stdio.h>

#include "iot_button.h"
#include "button_gpio.h"

#include "esp_log.h"
static const char *TAG = "BUTTON_EXAMPLE";

static void button_single_click_cb(void *arg, void *usr_data)
{
    ESP_LOGI(TAG, "Короткое нажатие!");
}

static void button_long_press_cb(void *arg, void *usr_data)
{
    ESP_LOGI(TAG, "Длинное нажатие (удержание) обнаружено!");
}

static void button_final_count_cb(void *arg, void *usr_data)
{
    // Получаем финальное количество нажатий в серии
    uint8_t total_clicks = iot_button_get_repeat(arg);

    if (total_clicks >= 2) {
        ESP_LOGI(TAG, "Команда для серии из %d кликов", total_clicks);
    }

}

void app_main(void)
{
    ESP_LOGI(TAG, "Начало выполнения программы");

    const button_config_t btn_cfg = {
        .long_press_time = 800,
        .short_press_time = 300,
    };

    const button_gpio_config_t gpio_cfg = {
        .gpio_num = 13,
        .active_level = 0,
    };

    button_handle_t btn_handle = NULL;
    esp_err_t err = iot_button_new_gpio_device(&btn_cfg, &gpio_cfg, &btn_handle);

    if (err == ESP_OK && btn_handle != NULL) {
       ESP_LOGI(TAG, "Кнопка v2.0 успешно создана");
    }

    iot_button_register_cb(btn_handle, BUTTON_SINGLE_CLICK, NULL, button_single_click_cb, NULL);

    iot_button_register_cb(btn_handle, BUTTON_LONG_PRESS_START, NULL,button_long_press_cb, NULL);

    iot_button_register_cb(btn_handle, BUTTON_PRESS_REPEAT_DONE, NULL, button_final_count_cb, NULL);
}

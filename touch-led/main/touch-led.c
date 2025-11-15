#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/touch_sens.h"     // Nueva API de touch
#include "esp_log.h"
#include "esp_timer.h"
#include "esp_random.h"

#define TOUCH_PAD   TOUCH_PAD_NUM0   // T0 = GPIO4
#define LED_PIN     2                // LED externo

static const char* TAG = "REACTION_GAME";

void app_main(void)
{
    // Configurar LED
    gpio_reset_pin(LED_PIN);
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);

    // Configurar Touch
    touch_sens_init();
    touch_sens_config(TOUCH_PAD, 0); // Umbral inicial 0

    uint16_t valor_base, valor, umbral;

    vTaskDelay(pdMS_TO_TICKS(500));
    touch_sens_read(TOUCH_PAD, &valor_base);
    ESP_LOGI(TAG, "Valor base: %d", valor_base);

    umbral = valor_base * 0.7; // Sensibilidad

    while (1)
    {
        // Espera aleatoria antes de encender LED
        int espera = (esp_random() % 3000) + 2000; // 2 a 5 segundos
        ESP_LOGI(TAG, "Prepárate... LED encenderá en %d ms", espera);
        vTaskDelay(pdMS_TO_TICKS(espera));

        // Prender LED → inicio de prueba
        gpio_set_level(LED_PIN, 1);
        int64_t start_time = esp_timer_get_time(); // tiempo en microsegundos
        ESP_LOGI(TAG, "¡LED encendido! Toca el pin lo más rápido posible...");

        // Esperar a toque
        do {
            touch_sens_read(TOUCH_PAD, &valor);
            vTaskDelay(pdMS_TO_TICKS(1));
        } while (valor >= umbral);

        int64_t end_time = esp_timer_get_time();
        gpio_set_level(LED_PIN, 0); // Apaga LED

        double tiempo_reaccion = (end_time - start_time) / 1000.0; // ms
        ESP_LOGI(TAG, "¡Tocado! Tiempo de reacción: %.2f ms", tiempo_reaccion);

        // Espera antes de la siguiente ronda
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

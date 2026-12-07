#include "pico/stdlib.h"
#include <stdio.h>

#include "FreeRTOS.h"
#include "task.h"

#ifndef PICO_DEFAULT_LED_PIN
#define PICO_DEFAULT_LED_PIN 25
#endif

static void blink_task(void *arg) {
  (void)arg;
  gpio_init(PICO_DEFAULT_LED_PIN);
  gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);

  for (;;) {
    gpio_xor_mask(1U << PICO_DEFAULT_LED_PIN);
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

static void hello_task(void *arg) {
  (void)arg;
  uint32_t n = 0;

  for (;;) {
    printf("[core %u] FreeRTOS alive, tick=%lu, n=%lu\n", get_core_num(),
           (unsigned long)xTaskGetTickCount(), (unsigned long)n++);
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

int main(void) {
  stdio_init_all();

  xTaskCreate(blink_task, "blink", configMINIMAL_STACK_SIZE, NULL,
              tskIDLE_PRIORITY + 1, NULL);
  xTaskCreate(hello_task, "hello", 1024, NULL, tskIDLE_PRIORITY + 1, NULL);

  vTaskStartScheduler();

  /* Should never get here */
  for (;;) {
  }
}

/* ---- FreeRTOS hooks ---- */

void vApplicationMallocFailedHook(void) { panic("FreeRTOS: malloc failed"); }

void vApplicationStackOverflowHook(TaskHandle_t task, char *name) {
  (void)task;
  panic("FreeRTOS: stack overflow in %s", name);
}


#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

volatile int counter = 0;
volatile int result = 0;

__attribute__((noinline))
int calculate(int value)
{
    int multiplier = 2;
    int output = value * multiplier;

    return output;
}

void app_main(void)
{
    printf("GDB Debugging Laboratory\n");

    while (1)
    {
        counter++;

        result = calculate(counter);

        printf("Counter: %d | Result: %d\n",
               counter, result);

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

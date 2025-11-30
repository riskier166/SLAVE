#include "definitions.h"

void setups();
static void IRAM_ATTR timerISR(void *arg);

// Servo Stepper Functions
void IRAM_ATTR handler(void *arg);
int setangle(int desired_angle);

extern "C" void app_main()
{
    setups();
    while (1)
    {
        if (timer.interruptAvailable())
        {
            Step.setDuty(angle);
            //setangle(angle);
            
            // UART ESP32 Recibir mensaje
            message_length = uart_esp.available();
            if (message_length)
            {
                uart_esp.read(message, message_length);
                message[message_length] = '\0';
                sscanf(message, "%d", &angle);
            }
            // UART ESP32 Enviar mensaje
            int mensaje = sprintf(response, "%.2f\n", velocity);
            uart_esp.write(response, mensaje);
        }
    }
}

static void IRAM_ATTR timerISR(void *arg)
{
    timer.setInterrupt();
}

void setups()
{
    esp_task_wdt_deinit();
    vTaskDelay(pdMS_TO_TICKS(1000));

    // Setup Stepper PWM
    Step.setup(step_pin, pwm_channel, &stepper_timer);
    Dir.setup(dir_pin, GPO);

    // Setup while Timer
    timer.setup(timerISR, "MainTimer");
    timer.startPeriodic(dt_us);
}

void IRAM_ATTR handler(void *arg)
{
    step_count++;
}

int setangle(int desired_angle)
{
    int direction = 0;
    if (desired_angle > 0)
        direction = 1;
    else if (desired_angle < 0)
        direction = 0, desired_angle = -desired_angle;
    Dir.set(direction);
    step = (desired_angle / 360.0) * 200; // 1.8 degrees per step
    Step.setDuty(90);
    if (step_count >= step)
    {
        Step.setDuty(0);
        step_count = 0;
        step = 0;
        angle = 0;
    }
    return 0;
}
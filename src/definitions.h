#ifndef __DEFINITIONS_H__
#define __DEFINITIONS_H__

#include <stdio.h>
#include <SimplePWM.h>
#include <SimpleGPIO.h>
#include <SimpleADC.h>
#include <SimpleTimer.h> 
#include <SimpleUART.h>
#include <esp_timer.h>
#include <esp_task_wdt.h>

//Stepper Stuff
SimplePWM Step;SimpleGPIO Dir;
const uint8_t step_pin = 19, dir_pin = 18; const uint8_t pwm_channel = 1;
TimerConfig stepper_timer{
    .timer = LEDC_TIMER_0, 
    .frequency = 1000, // 30kHz
    .bit_resolution = LEDC_TIMER_10_BIT, 
    .mode = LEDC_LOW_SPEED_MODE 
};
// Servo-Stepper stuff
int direccion,step, angle, step_count = 0;

// while Timer Stuff
SimpleTimer timer;
bool flag = false;
uint64_t dt_us = 10000; // 10 ms

// UART communication ESP-ESP stuff 
uint8_t TX_RX[] = {17, 16}; // TX, RX
SimpleUART uart_esp(9600,UART_NUM_2,TX_RX[0],TX_RX[1]);
uint8_t message_length_esps;
uint8_t message_length;
char message[128],response[128];
int read_bytes;
float velocity;


#endif // __DEFINITIONS_H__
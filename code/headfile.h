#ifndef _headfile_h
#define _headfile_h

#include "RTE_Components.h" // Component selection
#include "main.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "stdio.h"
#include "string.h"
#include "stdlib.h"
#include "OLED.h"

#define MPU6050_ADDR (0x69 << 1)
#define WHO_AM_I_REG 0x75
#define PWR_MGMT_1_REG 0x6B
#define SMPLRT_DIV_REG 0x19
#define CONFIG_REG 0x1A
#define GYRO_CONFIG_REG 0x1B
#define ACCEL_CONFIG_REG 0x1C

extern uint8_t car_ciallo[1], car_state[20], coin_num, openmv[5], move_flag, coin_Flag,
	RED_PD2, RED_PD0, RED_PC11, RED_PA8, RED_PB5, RED_PB4, RED_PB3, RED_PD7, start_Flag,
	changering_Flag, coinnumok_Flag, car_mode;
extern float output, angle, Pwm, place, speed, place_last, car_kp, kp;
extern int leftSpeed, rightSpeed, car_speed;
extern I2C_HandleTypeDef hi2c1;
extern int16_t Gyro_Z_RAW;

void bluetooth_rx(void);
void bluetooth_tx(void);
void openmv_rx(void);
void PWMA_SET(int value_pwm);
void PWMB_SET(int value_pwm);
void PWM_Duoji(int value_pwm);
void voice_led(void);
void red_detect(void);
HAL_StatusTypeDef MPU6050_Init(void);
void MPU6050_Read_Gyro(void);
int PositionPID(void);
void pid_turnright(void);
void pid_turnleft(void);
void Get_Motor_Speed(void);
int getTIMx_DetaCnt(TIM_HandleTypeDef *htim);
void change_ring(void);

#endif
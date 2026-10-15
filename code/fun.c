#include"headfile.h"

uint8_t car_ciallo[1] ,car_state[20] ,openmv[5] ,coin_num = 0
,RED_PD2 = 0 ,RED_PD0 = 0 ,RED_PC11 = 0 ,RED_PA8 = 0 ,start_Flag = 1 ,RED_PB5 = 0 ,RED_PB4 = 0 ,RED_PB3 = 0 ,RED_PD7 = 0
,hundred_Flag = 0 ,coin_Flag = 0 ,give_Bbeginangle = 1 ,give_Abeginangle = 1 ,changering_Flag = 0 
,coinnumok_Flag = 1 ,pidturnrightok_Flag = 0 ,pidturnleftok_Flag = 0 ,Flag = 0 ,car_mode;
int16_t Gyro_Z_RAW = 0;
int detal_x ,img_center_x = 160 ,tx = 0 ,i = 0 ;
float kp = 0.3 ,ki = 0.001 ,kd = 0.5 ,car_kp = 5 ,car_ki = 0 ,car_kd = 2 ,turn_kp = 0.36 ,turn_ki = 0 ,turn_kd = 0 ,speed = 0 ,place_last = 0 ;
float error, lastError, output;
float iout = 0 ,angle = 0 ,deviation = 0 ,Begin_Bias ,Pwm = 0 ,place = 0;
I2C_HandleTypeDef* hi2c_MPU6050 = &hi2c1;
int leftSpeed ,rightSpeed ,car_speed = 30;
double lastshuchu , shuchu = 1500 ,last_shuchu = 1500 ,arr[100] ,sum = 0;


void bluetooth_rx(void)  
{
	HAL_UART_Receive_IT(&huart1 ,(uint8_t*)car_ciallo ,1);
}

void openmv_rx(void)
{
	HAL_UART_Receive_IT(&huart2 ,(uint8_t*)openmv ,sizeof(openmv));
}


void bluetooth_tx(void)
{
	int tx_speed1 ,tx_speed2 ,tx_place1 ,tx_place2 ,i = 0 ,j = 0 ,m ,k ;
	char arr_speed[10] ,arr_place[10];

	if(tx%3 == 0)
	{
		for(j = 0 ; j < 20 ; j++)
			car_state[j] = '\0';
		car_state[0] = 's';
		car_state[1] = 'p';
		car_state[2] = 'e';
		car_state[3] = 'e';
		car_state[4] = 'd';
		car_state[5] = ':';
		tx_speed1 = speed * 100;
		tx_speed2 = tx_speed1;
		while(tx_speed1 != 0)
		{
			tx_speed1 /= 10;
			i++;
			m = i - 1;
		}
		while(i--)
		{
			arr_speed[i] = tx_speed2 % 10 + '0';
			tx_speed2 /= 10;
		}
		car_state[6] = arr_speed[m-3];
		car_state[7] = arr_speed[m-2];
		car_state[8] = '.';
		car_state[9] = arr_speed[m-1];
		car_state[10] = arr_speed[m];
		car_state[11] = 'c';
		car_state[12] = 'm';
		car_state[13] = '/';
		car_state[14] = 's';
		HAL_UART_Transmit_IT(&huart1 ,car_state ,sizeof(car_state));
	}
	
	if(tx%3 == 1)
	{
		for(j = 0 ; j < 20 ; j++)
			car_state[j] = '\0';
		car_state[0] = 'p';
		car_state[1] = 'l';
		car_state[2] = 'a';
		car_state[3] = 'c';
		car_state[4] = 'e';
		car_state[5] = ':';
		tx_place1 = place * 100;
		tx_place2 = tx_place1;
		while(tx_place1 != 0)
		{
			tx_place1 /= 10;
			i++;
			m = i - 1;
		}
		while(i--)
		{
			arr_place[i] = tx_place2 % 10 + '0';
			tx_place2 /= 10;
		}
		car_state[6] = arr_place[m-5];
		car_state[7] = arr_place[m-4];
		car_state[8] = arr_place[m-3];
		car_state[9] = arr_place[m-2];
		car_state[11] = arr_place[m-1];
		car_state[12] = arr_place[m];
		car_state[10] = '.';
		car_state[13] = 'c';
		car_state[14] = 'm';
		HAL_UART_Transmit_IT(&huart1 ,car_state ,sizeof(car_state));
	}
	
	if(tx%3 == 2)
	{
		for(j = 0 ; j < 20 ; j++)
			car_state[j] = '\0';
		car_state[0] = 'c';
		car_state[1] = 'o';
		car_state[2] = 'i';
		car_state[3] = 'n';
		car_state[4] = ':';
		car_state[5] = coin_num % 10 + '0';
		HAL_UART_Transmit_IT(&huart1 ,car_state ,sizeof(car_state));
	}
}

void PWMA_SET(int value_pwm)
{
	if(value_pwm >= 0)
	{
		HAL_GPIO_WritePin(GPIOD ,GPIO_PIN_12 ,1);//in1
		HAL_GPIO_WritePin(GPIOD ,GPIO_PIN_13 ,0);//in2
		__HAL_TIM_SetCompare(&htim3 ,TIM_CHANNEL_1 ,value_pwm);

	}
	else if(value_pwm < 0)
	{
		HAL_GPIO_WritePin(GPIOD ,GPIO_PIN_12 ,0);//in1
		HAL_GPIO_WritePin(GPIOD ,GPIO_PIN_13 ,1);//in2
		__HAL_TIM_SetCompare(&htim3 ,TIM_CHANNEL_1 ,-value_pwm);
	}
}

void PWMB_SET(int value_pwm)
{
	if(value_pwm >= 0)
	{
		HAL_GPIO_WritePin(GPIOD ,GPIO_PIN_14 ,1);//in3
		HAL_GPIO_WritePin(GPIOD ,GPIO_PIN_15 ,0);//in4
		__HAL_TIM_SetCompare(&htim1 ,TIM_CHANNEL_2 ,value_pwm);

	}
	else if(value_pwm < 0)
	{
		HAL_GPIO_WritePin(GPIOD ,GPIO_PIN_14 ,0);//in3
		HAL_GPIO_WritePin(GPIOD ,GPIO_PIN_15 ,1);//in4
		__HAL_TIM_SetCompare(&htim1 ,TIM_CHANNEL_2 ,-value_pwm);
	}
}

void PWM_Duoji(int value_pwm)
{
	__HAL_TIM_SetCompare(&htim2 ,TIM_CHANNEL_3 ,value_pwm);
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if(huart->Instance == USART1)
	{
		if(car_ciallo[0] == 0x00)//stop
		{
			start_Flag = 1;
			angle = 0;
		}
		else if(car_ciallo[0] == 0x03)//mode1
		{
			coin_num = 0;
			start_Flag = 0;
			car_mode = 1;
			angle = 0;
		}
		else if(car_ciallo[0] == 0x01)//mode2
		{
			coin_num = 0;
			start_Flag = 0;
			car_mode = 2;
		}
		else if(car_ciallo[0] == 0x02)//coin
			coin_num++;
		bluetooth_rx();
	}
	if(huart->Instance == USART2)
	{
		if(openmv[0] == '@' && openmv[4] == '!')
		{
			int number = (int)(openmv[1]-'0')*100 + (int)(openmv[2]-'0')*10 +(int)(openmv[3]-'0');
			if(number != 0)
			{
				
				detal_x = number - img_center_x;
				lastError = error;
				error = detal_x;
				float pout = error * kp;
				float dout = (error - lastError) * kd;
				iout += error * ki;
				output = pout + dout + iout;
				shuchu += output;
				
				
//				arr[i] = shuchu ;
//				i++;
//				if(i == 9)
//				{
//					for(int j = 9; j >= 0 ; j--) 
//					{
//						for(i = 9; i >= 0; i--)
//						{
//							if(arr[i] > arr[i + 1]) 
//							{
//								double k = arr[i];
//								arr[i] = arr[i + 1];
//								arr[i + 1] = k;
//							}	
//						}
//					}
//					shuchu = arr[5];
//					i = 0;
//					if(shuchu >= 2500)
//						shuchu = 2500;
//					else if(shuchu <= 500)
//						shuchu = 500;
//					PWM_Duoji(shuchu);
//				}
				
//				

//				shuchu = 0.7 * shuchu + 0.3 * last_shuchu;
//				int i = 0;
//					int new_value;
//					new_value = shuchu;
//					if(shuchu != new_value)
//					{
//						i++;
//						if(i > 5000)
//						{
//							i = 0;
//							shuchu = new_value;
//						}
////						else
////							i = 0;
//					}
//					if(shuchu >= 2500)
//						shuchu = 2500;
//					else if(shuchu <= 500)
//						shuchu = 500;
//					PWM_Duoji(shuchu);
//				last_shuchu = shuchu;

				
				
				
				shuchu = 0.62 * shuchu + 0.38 * last_shuchu;
				if(shuchu >= 2500)
					shuchu = 2500;
				else if(shuchu <= 500)
					shuchu = 500;
				PWM_Duoji(shuchu);
				last_shuchu = shuchu;
				
				
			}
	
		}

	}
}

void voice_led(void)
{
	HAL_GPIO_WritePin(GPIOB ,GPIO_PIN_15 ,1);
	HAL_GPIO_WritePin(GPIOD ,GPIO_PIN_8 ,0);
}



void red_detect(void)
{
	RED_PA8  = HAL_GPIO_ReadPin(GPIOA ,GPIO_PIN_8);
	RED_PC11 = HAL_GPIO_ReadPin(GPIOC ,GPIO_PIN_11);
	RED_PD0  = HAL_GPIO_ReadPin(GPIOD ,GPIO_PIN_0);
	RED_PD2  = HAL_GPIO_ReadPin(GPIOD ,GPIO_PIN_2);
	RED_PB5  = HAL_GPIO_ReadPin(GPIOB ,GPIO_PIN_5);
	RED_PB4  = HAL_GPIO_ReadPin(GPIOB ,GPIO_PIN_4);
	RED_PB3  = HAL_GPIO_ReadPin(GPIOB ,GPIO_PIN_3);
	RED_PD7  = HAL_GPIO_ReadPin(GPIOD ,GPIO_PIN_7);
	
	if(start_Flag == 0)
	{
		if(RED_PA8 == 1 && RED_PC11 == 1 && RED_PD0 == 1 && RED_PD2 == 1 && RED_PB5 == 1 && RED_PB4 == 1 && RED_PB3 == 1 && RED_PD7 == 1)
		{
			while(RED_PA8 == 1 && RED_PC11 == 1 && RED_PD0 == 1 && RED_PD2 == 1 && RED_PB5 == 1 && RED_PB4 == 1 && RED_PB3 == 1 && RED_PD7 == 1)  
			{
				RED_PA8  = HAL_GPIO_ReadPin(GPIOA ,GPIO_PIN_8);
				RED_PC11 = HAL_GPIO_ReadPin(GPIOC ,GPIO_PIN_11);
				RED_PD0  = HAL_GPIO_ReadPin(GPIOD ,GPIO_PIN_0);
				RED_PD2  = HAL_GPIO_ReadPin(GPIOD ,GPIO_PIN_2);
				RED_PB5  = HAL_GPIO_ReadPin(GPIOB ,GPIO_PIN_5);
				RED_PB4  = HAL_GPIO_ReadPin(GPIOB ,GPIO_PIN_4);
				RED_PB3  = HAL_GPIO_ReadPin(GPIOB ,GPIO_PIN_3);
				RED_PD7  = HAL_GPIO_ReadPin(GPIOD ,GPIO_PIN_7);
			}
			coin_num ++;
			OLED_ShowNum(3,10,coin_num,4);
		}
		if(RED_PA8 == 1 && RED_PC11 == 1 && RED_PD0 == 1 && RED_PD2 == 1 && RED_PB5 == 1 && RED_PB4 == 1 && RED_PB3 == 1 && RED_PD7 == 1)
			deviation = 0;	
		if(RED_PA8 == 0 && RED_PC11 == 1 && RED_PD0 == 1 && RED_PD2 == 1 && RED_PB5 == 1 && RED_PB4 == 1 && RED_PB3 == 1 && RED_PD7 == 1)
			deviation = 1.5;//1
		if(RED_PA8 == 0 && RED_PC11 == 0 && RED_PD0 == 1 && RED_PD2 == 1 && RED_PB5 == 1 && RED_PB4 == 1 && RED_PB3 == 1 && RED_PD7 == 1)
			deviation = 2.5;//1+2
		if(RED_PA8 == 1 && RED_PC11 == 0 && RED_PD0 == 1 && RED_PD2 == 1 && RED_PB5 == 1 && RED_PB4 == 1 && RED_PB3 == 1 && RED_PD7 == 1)
			deviation = 3.5;//2
		if(RED_PA8 == 1 && RED_PC11 == 0 && RED_PD0 == 0 && RED_PD2 == 1 && RED_PB5 == 1 && RED_PB4 == 1 && RED_PB3 == 1 && RED_PD7 == 1)
			deviation = 5;//2+3
		if(RED_PA8 == 1 && RED_PC11 == 1 && RED_PD0 == 0 && RED_PD2 == 1 && RED_PB5 == 1 && RED_PB4 == 1 && RED_PB3 == 1 && RED_PD7 == 1)
			deviation = 6;//3
		if(RED_PA8 == 1 && RED_PC11 == 1 && RED_PD0 == 0 && RED_PD2 == 0 && RED_PB5 == 1 && RED_PB4 == 1 && RED_PB3 == 1 && RED_PD7 == 1)
			deviation = 7;//3+4
		if(RED_PA8 == 1 && RED_PC11 == 1 && RED_PD0 == 1 && RED_PD2 == 0 && RED_PB5 == 1 && RED_PB4 == 1 && RED_PB3 == 1 && RED_PD7 == 1)
			deviation = 8;//4
		if(RED_PA8 == 1 && RED_PC11 == 1 && RED_PD0 == 1 && RED_PD2 == 0 && RED_PB5 == 0 && RED_PB4 == 1 && RED_PB3 == 1 && RED_PD7 == 1)
			deviation = 0;//4+5
		if(RED_PA8 == 1 && RED_PC11 == 1 && RED_PD0 == 1 && RED_PD2 == 1 && RED_PB5 == 0 && RED_PB4 == 1 && RED_PB3 == 1 && RED_PD7 == 1)
			deviation = -1.5;//5
		if(RED_PA8 == 1 && RED_PC11 == 1 && RED_PD0 == 1 && RED_PD2 == 1 && RED_PB5 == 0 && RED_PB4 == 0 && RED_PB3 == 1 && RED_PD7 == 1)
			deviation = -2.5;//5+6
		if(RED_PA8 == 1 && RED_PC11 == 1 && RED_PD0 == 1 && RED_PD2 == 1 && RED_PB5 == 1 && RED_PB4 == 0 && RED_PB3 == 1 && RED_PD7 == 1)
			deviation = -3.5;//6
		if(RED_PA8 == 1 && RED_PC11 == 1 && RED_PD0 == 1 && RED_PD2 == 1 && RED_PB5 == 1 && RED_PB4 == 0 && RED_PB3 == 0 && RED_PD7 == 1)
			deviation = -5;//6+7
		if(RED_PA8 == 1 && RED_PC11 == 1 && RED_PD0 == 1 && RED_PD2 == 1 && RED_PB5 == 1 && RED_PB4 == 1 && RED_PB3 == 0 && RED_PD7 == 1)
			deviation = -6;//7
		if(RED_PA8 == 1 && RED_PC11 == 1 && RED_PD0 == 1 && RED_PD2 == 1 && RED_PB5 == 1 && RED_PB4 == 1 && RED_PB3 == 0 && RED_PD7 == 0)
			deviation = -7;//7+8
		if(RED_PA8 == 1 && RED_PC11 == 1 && RED_PD0 == 1 && RED_PD2 == 1 && RED_PB5 == 1 && RED_PB4 == 1 && RED_PB3 == 1 && RED_PD7 == 0)
			deviation = -8;//8
		
//	OLED_ShowNum(1,1,deviation ,4);
	PWMA_SET(car_speed + PositionPID());
	PWMB_SET(car_speed - PositionPID());
	}
	else if(start_Flag == 1)
	{
		PWMA_SET(0);
		PWMB_SET(0);
	}
}



void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM6)
	{
		place = leftSpeed * 9.25 * 3.14 / (44 * 4 * 11)/*cm*/;//maichong = 4 * 45{jiansu) * 11 ;
		speed = (place - place_last)/0.5;
		bluetooth_tx();
		place_last = place;
		tx++;

	OLED_ShowNum(1,7,place,4);
	OLED_ShowChar(1,11,'.');
	OLED_ShowNum(1,12,place * 100,2);
		
	OLED_ShowNum(2,7,speed,2);
	OLED_ShowChar(2,9,'.');
	OLED_ShowNum(2,10,speed * 100,2);	}
	if(htim->Instance == TIM7)
	{
		MPU6050_Read_Gyro();
		angle += ((Gyro_Z_RAW-250) / 131)*0.05;
	}


}


void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
//jisuan place
}



HAL_StatusTypeDef  MPU6050_Init(void)
{
	uint8_t check, data;
	HAL_StatusTypeDef res;
	res = HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, WHO_AM_I_REG, 1, &check, 1, 100);
	data = 0x00;
	HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, PWR_MGMT_1_REG, 1, &data, 1, 100);
	HAL_Delay(10); 

	data = 0x07;
	HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, SMPLRT_DIV_REG, 1, &data, 1, 100);
	
	data = 0x03;
	HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, CONFIG_REG, 1, &data, 1, 100);

	data = 0x00;
	HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, GYRO_CONFIG_REG, 1, &data, 1, 100);
	data = 0x00;
	HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, ACCEL_CONFIG_REG, 1, &data, 1, 100);
	return HAL_OK;
}


void MPU6050_Read_Gyro(void) 
{
   uint8_t buf[2];
   HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, 0x47, 1, buf, 2, 100);
   Gyro_Z_RAW = (int16_t)(buf[0] << 8 | buf[1]);
}



int PositionPID(void)
{
	static float Bias,PWM,Integral_bias,Last_Bias,detal_Bias;
	Bias = deviation;      
	Integral_bias += Bias;
	if(Bias != Last_Bias)
	detal_Bias = Bias-Last_Bias;
	if(deviation == 0)
		detal_Bias = 0;
	PWM = car_kp*Bias + car_ki*Integral_bias + car_kd*detal_Bias;
	Last_Bias=Bias;
	return PWM;
}




void pid_turnleft(void)//PWMA++,PWMB--
{
	static float detal_Last_Bias ,detal_Bias ,detal_detal_Bias ,Integral_bias ;
	if(give_Bbeginangle == 1)
	{
		Begin_Bias = angle;
		give_Bbeginangle = 0;
	}
	detal_Bias = 95 + (angle - Begin_Bias);
	Integral_bias += detal_Bias;
	detal_detal_Bias = detal_Bias - detal_Last_Bias;
	Pwm = turn_kp*detal_Bias + turn_ki*Integral_bias + turn_kd*detal_detal_Bias;
	detal_Last_Bias = detal_Bias;
	
	PWMA_SET(Pwm);
	PWMB_SET(-Pwm);
	if(detal_Bias < 20 && detal_Bias > -20)
		pidturnleftok_Flag = 1;
}

void pid_turnright(void)//PWMA++,PWMB--
{
	static float detal_Last_Bias ,detal_Bias ,detal_detal_Bias ,Integral_bias ;
	if(give_Abeginangle == 1)
	{
		Begin_Bias = angle;
		give_Abeginangle = 0;
	}
	detal_Bias = 75 - (angle - Begin_Bias);
	Integral_bias += detal_Bias;
	detal_detal_Bias = detal_Bias - detal_Last_Bias;
	Pwm = turn_kp*detal_Bias + turn_ki*Integral_bias + turn_kd*detal_detal_Bias;
	detal_Last_Bias = detal_Bias;
	
	PWMA_SET(-Pwm);
	PWMB_SET(Pwm);
	
	if(detal_Bias < 20 && detal_Bias > -20)
		pidturnrightok_Flag = 1;
}




int getTIMx_DetaCnt(TIM_HandleTypeDef *htim)
{
    int cnt;
    cnt = htim->Instance->CNT;
	
    return cnt;
}

void Get_Motor_Speed(void)
{
  leftSpeed = getTIMx_DetaCnt(&htim5);
  rightSpeed = getTIMx_DetaCnt(&htim4);
}



void change_ring(void)
{
	if(changering_Flag == 1)
	{
		if(pidturnleftok_Flag == 0)
			pid_turnleft();
		if(pidturnleftok_Flag == 1)
		{
			if(Flag == 0)
			{
				PWMA_SET(40);
				PWMB_SET(40);
				HAL_Delay(800);
			}
			pid_turnright();
			Flag = 1;
			if(pidturnrightok_Flag == 1)
			{
				changering_Flag = 0;
				coinnumok_Flag = 0;
				angle = 0;
			}
		}
	}
//	OLED_ShowNum(4,10,pidturnleftok_Flag,1);
//	OLED_ShowNum(4,11,changering_Flag,1);
//	OLED_ShowNum(4,12,coinnumok_Flag,1);
}



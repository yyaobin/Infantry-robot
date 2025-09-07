#include "chassis_power_control.h"
#include "referee.h"
#include "Remote_Control.h"
#include "pid.h"
typedef float fp32;
float input_power;
fp32 chassis_max_power;
float err_speedtoal;
float err_speed[3];
uint8_t charge_power;
uint8_t charge_sign;
uint8_t dis_charge=1;
uint8_t power_sign11=0;
void chassis_power_control()
{
		
	float initial_give_power[4]; // 相关参数
	float initial_total_power = 0;
	fp32 scaled_give_power[4];
	fp32 chassis_power ;
	fp32 chassis_power_buffer;
	fp32 toque_coefficient = 1.99688994e-6f; // (20/16384)*(0.3)*(187/3591)/9.55，转矩参数，有减速比
	fp32 a = 1.23e-07;						 // k1
	fp32 k2 = 1.453e-07;					 // k2
	fp32 constant = 4.081f;
	get_chassis_power_buffer_t();//实时功率，实时缓冲
	
	
	
	if (super_cap.cap_capacity == super_cap.cap_capacity_last)  //电容判断
		super_cap.cap_capacity_cnt++;
	else
		super_cap.cap_capacity_cnt = 0;
	super_cap.cap_capacity_cnt = constrain(super_cap.cap_capacity_cnt, 0.0, 250);
	super_cap.cap_capacity_last = super_cap.cap_capacity;
	if (super_cap.cap_capacity_cnt > 200)
	{
		super_cap.cap_capacity_monitor = false;
	}
	else
	{
		super_cap.cap_capacity_monitor = true;
	}	
	
	
	
	
	input_power = POWER_LIMIT - buffer_pid.pid_out_speed; // 停止情况下电容最大充电速度
	
	
	
	if(super_cap.cap_capacity<25)
	{
		task_flag.cap_cap=2;
		chassis_max_power=POWER_LIMIT;
	}
	else
	{
	 if(task_flag.cap_mode == 1)//&&dis_charge==1
	{
		task_flag.cap_cap=1;
		chassis_max_power=input_power+100;
	}
	else if(super_cap.cap_capacity>70)
	{	
	chassis_max_power=input_power-18;
		task_flag.cap_cap=1;
	}
	else
	{
		chassis_max_power=input_power;
		task_flag.cap_cap=2;
	}
	}
//			 if(super_cap.cap_capacity_monitor==true)//不同情况功率不同
//				{
//			if(task_flag.cap_load==0)
//				{
//					task_flag.cap_cap=4;
//					chassis_max_power=POWER_LIMIT;
//					charge_power=input_power;//缓冲拉满必超
//					charge_sign=1;
//				}//不走，充
//			else if(super_cap.cap_capacity>25)
//					{
//						if(task_flag.cap_mode == 1&&super_cap.cap_capacity<30)
//						{
//							power_sign11=1;
//							dis_charge=0;
//						}						
//						if(power_sign11==1&&super_cap.cap_capacity>50)
//						{
//							dis_charge=1;
//							power_sign11=0;
//						}						
//				if(task_flag.cap_mode == 1&&dis_charge==1)	//按C，大放	
//				{
//					chassis_max_power = input_power+150;//大放可以放最外面，大放150w
//				    task_flag.cap_cap=1;
////					charge_power=150;
////					charge_sign=2;
//				}
//				else if(super_cap.cap_capacity>chassis_cap)
//				{
//					chassis_max_power = input_power+13;
//					task_flag.cap_cap=4;
//					charge_power=13;//可能少放而超功率||目前不超，没啥大问题
//					charge_sign=2;
//				}
//				else 
//				{
//					chassis_max_power = input_power;
//					task_flag.cap_cap=2;//电容只充电，电容配合大概率不会充超功率，由于充功率本身就到电容计算就小，不会超
//				}
//						 
//					}
//				else
//					{
//						chassis_max_power=input_power;//
//						task_flag.cap_cap=2;//可把这个改为只充电，但是怕只充电不放超
//					}
//				}
//				else {    
//					   chassis_max_power=input_power;//以没有电容最大功率走//
//					   task_flag.cap_cap=0;
//				     }
	chassis_max_power=80;

				
				
	for (uint8_t i = 0; i < 4; i++) // 功率重计算
	{
		initial_give_power[i] = pid_Mchassis[i].pid_out_speed * toque_coefficient * chassis_motor_RX[i].speed +
								k2 * chassis_motor_RX[i].speed * chassis_motor_RX[i].speed +					// K2
								a * pid_Mchassis[i].pid_out_speed * pid_Mchassis[i].pid_out_speed + // K1
								constant;
		if (initial_give_power < 0)
			continue;
		initial_total_power += initial_give_power[i];		
	}
//  err_speedtoal=fabs(pid_Mchassis[0].err_speed[1])+fabs(pid_Mchassis[1].err_speed[1])+fabs(pid_Mchassis[2].err_speed[1])+fabs(pid_Mchassis[3].err_speed[1]);
	
	
	if (initial_total_power > chassis_max_power) 
	{
		fp32 power_scale = chassis_max_power / initial_total_power;
		for (uint8_t i = 0; i < 4; i++)
		{
			scaled_give_power[i] = initial_give_power[i]*power_scale; // ??????????
			
			if (scaled_give_power[i] < 0)
			{
				continue;
			}

			fp32 b = toque_coefficient * chassis_motor_RX[i].speed;
			fp32 c = k2 * chassis_motor_RX[i].speed * chassis_motor_RX[i].speed - scaled_give_power[i] + constant;

			if (pid_Mchassis[i].pid_out_speed > 0) 
			{
				fp32 temp = (-b + sqrt(b * b - 4 * a * c)) / (2 * a);
				if (temp > 16000)
				{
					pid_Mchassis[i].pid_out_speed = 16000;
				}
				else
					pid_Mchassis[i].pid_out_speed = temp;
			}
			else
			{
				fp32 temp = (-b - sqrt(b * b - 4 * a * c)) / (2 * a);
				if (temp < -16000)
				{
					pid_Mchassis[i].pid_out_speed = -16000;
				}
				else
					pid_Mchassis[i].pid_out_speed = temp;
			}
		}
	}
}

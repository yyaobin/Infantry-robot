#ifndef __CHASSIS_T_H
#define __CHASSIS_T_H	 

#include "stm32f4xx_hal.h"
#include "pid.h"
#include "chassis.h"
#include "referee_limit.h"
#include "kalman.h"
#include "imu.h"
#include "math.h"

#define chassis_stop_if  (0)  //底盘停转  -> 没太明白  调试用
#define expansion_degree  0.1f    //零度误差
#define chassis_middle     4037
#define PI 3.1415926f

#define chassis_YAW_MIDDLE1 302
#define chassis_YAW_MIDDLE2 3828
#define chassis_YAW_MIDDLE3 1780
#define chassis_YAW_MIDDLE4 7924

//enum hand_middle
//{
//	yaw1  1780,
//	yaw2  
//}

/*结构体底盘键鼠移动*/
typedef struct
{
	float a;
	float b;
	float c;
	float d;

}tiaoshi;

extern tiaoshi tiaosi1 ;
typedef  struct 
{
	float Va;
	float Vd;
	float Vw;
	float Vs;

}chassis_key_t;

typedef struct
{
	uint8_t pid_choice_flag_degree_follow[3];									//底盘跟随切换清楚标志
	uint8_t chassis_follow_pid_change[3];										//底盘跟随pid切换
	float set_chassis_follow_speed;
	float degree_1,get_degree_1;									//处理前角度，扩大后角度
	float degree_2,get_degree_2;									//处理前角度，扩大后角度
	float gyro_x,gyro_y;											//云台坐标系下的X,Y
	int16_t set_chassis_speed[4],send_chassis_speed[4];				//底盘目标速度，底盘发送
	uint16_t wait_follow_flag;															//等待找头标志
	int8_t top_direction;																		//小陀螺方向 * 变速
	uint8_t top_direction_flag;															//小陀螺方向标志
	float total_torque;																//总转矩
	float temp1,temp2, temp3,temp4 ;	
	int angle1,angle2;
	
	float circle;	//底盘每秒圈数
	uint16_t follow_hand;     //找头目标值
	uint8_t follow_hand_flag; //找头目标切换
	float top_s_c;         //变速陀螺系数
	float dirction;         //变速陀螺系数
		float degree_3,get_degree_3;	
}chassis_variable_t;


	




extern chassis_variable_t varible_chassis;
extern chassis_key_t chassis_key_mode;

void find_degree(void);		//找头角度计算
void chassis_power_torque(void);   //转矩*速度*系数*0，954=输出功率
void CHASSIS_follow_pid_change(void);
void chassis_assist_task(void);
void chassis_follow_degree(void);

void Top_direction(void);                            //小陀螺方向
float Top_change(void);                              //小陀螺速度
void CHASSIS_KEY_MODE(void);
float degree_upstep(float degree);                    //角度扩大计算
void Relative_degree(void);
void gyroscope_remote_resolve(float x,float y,float angle);//运动解算

void follow_hand_change(void);//找头中值切换

void chassis_caculate(int16_t x,int16_t y,int16_t z);

#endif

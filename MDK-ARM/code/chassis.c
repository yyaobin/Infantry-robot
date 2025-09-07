#include "chassis.h"
#include "chassis_power_control.h"

/*底盘初始化*/

void chassis_Init(void)
{
	for(int i=0;i<4;i++)
	{
		pid_init(&pid_Mchassis[i],
								0,  0, 0, 0, 0, 0, 0, 0, 0, //外环位置环kp,ki,kd
								0,	1000,	16384,	0xFFFFFF, 0, 0, 7.6f, 	0, 	0.01);//内环速度环kp,ki,kd

	}
	
//		pid_init(&pid_Mchassis[0],
//							0,  0, 0, 0, 0, 0, 0, 0, 0, //外环位置环kp,ki,kd
//							0,	1000,	16384,	0xFFFFFF, 0, 0, 7.22f, 	0, 	0.01);//内环速度环kp,ki,kd7.6

//	  pid_init(&pid_Mchassis[1],
//							0,  0, 0, 0, 0, 0, 0, 0, 0, //外环位置环kp,ki,kd
//							0,	1000,	16384,	0xFFFFFF, 0, 0, 7.0f, 	0, 	0.01);//内环速度环kp,ki,kd

//		pid_init(&pid_Mchassis[2],
//							0,  0, 0, 0, 0, 0, 0, 0, 0, //外环位置环kp,ki,kd
//							0,	1000,	16384,	0xFFFFFF, 0, 0, 7.0f, 	0, 	0.01);//内环速度环kp,ki,kd

//		pid_init(&pid_Mchassis[3],
//							0,  0, 0, 0, 0, 0, 0, 0, 0, //外环位置环kp,ki,kd
//							0,	1000,	16384,	0xFFFFFF, 0, 0, 7.22f, 	0, 	0.01);//内环速度环kp,ki,kd

	/*底盘跟随初始化*/
	pid_init(&pid_chassis_follow,
								0,	0,	0, 0,	0,0, 0, 0,0, //外环位置环kp,ki,kd
								0,	150,4000,0xFFFFFF, 20,  0,4, 0, 0);//内环速度环kp,ki,kd
	pid_init(&buffer_pid,
								0,	0,	0, 0,	0,0, 0, 0,0, //外环位置环kp,ki,kd
								0,	150,	1000,		0xFFFFFF,   0,        0, 1.8f, 0, 0);//内环速度环kp,ki,kd
}	
//死区  pid_out

void chassis_task(void)
{
	chassis_assist_task();//辅助任务
	super_cap_task();/*超级电容*/
	if(task_flag.mode == 1)
	{
		
		if(task_flag.noml_t==0)
		{
			if(task_flag.small_gyro != 1)	
			chassis_follow();       //底盘跟随
		else 
			chassis_top();          //小陀螺
	  }
		
		else
		{
			
			chassis_top_t();
		
		}
		for(int i = 0;i < 4;i++)
		{
			pid_Mchassis[i].f_calculate(&pid_Mchassis[i],1,chassis_motor_RX[i].speed,varible_chassis.set_chassis_speed[i]);
		}
			buffer_pid.f_calculate(&buffer_pid,1, chassis_power_buffer,35.0);//缓冲环
	    chassis_power_control();
		parameter_number();
//		chassis_power_limit();      //功率限制

	}
	chassis_motor_diversion(task_flag.mode);   //底盘电机无力
	Motor_current_send_chassis();
}



/*底盘跟随*/
void chassis_follow(void)  
{	
	/*清理小陀螺,标志位恢复*/
	Slow_clear(&top_ramp);
	varible_chassis.top_direction_flag = 0;
	if(varible_chassis.wait_follow_flag <=150)
	{
		/****************等待大约150ms后找头*************************************/
		varible_chassis.get_degree_1 = 0;//varible_chassis.follow_hand;
		varible_chassis.get_degree_2 = 0;
		varible_chassis.wait_follow_flag ++;

	}

	chassis_follow_degree();	//跟随角度
//		if(varible_chassis.gyro_x>0&&varible_chassis.gyro_x<12)
//	{
//	varible_chassis.gyro_x=0;
//	}
//		if(varible_chassis.gyro_y>-12&&varible_chassis.gyro_y<0)
//	{
//	varible_chassis.gyro_y=0;
//	}
	chassis_caculate(varible_chassis.gyro_x,varible_chassis.gyro_y,pid_chassis_follow.pid_out_speed);//pid计算电机找头->pid_chassis_follow.pid_out_speed
}



/*小陀螺*/
void chassis_top(void)
{
			
	if(varible_chassis.top_direction_flag == 0)
	{
 
		Top_direction();
		varible_chassis.top_direction_flag = 1;
	}
	Top_change();
	/*小陀螺时可控制移动->控制功率*/
	if(RC_DR16.ch3 != 0 || RC_DR16.ch4 != 0 ||chassis_x_ramp.remp_num_now !=0 || chassis_y_ramp.remp_num_now !=0)
		chassis_top_speed = chassis_top_speed * 0.8f;
	else
		chassis_top_speed = chassis_top_speed;
	if(yaw_RX.torque>14000)
	{
	chassis_top_speed=chassis_top_speed-100;

	}
	
	
	top_ramp.remp_num_target = chassis_top_speed;
//	Slow(&top_ramp.remp_num_now ,&top_ramp.remp_num_target ,10,0.4,0.5);

#if chassis_stop_if == 0
	
	chassis_caculate(varible_chassis.gyro_x*0.8,varible_chassis.gyro_y*0.8,top_ramp.remp_num_target * varible_chassis.top_direction * varible_chassis.top_s_c );
#elif chassis_stop_if == 1
	chassis_caculate(varible_chassis.gyro_x,varible_chassis.gyro_y,0);

#endif
	varible_chassis.wait_follow_flag  = 1;   //打开等待找头标志位
	varible_chassis.follow_hand_flag = 1;
}


void chassis_top_t(void)
{
	if(task_flag.noml_t==1)
	{
	varible_chassis.dirction=1;
	}
	else if(task_flag.noml_t==2)
	{
			varible_chassis.dirction=-1;

	}
	if(varible_chassis.top_direction_flag == 0)
	{
 
		Top_direction();
		varible_chassis.top_direction_flag = 1;
	}
	Top_change();
	/*小陀螺时可控制移动->控制功率*/
	if(RC_DR16.ch3 != 0 || RC_DR16.ch4 != 0 ||chassis_x_ramp.remp_num_now !=0 || chassis_y_ramp.remp_num_now !=0)
		chassis_top_speed = chassis_top_speed * 0.8f;
	else
		chassis_top_speed = chassis_top_speed;
	top_ramp.remp_num_target = chassis_top_speed;
//	Slow(&top_ramp.remp_num_now ,&top_ramp.remp_num_target ,10,0.4,0.5);

#if chassis_stop_if == 0
	
	chassis_caculate(varible_chassis.gyro_x*0.8,varible_chassis.gyro_y*0.8,top_ramp.remp_num_target *  varible_chassis.dirction );
#elif chassis_stop_if == 1
	chassis_caculate(varible_chassis.gyro_x,varible_chassis.gyro_y,0);

#endif
	varible_chassis.wait_follow_flag  = 1;   //打开等待找头标志位
	varible_chassis.follow_hand_flag = 1;
}

/*
	电机卸力
	电机不转啦
*/
void chassis_motor_diversion(uint8_t mode)
{
	if(mode == 0)
	{
		pid_clear(&pid_chassis_follow);
		for(int i = 0;i < 4;i++)
		{
			pid_clear(&pid_Mchassis[i]);
			varible_chassis.send_chassis_speed[i] = 0;
		}
		Slow_clear(&top_ramp);
		varible_chassis.top_direction_flag = 0;            

	}

}


 void d_fuction(void)
{
	static	uint32_t turn,dtim;
	
	if((HAL_GetTick() - dtim) >= 1000)
	{
		dtim = HAL_GetTick();
		varible_chassis.circle =(float)(yaw_RX.total_angle - turn)/8192;
		turn = yaw_RX.total_angle;
	}
	
}










 
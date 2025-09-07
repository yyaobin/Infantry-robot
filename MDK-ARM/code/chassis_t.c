 #include "chassis_t.h"


chassis_variable_t varible_chassis;//底盘变量储存
chassis_key_t chassis_key_mode;    //键鼠模式平移


/*底盘辅助任务*/
void chassis_assist_task(void)
{
	CHASSIS_KEY_MODE();
	Relative_degree();
	gyroscope_remote_resolve(RC16_CHN.ch4 + chassis_y_ramp.remp_num_target , RC16_CHN.ch3 + chassis_x_ramp.remp_num_target ,varible_chassis.degree_3);	
	chassis_power_torque();
}

/*底盘麦轮电机解算
	4--3
	1--2
*/

void chassis_caculate(int16_t x,int16_t y,int16_t z)
{
	chassis_max_speed_ramp.remp_num_target = chassis_max_speed*0.73;  //裁判系统/超级电容器限制
//	Slow(&chassis_max_speed_ramp.remp_num_now,&chassis_max_speed_ramp.remp_num_target,10,0.8,0.2);  //步进值 目标值在里速率 目标值在外速率
//	if(task_flag.small_gyro!=1)
//	{
//		if(x==0||y==0)
//		{
//			z=0;
//		}
//	}
	varible_chassis.set_chassis_speed[3] =(+x+y ) * chassis_max_speed_ramp.remp_num_target /660.f+z ;
	varible_chassis.set_chassis_speed[2] =(-x+y) * chassis_max_speed_ramp.remp_num_target /660.f +z ;
	varible_chassis.set_chassis_speed[1] =(-x-y) * chassis_max_speed_ramp.remp_num_target /660.f +z;
	varible_chassis.set_chassis_speed[0] = (+x-y) * chassis_max_speed_ramp.remp_num_target /660.f+z;
	

	
	
}



/*运动解算，云台头为前*/
void gyroscope_remote_resolve(float x,float y,float angle)//1
{
	float angle_hd = angle * PI /180;
	varible_chassis.gyro_x = x * cos(angle_hd)-y * sin(angle_hd);
	varible_chassis.gyro_y =x * sin(angle_hd)+y * cos(angle_hd);//保证朝云台头方向
}

//底盘跟随 pid切换 功率改变
void CHASSIS_follow_pid_change(void)
{
	if(POWER_LIMIT>=45 &&POWER_LIMIT <=55  )
	{
		if(varible_chassis.chassis_follow_pid_change[0] == 0)
		{
			pid_clear(&pid_chassis_follow);
			varible_chassis.chassis_follow_pid_change[0] = 1;
			varible_chassis.chassis_follow_pid_change[1] = 0;
			varible_chassis.chassis_follow_pid_change[2] = 0;
		}
		pid_change(&pid_chassis_follow,25,0,0,4,0,0);		
	}
	else if(POWER_LIMIT>=60 )
	{
		if(varible_chassis.chassis_follow_pid_change[1] == 0)
		{
			pid_clear(&pid_chassis_follow);
			varible_chassis.chassis_follow_pid_change[0] = 0;
			varible_chassis.chassis_follow_pid_change[1] = 1;
			varible_chassis.chassis_follow_pid_change[2] = 0;
		}
		pid_change(&pid_chassis_follow,25,0,0,4.5,0,0);
	}
	else if(task_flag.cap_mode != 0 )
	{
		if(varible_chassis.chassis_follow_pid_change[2] == 0)
		{
			pid_clear(&pid_chassis_follow);
			varible_chassis.chassis_follow_pid_change[0] = 0;
			varible_chassis.chassis_follow_pid_change[1] = 0;
			varible_chassis.chassis_follow_pid_change[2] = 1;
		}
		pid_change(&pid_chassis_follow,25,0,0,5,0,0);
	}
	
}

int16_t angleA;
/*计算云台与底盘差角*/
void Relative_degree(void)
{
	if(task_flag.auto_mode != 3 && task_flag.auto_mode != 2)  //打符模式不跟随
	{
		
  angleA=yaw_RX.angle-4370-1827;
		
		if(angleA<0)
		{
			angleA=angleA+8192;
		
		}
	if(angleA >= 0 && angleA < 1632)
			varible_chassis.degree_1 = ((1632-angleA )/22.75f) * 1.0f;
		else if(angleA >= 1632 &&angleA < 5713)
			varible_chassis.degree_1 = (( angleA - 1632)/22.75f) * -1.0f;
		else if(angleA >= 5713 &&angleA < 8192)
			varible_chassis.degree_1 = (( angleA -5713)/22.75f) * 1.0f;		
		
		if(angleA >= 0 && angleA < 1632)
			varible_chassis.degree_3 = ((1632-angleA )/22.75f) * 1.0f;
		else if(angleA >= 1632 &&angleA < 8192)
			varible_chassis.degree_3 = (( angleA - 1632)/22.75f) * -1.0f;		
		
		
		
//		else if(yaw_RX.angle >=0 && yaw_RX.angle < 1000)
//			varible_chassis.degree_1   = ((yaw_RX.angle+8192 - 7779 )/22.75f) * -1.0f;
		
	}
	else  varible_chassis.degree_1 = 0;
	
	/*degree_2 --> ui*/
	if(varible_chassis.degree_1 >= 0)
		varible_chassis.degree_2 = (-1.0f) * varible_chassis.degree_1;
	else
		varible_chassis.degree_2 = 180.0f -(-1.0f * varible_chassis.degree_1);
	
	varible_chassis.get_degree_1 = degree_upstep(varible_chassis.degree_1);	
 	varible_chassis.get_degree_2 = degree_upstep(varible_chassis.degree_2);
	
}
/*
	找与y轴最小偏差角  找头
*/
void find_degree(void)
{	
	varible_chassis.temp1 = yaw_RX.angle - chassis_YAW_MIDDLE1;
	if(varible_chassis.temp1 > 4096) varible_chassis.temp1 -= 8192;
  else if(varible_chassis.temp1 < -4096)varible_chassis.temp1 += 8192;	
	varible_chassis.angle1 = varible_chassis.temp1/22.75f;
	varible_chassis.get_degree_1 = degree_upstep(varible_chassis.angle1);
}

/*角度扩大计算*/
float degree_upstep(float degree)
{
	float get_degree;
	if(degree <= -expansion_degree && degree >= -180.0f) 
		get_degree =  degree + expansion_degree;
	if(degree >= expansion_degree && degree <= 180.0f) 
		get_degree =  degree - expansion_degree;
	if(degree <= -(180.0f-expansion_degree)) 
		get_degree =  -180.0f;
	if(degree >= (180.0f-expansion_degree)) 
		get_degree =  180.0f;
	if(degree <= expansion_degree && degree >= -expansion_degree) 
		get_degree =  0.0f;
	return get_degree;
}


/*底盘键鼠模式*/
void CHASSIS_KEY_MODE(void)
{
	
	/*没有按下*/
	if((RC_DR16.keyBoard.key_code & KEY_W) == 0 && (RC_DR16.keyBoard.key_code & KEY_S) == 0)
		chassis_y_ramp.remp_num_target = 0;
	if((RC_DR16.keyBoard.key_code & KEY_A) == 0 && (RC_DR16.keyBoard.key_code & KEY_D) == 0)
		chassis_x_ramp.remp_num_target = 0;
	/*按下W*/
	if(RC_DR16.keyBoard.key_code & KEY_W)
		chassis_key_mode.Vw = 660;
	else
		chassis_key_mode.Vw = 0;
	/*按下S*/
	if(RC_DR16.keyBoard.key_code & KEY_S)
		chassis_key_mode.Vs = -660;
	else
		chassis_key_mode.Vs = 0; 
	/*按下D*/
	if(RC_DR16.keyBoard.key_code & KEY_D)
		chassis_key_mode.Vd = 660;
	else
		chassis_key_mode.Vd = 0; 
	/*按下A*/
	if(RC_DR16.keyBoard.key_code & KEY_A)
		chassis_key_mode.Va = -660;
	else
		chassis_key_mode.Va = 0;
	
	chassis_x_ramp.remp_num_target = chassis_key_mode.Va + chassis_key_mode.Vd ;
	chassis_y_ramp.remp_num_target = chassis_key_mode.Vw + chassis_key_mode.Vs ;
	
//	chassis_x_ramp.remp_num_target = chassis_key_mode.Va + chassis_key_mode.Vd + RC16_CHN.ch4;
//	chassis_y_ramp.remp_num_target = chassis_key_mode.Vw + chassis_key_mode.Vs + RC16_CHN.ch3;
	
	/*斜坡处理X,Y值*/
	/*停止*/
	/*正常移动*/
	
	if(task_flag.small_gyro == 2)
	{
		Slow(&chassis_x_ramp.remp_num_now,&chassis_x_ramp.remp_num_target,2,0.5,0.5);
		Slow(&chassis_y_ramp.remp_num_now,&chassis_y_ramp.remp_num_target,2,0.5,0.5);
	}
	else
	{
		Slow(&chassis_x_ramp.remp_num_now,&chassis_x_ramp.remp_num_target,3.5,0.5,0.5);
		Slow(&chassis_y_ramp.remp_num_now,&chassis_y_ramp.remp_num_target,3.5,0.5,0.5);
	}
//	Slow(&chassis_x_ramp.remp_num_now,&chassis_x_ramp.remp_num_target,4.5,0.5,0.5);
//	Slow(&chassis_y_ramp.remp_num_now,&chassis_y_ramp.remp_num_target,4.5,0.5,0.5);
	
//	if(chassis_y_ramp.remp_num_target == 0 && chassis_x_ramp.remp_num_target == 0)
//	{
//		Slow(&chassis_x_ramp.remp_num_now,&chassis_x_ramp.remp_num_target,0,0,0);
//		Slow(&chassis_y_ramp.remp_num_now,&chassis_y_ramp.remp_num_target,0,0,0);
//	}
}




/*小陀螺方向*/
void Top_direction(void)
{
     //yaw_RX.angle%2 ? varible_chassis.top_direction = 1.0f : varible_chassis.top_direction = -1.0f;
	if(yaw_RX.angle % 2 == 0)
		varible_chassis.top_direction = 1.0f;
 	else
		varible_chassis.top_direction = -1.0f;
}


float assd  = 1;
/*变速陀螺*/
float Top_change(void)
{
	
//	if(POWER_LIMIT == 70)
//	varible_chassis.top_s_c =0.3;
//	else
//	{
		varible_chassis.top_s_c = 1;
//	}
	
	
	
}


void chassis_follow_degree(void)
{
	if(varible_chassis.get_degree_1 == 0)//varible_chassis.follow_hand)
	{
		pid_clear(&pid_chassis_follow);
	}
	/*#if预编译调试用*/
	#if chassis_stop_if == 0  


                                                   	//目标0.0度                        *1度步进值
	pid_chassis_follow.f_calculate(&pid_chassis_follow,1,0/*varible_chassis.follow_hand*/,varible_chassis.get_degree_1 * 22.755555f); //********************
	
	
	#elif chassis_stop_if == 1
	pid_chassis_follow.f_calculate(&pid_chassis_follow,1,0.0,0.0);
	#endif
	
}
/*找头中值*/
void follow_hand_change(void)//no
{
	uint16_t a,b,c,temp;
	a = abs(0 - yaw_RX.angle);
	b = abs(2048 - yaw_RX.angle);
	c = abs(-2048 - yaw_RX.angle);
	temp = a < b ? a : b;
	temp = temp < c ? temp : c;
	if(temp == a) 
		varible_chassis.follow_hand = 0;
	else if(temp == b) 
		varible_chassis.follow_hand = 2048;
	else if(temp == c) 
		varible_chassis.follow_hand = -2048;
	varible_chassis.follow_hand_flag = 0;
}
/*计算总转矩*/
void chassis_power_torque(void)
{
	varible_chassis.total_torque  = (chassis_motor_RX[0].speed *chassis_motor_RX[0].torque * 0.001)+(chassis_motor_RX[1].speed *chassis_motor_RX[1].torque * 0.001)+
												(chassis_motor_RX[2].speed *chassis_motor_RX[2].torque * 0.001)+(chassis_motor_RX[3].speed *chassis_motor_RX[3].torque * 0.001);
	
}
























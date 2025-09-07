#ifndef __REFEREE_H
#define __REFEREE_H	 

#include "stm32f4xx_hal.h"
#include "usart.h"
#include "string.h"
#include "key_task.h"
#include "all_task.h"

/*define*/
#define U8	unsigned char
#define U16	unsigned short int
#define U32	unsigned int
#define BLUE  0
#define RED   1

/*	??????	*/
/*	0x0001	????:1Hz*/
typedef __packed struct
{
	uint8_t game_type : 4;					//????
	uint8_t game_progress : 4;			//??????
	uint16_t stage_remain_time;			//??????
	uint64_t SyncTimeStamp;					//????????????Unix??
}ext_game_status_t;

/*??????*/
/*	0x0002	????:???????*/
typedef __packed struct
{
	uint8_t winner;									//0??	1????	2????
}ext_game_result_t;

/*???????*/
/*	0x0003	????:1Hz*/
typedef __packed struct
{
	uint16_t red_1_robot_HP;				//?1
	uint16_t red_2_robot_HP; 				//?2
	uint16_t red_3_robot_HP;  			//?3
	uint16_t red_4_robot_HP;   			//?4
	uint16_t red_5_robot_HP;   			//?5
	uint16_t red_7_robot_HP;   			//?7
	uint16_t red_outpost_HP;  			//????
	uint16_t red_base_HP; 					//???
	uint16_t blue_1_robot_HP; 			//?1
	uint16_t blue_2_robot_HP;  			//?2
	uint16_t blue_3_robot_HP;  			//?3
	uint16_t blue_4_robot_HP;  			//?4
	uint16_t blue_5_robot_HP;  			//?5
	uint16_t blue_7_robot_HP;  			//?7
	uint16_t blue_outpost_HP; 			//????
	uint16_t blue_base_HP;		 			//???
}ext_game_robot_HP_t;

/*??????*/
/*	0x0004	????:?????????????	*/
typedef __packed struct
{
	uint8_t dart_belong; 						//1????	2????
	uint16_t stage_remaining_time; 	//??????????/s
}ext_dart_status_t;

/*??????*/
/*	0x0101	????:???????*/
typedef __packed struct
{
	uint32_t event_type;
}ext_event_data_t;

/*???????*/
/*	0x0102	????:?????????????*/
typedef __packed struct
{
	uint8_t supply_projectile_id; 		//???ID
	uint8_t supply_robot_id; 					//?????ID
	uint8_t supply_projectile_step; 	//??????? 0??	1???	2????
	uint8_t supply_projectile_num;		//????	50~100~150~200
}ext_supply_projectile_action_t;

/*??????*/
/*	0x0104	????:?????*/
typedef __packed struct
{
	uint8_t level;										//????	1??	2??	3??
	uint8_t foul_robot_id; 						//?????ID	
	uint8_t count;										//????????????????
}ext_referee_warning_t;

/*????????*/
/*	0x0105	????:1Hz	????:?????*/
typedef __packed struct
{
	uint8_t dart_remaining_time;			//15s???
	uint16_t dart_info;								//??
}ext_dart_remaining_time_t;

/*???????*/
/*	0x0201	????:10Hz*/
typedef __packed struct
{
	uint8_t robot_id;													//????ID
	uint8_t robot_level;											//?????
	uint16_t remain_HP;												//???????
	uint16_t max_HP;													//???????
	uint16_t shooter_barrel_cooling_value;		//????????????
	uint16_t shooter_barrel_heat_limit;				//?????????
	uint16_t chassis_power_limit;							//?????????
	uint8_t mains_power_gimbal_output : 1;		//gimbal???	1??24V??	0??24V??
	uint8_t mains_power_chassis_output : 1;		//chassis???	1??24V??	0??24V??
	uint8_t mains_power_shooter_output : 1;		//shooter???	1??24V??	0??24V??
}ext_game_robot_status_t;

/*????????*/
/*	0x0202	????:50Hz*/
typedef __packed struct
{
	uint16_t chassis_volt; 										//??????	mV
	uint16_t chassis_current; 								//??????	mA
	float chassis_power; 											//??????	W
	uint16_t chassis_power_buffer; 						//??????	J
	uint16_t shooter_id1_17mm_cooling_heat;		//1?17mm????
	uint16_t shooter_id2_17mm_cooling_heat;		//2?17mm????
	uint16_t shooter_id1_42mm_cooling_heat;		//42mm????
}ext_power_heat_data_t;

/*?????*/
/* 0x0203	????:10Hz*/
typedef __packed struct
{
	float x;																	//??X??	m
	float y;																	//??Y??	m
	float angle;															//???????,???0?
}ext_game_robot_pos_t;

/*?????*/
/* 0x0204	????:1Hz*/
typedef __packed struct
{
uint8_t recovery_buff;//???????(???,?? 10 ??????????? 10%
 uint8_t cooling_buff;//?????????(???,?? 5 ?? 5 ???
 uint8_t defence_buff;//???????(???,?? 50 ?? 50%????
 uint8_t vulnerability_buff;//????????(???,?? 30 ??-30%????
 uint16_t attack_buff;//???????(???,?? 50 ?? 50%????
}ext_buff_t;

/*?????????*/
/*	0x0205 ????:10Hz*/
typedef __packed struct
{
	uint8_t airforce_status;											//???????(0 ?????,1 ?????,2 ???????)
	uint8_t time_remain;													//????????(???:?,????,??????? 1.9 ??,??? 1)?????? 0,????????,???? 0
}aerial_robot_energy_t;

/*????*/
/* 0x0206	????:???????*/
typedef __packed struct
{
	uint8_t armor_id : 4;
	uint8_t hurt_type : 4;
}ext_robot_hurt_t;

/*??????*/
/*	0x0207	????:?????*/
typedef __packed struct
{
	uint8_t bullet_type;						//???? 1:17mm 2:	42mm
	uint8_t shooter_id;							//????ID	
	uint8_t bullet_freq;						//????
	float bullet_speed;							//????
}ext_shoot_data_t;

/*???????*/
/* 0x0208	????:10Hz	???????*/
typedef __packed struct
{
	uint16_t bullet_remaining_num_17mm;			//17mm????????
	uint16_t bullet_remaining_num_42mm;			//42mm????????
	uint16_t coin_remaining_num;						//??????
}ext_bullet_remaining_t;

/*???RFID??*/
/* 0x0209	????:1Hz ????:?????*/
typedef __packed struct
{
	uint32_t rfid_status;
}ext_rfid_status_t;

/*????????????*/
/*	0x020A ????:3Hz	????:?????*/
typedef __packed struct
{
 uint8_t dart_launch_opening_status;		//??????????		//0? 1? 2????????
 uint8_t reserved;											//???
 uint16_t target_change_time;						//??????????????,??:?,?/?????,??? 0
 uint16_t latest_launch_cmd_time;				//?????????????????????,??:?,???? 0
}ext_dart_client_cmd_t;

/*????????????*/
/*0x020B ????	1Hz ????:	?????*/
typedef __packed struct
{
 float 	hero_x;
 float 	hero_y;
 float engineer_x;
 float engineer_y;
 float standard_3_x;
 float standard_3_y;
 float standard_4_x;
 float standard_4_y;
 float standard_5_x;
 float standard_5_y;
}ext_ground_robot_position_t;

typedef __packed struct
{
 uint8_t mark_hero_progress;
 uint8_t mark_engineer_progress;
 uint8_t mark_standard_3_progress;
 uint8_t mark_standard_4_progress;
 uint8_t mark_standard_5_progress;
 uint8_t mark_sentry_progress;
}radar_mark_data_t;



typedef __packed struct
{
 uint32_t sentry_info;
} sentry_info_t;
/*????????*/
/*	0x0301	*/
typedef __packed struct
{
 uint8_t radar_info;
} radar_info_t;


typedef __packed struct
{
	uint16_t data_cmd_id;										//?????ID
	uint16_t sender_ID;											//????ID
	uint16_t receiver_ID;		
}ext_student_interactive_header_data_t;		//?????

typedef __packed struct
{
float target_position_x;
float target_position_y;
uint8_t cmd_keyboard;
uint8_t target_robot_id;
uint8_t cmd_source;
}map_command_t;
/*????	??????*/
/*0x0301*/
typedef __packed struct
{
	uint8_t data[112];
}robot_interactive_data_t;

/*???????	??????*/
/* 0x0301 */

typedef __packed struct
{ 
uint16_t sender_id;
uint16_t receiver_id;
uint8_t user_data[30];
} custom_info_t;

typedef __packed struct
{
uint16_t target_robot_id;
float target_position_x;
float target_position_y;
}map_robot_data_t;

typedef __packed struct
{
	uint8_t operate_tpye; 
	uint8_t layer; 
}ext_client_custom_graphic_delete_t;

/*????*/
typedef __packed struct
{ 
	uint8_t graphic_name[3]; 
	uint32_t operate_tpye:3; 
	uint32_t graphic_tpye:3; 
	uint32_t layer:4; 
	uint32_t color:4; 
	uint32_t start_angle:9;
	uint32_t end_angle:9;
	uint32_t width:10; 
	uint32_t start_x:11; 
	uint32_t start_y:11; 
	uint32_t radius:10; 
	uint32_t end_x:11; 
	uint32_t end_y:11; 
}graphic_data_struct_t;

/*?????????*/
/*	0x0301	*/
typedef __packed struct
{
	graphic_data_struct_t grapic_data_struct;
}ext_client_custom_graphic_single_t;

/*?????????*/
/*	0x0301	*/
typedef __packed struct
{
	graphic_data_struct_t grapic_data_struct[2];
}ext_client_custom_graphic_double_t;

/*?????????*/
/*	0x0301	*/
typedef __packed struct
{
	graphic_data_struct_t grapic_data_struct[5];
}ext_client_custom_graphic_five_t;

/*???????*/
/*	0x0301	*/
typedef __packed struct
{
	graphic_data_struct_t grapic_data_struct;
	uint8_t data[30];
}ext_client_custom_character_t;

/*?????????*/
/*	0x0301	*/
typedef __packed struct
{
	graphic_data_struct_t grapic_data_struct[7];
}ext_client_custom_graphic_seven_t;

/*????????*/
/*	0x0302	????:??30Hz*/
typedef __packed struct
{
	uint8_t data[30];
}ext_robot_interactive_data_t;

/*???????*/
/*	0x0303	*/
typedef __packed struct
{
	float target_position_x;
	float target_position_y;
	float target_position_z;
	uint8_t commd_keyboard;
	uint16_t target_robot_ID;
}ext_robot_command_t;

/*???????*/
typedef __packed struct
{
int16_t mouse_x;
int16_t mouse_y;
int16_t mouse_z;
int8_t left_button_down;
int8_t right_button_down;
uint16_t keyboard_value;
uint16_t reserved;
}ext_robot_command_t_1;

/*????*/
typedef __packed struct
{
	U8 SOF;
	U16 DataLength;
	U8 Seq;
	U8 CRC8;
}frame_header_t;

/*ID*/
typedef __packed struct   
{
  U8 Low;
  U8 High;
}rxCmdId_rx_t;

typedef union
{
    uint8_t U[4];
    float F;
    int I;
}FormatTrans;
/*???????ID??*/
typedef struct {
	uint8_t robot_colour;   //0blue,1red
	uint8_t robot_ID;
	uint16_t robot_client_ID;
}The_robot_ID_data;
/*??5_1*/
typedef __packed struct
{
	frame_header_t	Frameheader;
	uint16_t cmd_id;
	ext_student_interactive_header_data_t Client_Custom_ID;  
	graphic_data_struct_t grapic_data_struct[5];
	uint16_t crc16;
}ext_draw_line_5_1;
/*??5_2*/
typedef __packed struct
{
	frame_header_t	Frameheader;
	uint16_t cmd_id;
	ext_student_interactive_header_data_t Client_Custom_ID;  
	graphic_data_struct_t grapic_data_struct[5];
	uint16_t crc16;
}ext_draw_line_5_2;
/*??7*/
typedef __packed struct
{
	frame_header_t	Frameheader;
	uint16_t cmd_id;
	ext_student_interactive_header_data_t Client_Custom_ID;  
	graphic_data_struct_t grapic_data_struct[8];
	uint16_t crc16;
}ext_draw_line_7;
/*??*/
typedef __packed struct
{
	frame_header_t	Frameheader;
	uint16_t cmd_id;
	ext_student_interactive_header_data_t Client_Custom_ID;  
	graphic_data_struct_t grapic_data_struct;
	char data[30];
	uint16_t crc16;
}ext_draw_char;
/*??*/
typedef __packed struct
{
	frame_header_t	Frameheader;
	uint16_t cmd_id;
	ext_student_interactive_header_data_t Client_Custom_ID;  
	graphic_data_struct_t grapic_data_struct;
	uint16_t crc16;
}ext_ui_clear;
/*?????*/
typedef __packed struct
{
	frame_header_t	Frameheader;															//??
	uint16_t cmd_id;																					//cmd_id ????
	ext_student_interactive_header_data_t Client_Custom_ID;  	//??????
	robot_interactive_data_t robot_interactive_data;					//????	??????				
	uint16_t crc16;
}ext_robot_tx;



/*?????????*/
typedef __packed struct
{
	ext_game_status_t extgame_status_t;
	ext_game_result_t extgame_result_t;
	ext_game_robot_HP_t extgame_robot_HP_t;
	ext_dart_status_t extdart_status_t;
	ext_event_data_t extevent_data_t;
	ext_supply_projectile_action_t extsupply_projectile_action_t;
	ext_referee_warning_t extreferee_warning_t;
	ext_dart_remaining_time_t extdart_remaining_time_t;
	ext_game_robot_status_t extgame_robot_status_t;
	ext_power_heat_data_t extpower_heat_data_t;
	ext_game_robot_pos_t extgame_robot_pos_t;
	ext_buff_t extbuff_t;
	radar_mark_data_t ext_radar_mark_data_t;
	sentry_info_t ext_sentry_info_t;
  radar_info_t ext_radar_info_t;
	map_command_t ext_map_command_t;
	map_robot_data_t ext_map_robot_data_t;
	custom_info_t ext_custom_info_t;
	
	aerial_robot_energy_t aerialrobot_energy_t;
	ext_robot_hurt_t extrobot_hurt_t;
	ext_shoot_data_t extshoot_data_t;
	ext_bullet_remaining_t extbullet_remaining_t;
	ext_rfid_status_t extrfid_status_t;
	ext_dart_client_cmd_t extdart_client_cmd_t;
	ext_ground_robot_position_t	extground_robot_position_t;
	
	ext_student_interactive_header_data_t extstudent_interactive_header_data_t;
	robot_interactive_data_t robotinteractive_data_t;
	ext_client_custom_graphic_delete_t extclient_custom_graphic_delete_t;
	graphic_data_struct_t graphicdata_struct_t;
	ext_client_custom_graphic_single_t extclient_custom_graphic_single_t;
	ext_client_custom_graphic_double_t extclient_custom_graphic_double_t;
	ext_client_custom_graphic_five_t extclient_custom_graphic_five_t;
	ext_client_custom_character_t extclient_custom_character_t;
	ext_client_custom_graphic_seven_t extclient_custom_graphic_seven_t;
	ext_robot_interactive_data_t extrobot_interactive_data_t;
	ext_robot_command_t ext_robot_command_t;
	ext_robot_command_t_1 extrobot_command_t_1;
	frame_header_t frameheader_t;
	rxCmdId_rx_t rxCmdId_rx;
}Referee_system_data_t;








extern uint8_t uart6_rx_buff[200];
extern uint8_t uart6_tx_buff[200];
extern Referee_system_data_t Referee_system_data;
extern The_robot_ID_data Robot_ID_Data;

/*????*/



void cmd_rc_callback_handler(void);		//????
void judgeCalculate(uint8_t *data);		//????
int Red_or_Blue_judge(void);/*??????*/
void Robot_client_ID(void);						//???ID
void get_chassis_power_and_buffer(float *power, float *buffer);
void get_chassis_id_maxpower_maxbuffer(uint8_t *ID,float *max_power,uint8_t *robot_level);



unsigned int Verify_CRC8_Check_Sum(unsigned char *pchMessage, unsigned int dwLength);
uint32_t Verify_CRC16_Check_Sum(uint8_t    *pchMessage, uint32_t    dwLength);
void Append_CRC8_Check_Sum(unsigned char *pchMessage, unsigned int dwLength);
void Append_CRC16_Check_Sum(uint8_t * pchMessage,uint32_t dwLength);


void Robot_client_ID(void);


#endif

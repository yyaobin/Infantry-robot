#ifndef __CHASSIS_POWER_CONTROL_H
#define __CHASSIS_POWER_CONTROL_H

#include "referee.h"
#include "pid.h"
#include "bsp_can.h"
#include "Remote_Control.h"
#include "main.h"
#include "chassis.h"



extern float input_power;
extern uint8_t charge_power;
extern uint8_t charge_sign;
extern uint8_t dis_charge;
extern uint8_t power_sign11;
void chassis_power_control(void);

#endif

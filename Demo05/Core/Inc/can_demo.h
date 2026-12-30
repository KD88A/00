#ifndef CAN_DEMO_H
#define CAN_DEMO_H


#include <kd88a.h>
#include <stdint.h>


void CAN_START();
void CAN_RECEIVE_Start();
void CAN_SEND(uint8_t*data);

#endif
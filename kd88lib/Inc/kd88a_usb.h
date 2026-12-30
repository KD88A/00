#ifndef KD88A_USB_H
#define KD88A_USB_H

void kd88a_USB_Init();
void DATA_SEND(uint8_t *str,uint8_t len);
void USB_Send(void *pv);
void USB_Receive(uint8_t *data,uint32_t length,uint32_t timeout);

#endif
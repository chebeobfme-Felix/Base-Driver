#ifndef __DELAY_H
#define __DELAY_H

#define SCL_PIN GPIO_PIN_8
#define SDA_PIN GPIO_PIN_9


void DWT_init(void);
void delay_us(uint32_t us);


#endif // __DELAY_H

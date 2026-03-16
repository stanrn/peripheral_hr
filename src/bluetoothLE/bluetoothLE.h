#include <zephyr/sys/atomic.h>
#ifndef BLUETOOTHLE_MINE_H
#define BLUETOOTHLE_MINE_H 
#define STATE_CONNECTED    1U
#define STATE_DISCONNECTED 2U

extern atomic_t state[];
void bas_notify(void);
void hrs_notify(void);  
int start_bt(int reg);
#endif 
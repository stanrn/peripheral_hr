/* main.c - Application main entry point */

/*
 * Copyright (c) 2024 Nordic Semiconductor ASA
 * Copyright (c) 2015-2016 Intel Corporation
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/device.h>
#include <zephyr/kernel.h>
#include <zephyr/devicetree.h>
#include "bluetoothLE/bluetoothLE.h"
#include "ADC/ADC.h"
#include <zephyr/logging/log.h>
#include "LEDs/LEDs.h"



LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);
 
int main(void)
{	
	//ADC setup
	int err;
	err = setup_adc();
	if (err < 0) {
		LOG_ERR("ADC setup failed");
		// Nog iets mee doen
	}
	//ADC read loop
	int n = 0;
	while (n < 100) {
		adc_read_loop();
		n++;
		k_sleep(K_MSEC(1000));
	}

	//BT setup
	err = bt_enable(NULL);
	if (err) {
		printk("Bluetooth init failed (err %d)\n", err);
		return 0;
	}

	printk("Bluetooth initialized\n");
	err = start_bt(0);

#if defined(HAS_LED)
	err = blink_setup();
	if (err) {
		return 0;
	}

	blink_start();
#endif /* HAS_LED */

/* Implement notification. */
while (1) {
	k_sleep(K_SECONDS(1));

	/* Heartrate measurements simulation */
	hrs_notify();

	/* Battery level simulation */
	bas_notify();

	if (atomic_test_and_clear_bit(state, STATE_CONNECTED)) {
		/* Connected callback executed */

#if defined(HAS_LED)
			blink_stop();
#endif /* HAS_LED */
		} else if (atomic_test_and_clear_bit(state, STATE_DISCONNECTED)) {
	err = start_bt(1);		

#if defined(HAS_LED)
			blink_start();
#endif /* HAS_LED */
		}
	}

	return 0;
}

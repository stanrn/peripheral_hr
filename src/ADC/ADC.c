#include <zephyr/drivers/adc.h>
#include <zephyr/logging/log.h>
#include "ADC.h"

LOG_MODULE_REGISTER(ADC, LOG_LEVEL_INF);

#define ADC6_NODE			DT_PATH(zephyr_user)
#define ADC_RES_FACTOR      (14/10)
#define ADC_RES_BOT         DT_PROP(ADC6_NODE, adc_res_bottom)
#define ADC_RES_TOT         DT_PROP(ADC6_NODE, adc_res_total)

static const struct adc_dt_spec adc_channel = ADC_DT_SPEC_GET(DT_PATH(zephyr_user));
static struct adc_sequence sequence;
static int16_t buf;	
uint32_t count;
int setup_adc(void){
    int err;
    count = 0;
	/* STEP 4.1 - Define a variable of type adc_sequence and a buffer of type uint16_t */
	sequence.buffer = &buf;
    sequence.buffer_size = sizeof(buf);

	/* STEP 3.3 - validate that the ADC peripheral (SAADC) is ready */
	if (!adc_is_ready_dt(&adc_channel)) {
		LOG_ERR("ADC controller devivce %s not ready", adc_channel.dev->name);
		return -1;
	}
	/* STEP 3.4 - Setup the ADC channel */
	err = adc_channel_setup_dt(&adc_channel);
	if (err < 0) {
		LOG_ERR("Could not setup channel #%d (%d)", 0, err);
		return -1;
	}
	/* STEP 4.2 - Initialize the ADC sequence */
	err = adc_sequence_init_dt(&adc_channel, &sequence);
	if (err < 0) {
		LOG_ERR("Could not initalize sequnce");
		return -1;
	}

	return 0;
}

void adc_read_loop(void){
    int err;

    /* STEP 5 - Read a sample from the ADC */
    err = adc_read(adc_channel.dev, &sequence);
    if (err < 0) {
        LOG_ERR("Could not read (%d)", err);
        return -1;
    }

    int val_mv = (int)buf;
    LOG_INF("ADC reading[%u]: %s, channel %d: Raw: %d", count++, adc_channel.dev->name,
        adc_channel.channel_id, val_mv);

    /* STEP 6 - Convert raw value to mV*/
    err = adc_raw_to_millivolts_dt(&adc_channel, &val_mv);
    /* conversion to mV may not be supported, skip if not */
    if (err < 0) {
        LOG_WRN(" (value in mV not available)\n");
    } else {
        LOG_INF(" = %d mV", val_mv);
    }
    return 0;
}
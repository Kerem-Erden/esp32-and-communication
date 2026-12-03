#include <stdio.h>
#include "rf_sample.h"

void app_main(void)
{
    rf_sample_t sample = {
        .rssi = -60,
        .distance_m = 100,
        .node_id = 4,
        .timestamp_us = 56666666
    };

    print_sample(&sample);
    set_rssi(&sample, -50);
    print_sample(&sample);
}

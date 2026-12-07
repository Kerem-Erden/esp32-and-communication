#include <stdio.h>
#include "rf_sample.h"
#include "esp_err.h"

void app_main(void)
{
    rf_sample_t sample = {
        .rssi = -60,
        .distance_m = 100,
        .node_id = 4,
        .timestamp_us = 56666666
    };

    esp_err_t err1 = set_rssi(&sample, -50);
    esp_err_t err2 = set_rssi(&sample, 50);
    esp_err_t err3 = set_rssi(NULL, 50);

    printf("sonuc: %s\n", esp_err_to_name(err1));
    printf("sonuc: %s\n", esp_err_to_name(err2));
    printf("sonuc: %s\n", esp_err_to_name(err3));
}

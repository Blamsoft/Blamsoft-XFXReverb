#define my_fabs(a) (((a) < 0) ? -(a) : (a))
#define FX_REVERB_DELAY_MAX 250
#define FX_REVERB_MOD_AMT_MAX 100
#define FX_REVERB_MIX_MAX 100
#define FX_REVERB_ENABLE_MIN 0
#define FX_REVERB_ENABLE_MAX 1
#define FX_REVERB_ENABLE_OFF 0
#define FX_REVERB_ENABLE_ON 1

class data_t {
private:
    int counter;
public:
    int fx_reverb_enable;
    TJBox_Float32 fx_reverb_low_time_with_mod_filtered;
    TJBox_Float32 fx_reverb_low_time_with_mod_value;
    TJBox_Float32 fx_reverb_low_time_with_mod_filtered_prev;
    TJBox_Float32 fx_reverb_mid_time_with_mod_filtered;
    TJBox_Float32 fx_reverb_mid_time_with_mod_value;
    TJBox_Float32 fx_reverb_mid_time_with_mod_filtered_prev;
    TJBox_Float32 fx_reverb_crossover_with_mod_filtered;
    TJBox_Float32 fx_reverb_crossover_with_mod_value;
    TJBox_Float32 fx_reverb_crossover_with_mod_filtered_prev;
    TJBox_Float32 fx_reverb_damping_with_mod_filtered;
    TJBox_Float32 fx_reverb_damping_with_mod_value;
    TJBox_Float32 fx_reverb_damping_with_mod_filtered_prev;
    TJBox_Float32 fx_reverb_delay_with_mod_value;
    TJBox_Float32 fx_reverb_mod_amt_with_mod_filtered;
    TJBox_Float32 fx_reverb_mod_amt_with_mod_value;
    TJBox_Float32 fx_reverb_mod_rate_with_mod_filtered;
    TJBox_Float32 fx_reverb_mod_rate_with_mod_value;
    TJBox_Float32 fx_reverb_mod_rate_with_mod_filtered_prev;
    TJBox_Float32 fx_reverb_mix_with_mod_filtered;
    TJBox_Float32 fx_reverb_mix_with_mod_value;
    TJBox_Float32 fx_reverb_low_time_with_mod;
    TJBox_Float32 fx_reverb_mid_time_with_mod;
    TJBox_Float32 fx_reverb_crossover_with_mod;
    TJBox_Float32 fx_reverb_damping_with_mod;
    TJBox_Float32 fx_reverb_delay_with_mod;
    TJBox_Float32 fx_reverb_mod_amt_with_mod;
    TJBox_Float32 fx_reverb_mod_rate_with_mod;
    TJBox_Float32 fx_reverb_mix_with_mod;
    // constructor
    data_t(void) :
        counter(0),
        fx_reverb_enable(0),
        fx_reverb_low_time_with_mod_filtered(0.0),
        fx_reverb_low_time_with_mod_value(0.0),
        fx_reverb_low_time_with_mod_filtered_prev(-1.0),
        fx_reverb_mid_time_with_mod_filtered(0.0),
        fx_reverb_mid_time_with_mod_value(0.0),
        fx_reverb_mid_time_with_mod_filtered_prev(-1.0),
        fx_reverb_crossover_with_mod_filtered(0.0),
        fx_reverb_crossover_with_mod_value(0.0),
        fx_reverb_crossover_with_mod_filtered_prev(-1.0),
        fx_reverb_damping_with_mod_filtered(0.0),
        fx_reverb_damping_with_mod_value(0.0),
        fx_reverb_damping_with_mod_filtered_prev(-1.0),
        fx_reverb_delay_with_mod_value(0.0),
        fx_reverb_mod_amt_with_mod_filtered(0.0),
        fx_reverb_mod_amt_with_mod_value(0.0),
        fx_reverb_mod_rate_with_mod_filtered(0.0),
        fx_reverb_mod_rate_with_mod_value(0.0),
        fx_reverb_mod_rate_with_mod_filtered_prev(-1.0),
        fx_reverb_mix_with_mod_filtered(0.0),
        fx_reverb_mix_with_mod_value(0.0),
        fx_reverb_low_time_with_mod(0.0),
        fx_reverb_mid_time_with_mod(0.0),
        fx_reverb_crossover_with_mod(0.0),
        fx_reverb_damping_with_mod(0.0),
        fx_reverb_delay_with_mod(0.0),
        fx_reverb_mod_amt_with_mod(0.0),
        fx_reverb_mod_rate_with_mod(0.0),
        fx_reverb_mix_with_mod(0.0) {
    }

    // copy
    void copy(data_t *newData) {
        fx_reverb_enable = newData->fx_reverb_enable;
        fx_reverb_low_time_with_mod_filtered = newData->fx_reverb_low_time_with_mod_filtered;
        fx_reverb_low_time_with_mod_value = newData->fx_reverb_low_time_with_mod_value;
        fx_reverb_low_time_with_mod_filtered_prev = newData->fx_reverb_low_time_with_mod_filtered_prev;
        fx_reverb_mid_time_with_mod_filtered = newData->fx_reverb_mid_time_with_mod_filtered;
        fx_reverb_mid_time_with_mod_value = newData->fx_reverb_mid_time_with_mod_value;
        fx_reverb_mid_time_with_mod_filtered_prev = newData->fx_reverb_mid_time_with_mod_filtered_prev;
        fx_reverb_crossover_with_mod_filtered = newData->fx_reverb_crossover_with_mod_filtered;
        fx_reverb_crossover_with_mod_value = newData->fx_reverb_crossover_with_mod_value;
        fx_reverb_crossover_with_mod_filtered_prev = newData->fx_reverb_crossover_with_mod_filtered_prev;
        fx_reverb_damping_with_mod_filtered = newData->fx_reverb_damping_with_mod_filtered;
        fx_reverb_damping_with_mod_value = newData->fx_reverb_damping_with_mod_value;
        fx_reverb_damping_with_mod_filtered_prev = newData->fx_reverb_damping_with_mod_filtered_prev;
        fx_reverb_delay_with_mod_value = newData->fx_reverb_delay_with_mod_value;
        fx_reverb_mod_amt_with_mod_filtered = newData->fx_reverb_mod_amt_with_mod_filtered;
        fx_reverb_mod_amt_with_mod_value = newData->fx_reverb_mod_amt_with_mod_value;
        fx_reverb_mod_rate_with_mod_filtered = newData->fx_reverb_mod_rate_with_mod_filtered;
        fx_reverb_mod_rate_with_mod_value = newData->fx_reverb_mod_rate_with_mod_value;
        fx_reverb_mod_rate_with_mod_filtered_prev = newData->fx_reverb_mod_rate_with_mod_filtered_prev;
        fx_reverb_mix_with_mod_filtered = newData->fx_reverb_mix_with_mod_filtered;
        fx_reverb_mix_with_mod_value = newData->fx_reverb_mix_with_mod_value;
        fx_reverb_low_time_with_mod = newData->fx_reverb_low_time_with_mod;
        fx_reverb_mid_time_with_mod = newData->fx_reverb_mid_time_with_mod;
        fx_reverb_crossover_with_mod = newData->fx_reverb_crossover_with_mod;
        fx_reverb_damping_with_mod = newData->fx_reverb_damping_with_mod;
        fx_reverb_delay_with_mod = newData->fx_reverb_delay_with_mod;
        fx_reverb_mod_amt_with_mod = newData->fx_reverb_mod_amt_with_mod;
        fx_reverb_mod_rate_with_mod = newData->fx_reverb_mod_rate_with_mod;
        fx_reverb_mix_with_mod = newData->fx_reverb_mix_with_mod;
    }
    // tick
    void tick(int divider, int oversample_factor=1) {
        if (counter == 0) {
            counter = divider;
            counter--;
        }
        else {
            counter--;
            return;
        }
        // Calculate filtered properties and ranged values
        if (my_fabs(*(int*)&fx_reverb_low_time_with_mod_filtered - *(int*)&fx_reverb_low_time_with_mod) > 300) {
            if (fx_reverb_low_time_with_mod_filtered < 1e-12 && fx_reverb_low_time_with_mod == 0.0) {
                fx_reverb_low_time_with_mod_filtered = 0.0;
            }
            fx_reverb_low_time_with_mod_filtered = 0.012f*fx_reverb_low_time_with_mod/oversample_factor + (1.0f - 0.012f/oversample_factor)*fx_reverb_low_time_with_mod_filtered;
        }
        if (my_fabs(*(int*)&fx_reverb_mid_time_with_mod_filtered - *(int*)&fx_reverb_mid_time_with_mod) > 300) {
            if (fx_reverb_mid_time_with_mod_filtered < 1e-12 && fx_reverb_mid_time_with_mod == 0.0) {
                fx_reverb_mid_time_with_mod_filtered = 0.0;
            }
            fx_reverb_mid_time_with_mod_filtered = 0.012f*fx_reverb_mid_time_with_mod/oversample_factor + (1.0f - 0.012f/oversample_factor)*fx_reverb_mid_time_with_mod_filtered;
        }
        if (my_fabs(*(int*)&fx_reverb_crossover_with_mod_filtered - *(int*)&fx_reverb_crossover_with_mod) > 300) {
            if (fx_reverb_crossover_with_mod_filtered < 1e-12 && fx_reverb_crossover_with_mod == 0.0) {
                fx_reverb_crossover_with_mod_filtered = 0.0;
            }
            fx_reverb_crossover_with_mod_filtered = 0.012f*fx_reverb_crossover_with_mod/oversample_factor + (1.0f - 0.012f/oversample_factor)*fx_reverb_crossover_with_mod_filtered;
        }
        if (my_fabs(*(int*)&fx_reverb_damping_with_mod_filtered - *(int*)&fx_reverb_damping_with_mod) > 300) {
            if (fx_reverb_damping_with_mod_filtered < 1e-12 && fx_reverb_damping_with_mod == 0.0) {
                fx_reverb_damping_with_mod_filtered = 0.0;
            }
            fx_reverb_damping_with_mod_filtered = 0.012f*fx_reverb_damping_with_mod/oversample_factor + (1.0f - 0.012f/oversample_factor)*fx_reverb_damping_with_mod_filtered;
        }
        if (my_fabs(*(int*)&fx_reverb_mod_amt_with_mod_filtered - *(int*)&fx_reverb_mod_amt_with_mod) > 300) {
            if (fx_reverb_mod_amt_with_mod_filtered < 1e-12 && fx_reverb_mod_amt_with_mod == 0.0) {
                fx_reverb_mod_amt_with_mod_filtered = 0.0;
            }
            fx_reverb_mod_amt_with_mod_filtered = 0.012f*fx_reverb_mod_amt_with_mod/oversample_factor + (1.0f - 0.012f/oversample_factor)*fx_reverb_mod_amt_with_mod_filtered;
        }
        if (my_fabs(*(int*)&fx_reverb_mod_rate_with_mod_filtered - *(int*)&fx_reverb_mod_rate_with_mod) > 300) {
            if (fx_reverb_mod_rate_with_mod_filtered < 1e-12 && fx_reverb_mod_rate_with_mod == 0.0) {
                fx_reverb_mod_rate_with_mod_filtered = 0.0;
            }
            fx_reverb_mod_rate_with_mod_filtered = 0.012f*fx_reverb_mod_rate_with_mod/oversample_factor + (1.0f - 0.012f/oversample_factor)*fx_reverb_mod_rate_with_mod_filtered;
        }
        if (my_fabs(*(int*)&fx_reverb_mix_with_mod_filtered - *(int*)&fx_reverb_mix_with_mod) > 300) {
            if (fx_reverb_mix_with_mod_filtered < 1e-12 && fx_reverb_mix_with_mod == 0.0) {
                fx_reverb_mix_with_mod_filtered = 0.0;
            }
            fx_reverb_mix_with_mod_filtered = 0.012f*fx_reverb_mix_with_mod/oversample_factor + (1.0f - 0.012f/oversample_factor)*fx_reverb_mix_with_mod_filtered;
        }
        if (fx_reverb_low_time_with_mod_filtered != fx_reverb_low_time_with_mod_filtered_prev) {
            fx_reverb_low_time_with_mod_value = 0.5f*powf(2, 6*fx_reverb_low_time_with_mod_filtered);
            fx_reverb_low_time_with_mod_filtered_prev = fx_reverb_low_time_with_mod_filtered;
        }
        if (fx_reverb_mid_time_with_mod_filtered != fx_reverb_mid_time_with_mod_filtered_prev) {
            fx_reverb_mid_time_with_mod_value = 0.5f*powf(2, 6*fx_reverb_mid_time_with_mod_filtered);
            fx_reverb_mid_time_with_mod_filtered_prev = fx_reverb_mid_time_with_mod_filtered;
        }
        if (fx_reverb_crossover_with_mod_filtered != fx_reverb_crossover_with_mod_filtered_prev) {
            fx_reverb_crossover_with_mod_value = 50*powf(10, 0 + 1.301029995663981f*fx_reverb_crossover_with_mod_filtered);
            fx_reverb_crossover_with_mod_filtered_prev = fx_reverb_crossover_with_mod_filtered;
        }
        if (fx_reverb_damping_with_mod_filtered != fx_reverb_damping_with_mod_filtered_prev) {
            fx_reverb_damping_with_mod_value = 1.5f*powf(10, 0 + 1.166331421766525f*fx_reverb_damping_with_mod_filtered);
            fx_reverb_damping_with_mod_filtered_prev = fx_reverb_damping_with_mod_filtered;
        }
        fx_reverb_delay_with_mod_value = 0 + 250*fx_reverb_delay_with_mod;
        fx_reverb_mod_amt_with_mod_value = 0 + 100*fx_reverb_mod_amt_with_mod_filtered;
        if (fx_reverb_mod_rate_with_mod_filtered != fx_reverb_mod_rate_with_mod_filtered_prev) {
            fx_reverb_mod_rate_with_mod_value = 5*powf(10, -1 + 1.602059991327963f*fx_reverb_mod_rate_with_mod_filtered);
            fx_reverb_mod_rate_with_mod_filtered_prev = fx_reverb_mod_rate_with_mod_filtered;
        }
        fx_reverb_mix_with_mod_value = 0 + 100*fx_reverb_mix_with_mod_filtered;
    }
};



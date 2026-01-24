#ifndef NTN_PROFILE_H_
#define NTN_PROFILE_H_

#include <stdint.h>

typedef enum {
    NTN_ORBIT_TERRESTRIAL = 0,
    NTN_ORBIT_LEO,
    NTN_ORBIT_MEO,
    NTN_ORBIT_GEO,
} ntn_orbit_t;

typedef struct {
    ntn_orbit_t orbit;
    uint32_t rtt_ms;          // Round Trip Time in milliseconds
    float harq_timing_scale;
    float rlc_timer_scale;
} ntn_profile_t;

/* To intlize ntn profile*/
void init_ntn_profile(ntn_profile_t* profile, ntn_orbit_t orbit);

/*Query fn used by mac/rlc*/
uint32_t ntn_get_rtt_ms(void);
float ntn_get_harq_scale(void);
float ntn_get_rlc_timer_scale(void);
ntn_orbit_t ntn_get_orbit(void);

#endif
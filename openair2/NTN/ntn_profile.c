#include "ntn_profile.h"

/* Internal static profile instance */
static ntn_profile_t g_ntn_profile;

/* Initialize NTN profile depending on orbit type */
void ntn_profile_init(ntn_orbit_t orbit)
{
  g_ntn_profile.orbit = orbit;

  switch (orbit) {
    case NTN_ORBIT_LEO:
      g_ntn_profile.rtt_ms            = 30;   // typical LEO RTT
      g_ntn_profile.harq_timing_scale = 2.0f;
      g_ntn_profile.rlc_timer_scale   = 2.0f;
      break;

    case NTN_ORBIT_MEO:
      g_ntn_profile.rtt_ms            = 100;
      g_ntn_profile.harq_timing_scale = 3.0f;
      g_ntn_profile.rlc_timer_scale   = 3.0f;
      break;

    case NTN_ORBIT_GEO:
      g_ntn_profile.rtt_ms            = 550;
      g_ntn_profile.harq_timing_scale = 6.0f;
      g_ntn_profile.rlc_timer_scale   = 6.0f;
      break;

    case NTN_ORBIT_TERRESTRIAL:
    default:
      g_ntn_profile.rtt_ms            = 1;
      g_ntn_profile.harq_timing_scale = 1.0f;
      g_ntn_profile.rlc_timer_scale   = 1.0f;
      break;
  }
}

/* Getter fn */
uint32_t ntn_get_rtt_ms(void)
{
  return g_ntn_profile.rtt_ms;
}

float ntn_get_harq_scale(void)
{
  return g_ntn_profile.harq_timing_scale;
}

float ntn_get_rlc_timer_scale(void)
{
  return g_ntn_profile.rlc_timer_scale;
}

ntn_orbit_t ntn_get_orbit(void)
{
  return g_ntn_profile.orbit;
}

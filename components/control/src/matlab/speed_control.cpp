//
// File: speed_control.cpp
//
// Code generated for Simulink model 'speed_control'.
//
// Model version                  : 1.3
// Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
// C/C++ source code generated on : Tue Dec  9 15:15:09 2025
//
// Target selection: ert.tlc
// Embedded hardware selection: ARM Compatible->ARM 7
// Code generation objectives:
//    1. Execution efficiency
//    2. RAM efficiency
// Validation result: Not run
//
#include "speed_control.h"
#include <cmath>
#include "rtwtypes.h"

// Model step function
void speed_control::step()
{
  real_T rateLimiterRate;
  real_T rtb_RateLimiter;

  // Saturate: '<S1>/Saturation1' incorporates:
  //   Inport: '<Root>/station_error'

  if (rtU.station_error > 0.5) {
    rateLimiterRate = 0.5;
  } else if (rtU.station_error < -0.5) {
    rateLimiterRate = -0.5;
  } else {
    rateLimiterRate = rtU.station_error;
  }

  // S-Function (sdspbiquad): '<S1>/Filter' incorporates:
  //   Saturate: '<S1>/Saturation1'

  rateLimiterRate = (0.24523727525278555 * rateLimiterRate -
                     -0.50952544949442879 * rtDW.Filter_FILT_STATES[0]) - 0.0 *
    rtDW.Filter_FILT_STATES[1];
  rtb_RateLimiter = (rateLimiterRate + rtDW.Filter_FILT_STATES[0]) + 0.0 *
    rtDW.Filter_FILT_STATES[1];
  rtDW.Filter_FILT_STATES[1] = rtDW.Filter_FILT_STATES[0];
  rtDW.Filter_FILT_STATES[0] = rateLimiterRate;

  // Sum: '<S1>/Sum' incorporates:
  //   Gain: '<S1>/Gain'
  //   Inport: '<Root>/speed_ref'

  rtb_RateLimiter = 0.2 * rtb_RateLimiter + rtU.speed_ref;

  // Switch: '<S2>/Switch' incorporates:
  //   Abs: '<S2>/Abs'
  //   Constant: '<S2>/Constant'
  //   Constant: '<S3>/Constant'
  //   RelationalOperator: '<S3>/Compare'

  if (std::abs(rtb_RateLimiter) <= 0.1) {
    rtb_RateLimiter = 0.0;
  }

  // End of Switch: '<S2>/Switch'

  // RateLimiter: '<S1>/Rate Limiter'
  rateLimiterRate = rtb_RateLimiter - rtDW.PrevY;
  if (rateLimiterRate > 0.06) {
    rtb_RateLimiter = rtDW.PrevY + 0.06;
  } else if (rateLimiterRate < -0.06) {
    rtb_RateLimiter = rtDW.PrevY - 0.06;
  }

  rtDW.PrevY = rtb_RateLimiter;

  // End of RateLimiter: '<S1>/Rate Limiter'

  // Saturate: '<S1>/Saturation'
  if (rtb_RateLimiter > 1.5) {
    // Outport: '<Root>/speed'
    rtY.speed = 1.5;
  } else if (rtb_RateLimiter < 0.0) {
    // Outport: '<Root>/speed'
    rtY.speed = 0.0;
  } else {
    // Outport: '<Root>/speed'
    rtY.speed = rtb_RateLimiter;
  }

  // End of Saturate: '<S1>/Saturation'
}

// Model initialize function
void speed_control::initialize()
{
  // (no initialization code required)
}

const char_T* speed_control::RT_MODEL::getErrorStatus() const
{
  return (errorStatus);
}

void speed_control::RT_MODEL::setErrorStatus(const char_T* const volatile
  aErrorStatus)
{
  (errorStatus = aErrorStatus);
}

// Constructor
speed_control::speed_control() :
  rtU(),
  rtY(),
  rtDW(),
  rtM()
{
  // Currently there is no constructor body generated.
}

// Destructor
// Currently there is no destructor body generated.
speed_control::~speed_control() = default;

// Real-Time Model get method
speed_control::RT_MODEL * speed_control::getRTM()
{
  return (&rtM);
}

//
// File trailer for generated code.
//
// [EOF]
//

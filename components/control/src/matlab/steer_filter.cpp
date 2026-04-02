//
// File: steer_filter.cpp
//
// Code generated for Simulink model 'steer_filter'.
//
// Model version                  : 1.1
// Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
// C/C++ source code generated on : Tue Dec  9 15:19:49 2025
//
// Target selection: ert.tlc
// Embedded hardware selection: ARM Compatible->ARM 7
// Code generation objectives:
//    1. Execution efficiency
//    2. RAM efficiency
// Validation result: Not run
//
#include "steer_filter.h"
#include "rtwtypes.h"

// Model step function
void steer_filter::step()
{
  real_T rateLimiterRate;
  real_T rtb_RateLimiter;

  // S-Function (sdspbiquad): '<S1>/Filter' incorporates:
  //   Inport: '<Root>/angle'
  //   UnitConversion: '<S2>/Unit Conversion'

  // Unit Conversion - from: rad to: deg
  // Expression: output = (57.2958*input) + (0)
  rateLimiterRate = (57.295779513082323 * rtU.angle * 0.013359200027856505 -
                     -1.6474599810769768 * rtDW.Filter_FILT_STATES[0]) -
    0.7008967811884026 * rtDW.Filter_FILT_STATES[1];
  rtb_RateLimiter = (2.0 * rtDW.Filter_FILT_STATES[0] + rateLimiterRate) +
    rtDW.Filter_FILT_STATES[1];
  rtDW.Filter_FILT_STATES[1] = rtDW.Filter_FILT_STATES[0];
  rtDW.Filter_FILT_STATES[0] = rateLimiterRate;

  // RateLimiter: '<S1>/Rate Limiter'
  rateLimiterRate = rtb_RateLimiter - rtDW.PrevY;
  if (rateLimiterRate > 2.0) {
    rtb_RateLimiter = rtDW.PrevY + 2.0;
  } else if (rateLimiterRate < -2.0) {
    rtb_RateLimiter = rtDW.PrevY - 2.0;
  }

  rtDW.PrevY = rtb_RateLimiter;

  // End of RateLimiter: '<S1>/Rate Limiter'

  // Saturate: '<S1>/Saturation'
  if (rtb_RateLimiter > 30.0) {
    // Outport: '<Root>/steer'
    rtY.steer = 30.0;
  } else if (rtb_RateLimiter < -30.0) {
    // Outport: '<Root>/steer'
    rtY.steer = -30.0;
  } else {
    // Outport: '<Root>/steer'
    rtY.steer = rtb_RateLimiter;
  }

  // End of Saturate: '<S1>/Saturation'
}

// Model initialize function
void steer_filter::initialize()
{
  // (no initialization code required)
}

const char_T* steer_filter::RT_MODEL::getErrorStatus() const
{
  return (errorStatus);
}

void steer_filter::RT_MODEL::setErrorStatus(const char_T* const volatile
  aErrorStatus)
{
  (errorStatus = aErrorStatus);
}

// Constructor
steer_filter::steer_filter() :
  rtU(),
  rtY(),
  rtDW(),
  rtM()
{
  // Currently there is no constructor body generated.
}

// Destructor
// Currently there is no destructor body generated.
steer_filter::~steer_filter() = default;

// Real-Time Model get method
steer_filter::RT_MODEL * steer_filter::getRTM()
{
  return (&rtM);
}

//
// File trailer for generated code.
//
// [EOF]
//

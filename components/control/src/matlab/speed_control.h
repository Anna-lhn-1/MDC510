//
// File: speed_control.h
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
#ifndef speed_control_h_
#define speed_control_h_
#include <cmath>
#include "rtwtypes.h"

// Class declaration for model speed_control
class speed_control final
{
  // public data and function members
 public:
  // Block signals and states (default storage) for system '<Root>'
  struct DW {
    real_T Filter_FILT_STATES[2];      // '<S1>/Filter'
    real_T PrevY;                      // '<S1>/Rate Limiter'
  };

  // External inputs (root inport signals with default storage)
  struct ExtU {
    real_T speed_ref;                  // '<Root>/speed_ref'
    real_T station_error;              // '<Root>/station_error'
  };

  // External outputs (root outports fed by signals with default storage)
  struct ExtY {
    real_T speed;                      // '<Root>/speed'
  };

  // Real-time Model Data Structure
  struct RT_MODEL {
    const char_T * volatile errorStatus;
    const char_T* getErrorStatus() const;
    void setErrorStatus(const char_T* const volatile aErrorStatus);
  };

  // Copy Constructor
  speed_control(speed_control const&) = delete;

  // Assignment Operator
  speed_control& operator= (speed_control const&) & = delete;

  // Move Constructor
  speed_control(speed_control &&) = delete;

  // Move Assignment Operator
  speed_control& operator= (speed_control &&) = delete;

  // Real-Time Model get method
  speed_control::RT_MODEL * getRTM();

  // External inputs
  ExtU rtU;

  // External outputs
  ExtY rtY;

  // model initialize function
  static void initialize();

  // model step function
  void step();

  // Constructor
  speed_control();

  // Destructor
  ~speed_control();

  // private data and function members
 private:
  // Block states
  DW rtDW;

  // Real-Time Model
  RT_MODEL rtM;
};

//-
//  The generated code includes comments that allow you to trace directly
//  back to the appropriate location in the model.  The basic format
//  is <system>/block_name, where system is the system number (uniquely
//  assigned by Simulink) and block_name is the name of the block.
//
//  Use the MATLAB hilite_system command to trace the generated code back
//  to the model.  For example,
//
//  hilite_system('<S3>')    - opens system 3
//  hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
//
//  Here is the system hierarchy for this model
//
//  '<Root>' : 'speed_control'
//  '<S1>'   : 'speed_control/speed_control'
//  '<S2>'   : 'speed_control/speed_control/Subsystem1'
//  '<S3>'   : 'speed_control/speed_control/Subsystem1/Compare To Constant'

#endif                                 // speed_control_h_

//
// File trailer for generated code.
//
// [EOF]
//

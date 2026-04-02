/******************************************************************************
 * Copyright 2017 The Apollo Authors. All Rights Reserved.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *****************************************************************************/

#include "common/configs/config_gflags.h"

DEFINE_double(steering_angle, 0.0, "steering angle");
DEFINE_double(vehicle_torque, 0.0, "vehicle_torque");
DEFINE_bool(enable_can_test, false, "enable can test");
DEFINE_string(can_send_str, "18C4D2D0,00,00,00,00,00,00,00,00", "can send str");

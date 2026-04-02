/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * Description: main代码模板
 */
#include <iostream>

#include "chassis_swc_manager.h"
#include "mdc/chassis_swc_logger.h"

void LogSetting() {
  FLAGS_log_dir = "../log/";
  FLAGS_stderrthreshold = google::GLOG_INFO;
  FLAGS_alsologtostderr = true;
  FLAGS_colorlogtostderr = true;
  FLAGS_minloglevel = google::GLOG_INFO;
  FLAGS_v = 4;
}

int32_t main(int32_t argc, char* argv[]) {
  (void)argc;
  (void)argv;
  google::InitGoogleLogging(argv[0]);
  google::ParseCommandLineFlags(&argc, &argv, true);
  LogSetting();
  const std::string config_file = "../conf/chassis.conf";
  if (!gflags::ReadFromFlagsFile(config_file, argv[0], true)) {
    AERROR << "Failed to load: " << config_file;
    return -1;
  }
  try {
    mdc::chassis_swc::ChassisSwcManager chassis_swcManager;
    return chassis_swcManager.Execute();
  } catch (const std::exception& exc) {
    std::cerr << "ChassisSwc process catch an exception: " << exc.what()
              << &std::endl;
  } catch (...) {
    std::cerr << "ChassisSwc process catch an unknown exception" << &std::endl;
  }
  return 0;
}
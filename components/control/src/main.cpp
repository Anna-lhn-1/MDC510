/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * Description: main代码模板
 */
#include <iostream>

#include "common/log.h"
#include "control_manager.h"
#include "mdc/control_logger.h"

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

  const std::string config_file = "../conf/control.conf";

  if (!gflags::ReadFromFlagsFile(config_file, argv[0], true)) {
    AERROR << "Failed to load: " << config_file;
    return -1;
  }

  if (!mdc::visual::Connect()) {
    AERROR << "Failed to parse the MViz server address, or a visualization "
              "client has been created.";
    return -1;
  }

  try {
    mdc::control::ControlManager controlManager;
    return controlManager.Execute();
  } catch (const std::exception& exc) {
    std::cerr << "Control process catch an exception: " << exc.what()
              << &std::endl;
  } catch (...) {
    std::cerr << "Control process catch an unknown exception" << &std::endl;
  }
  return 0;
}
/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * Description: main代码模板
 */
#include <iostream>
#include "camera_tracker_manager.h"
#include "mdc/camera_tracker_logger.h"

int32_t main(int32_t argc, char* argv[])
{
    (void)argc;
    (void)argv;
    try {
        mdc::camera_tracker::CameraTrackerManager camera_trackerManager;
        return camera_trackerManager.Execute();
    } catch (const std::exception &exc) {
        std::cerr << "CameraTracker process catch an exception: " << exc.what() << &std::endl;
    } catch (...) {
        std::cerr << "CameraTracker process catch an unknown exception" << &std::endl;
    }
    return 0;
}
/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * Description: main代码模板
 */
#include <iostream>
#include "camera_det_manager.h"
#include "mdc/camera_det_logger.h"

int32_t main(int32_t argc, char* argv[])
{
    (void)argc;
    (void)argv;
    try {
        mdc::camera_det::CameraDetManager camera_detManager;
        return camera_detManager.Execute();
    } catch (const std::exception &exc) {
        std::cerr << "CameraDet process catch an exception: " << exc.what() << &std::endl;
    } catch (...) {
        std::cerr << "CameraDet process catch an unknown exception" << &std::endl;
    }
    return 0;
}
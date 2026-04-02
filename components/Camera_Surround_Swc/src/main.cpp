/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * Description: main代码模板
 */
#include <iostream>
#include "camera_surround_swc_manager.h"
#include "mdc/camera_surround_swc_logger.h"

int32_t main(int32_t argc, char* argv[])
{
    (void)argc;
    (void)argv;
    try {
        mdc::camera_surround_swc::CameraSurroundSwcManager camera_surround_swcManager;
        return camera_surround_swcManager.Execute();
    } catch (const std::exception &exc) {
        std::cerr << "CameraSurroundSwc process catch an exception: " << exc.what() << &std::endl;
    } catch (...) {
        std::cerr << "CameraSurroundSwc process catch an unknown exception" << &std::endl;
    }
    return 0;
}
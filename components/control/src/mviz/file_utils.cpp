/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * Description:MViz data文件读取相关帮助类
 * Create: 2021-08-12
 */
#include "mviz/file_utils.h"

ara::core::Vector<uint8_t> FileUtils::ReadBinaryDataFile(
    const std::string &filePath) {
  ara::core::Vector<uint8_t> fileContent{};
  if (ReadFile(filePath, fileContent) != ERROR && fileContent.empty()) {
    ara::log::Logger &logger =
        CreateLogger("VIZS", "FileHelper", ara::log::LogLevel::kVerbose);
    logger.LogWarn() << "The file is empty. The file is " << filePath;
    return {};
  }
  return fileContent;
}

/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2021. All rights reserved.
 * Description:  神经网络推理封装
 */

#include "mdc/image_nn_inference.h"

#include "adsfi/adb/include/imageprocess/convert_color.h"
#include "adsfi/adb/include/imageprocess/image.h"
#include "adsfi/adb/include/imageprocess/resize.h"

using namespace CameraDetection;
using namespace Adsfi;

/**
 * @brief 加载模型，并设置模型的输入输出
 *
 */
bool ImageNnInference::LoadModelPrepareInputOutput() {
  if (HafDNNModelInitialize(dnnHandle, modelFile) != HAF_SUCCESS) {
    HAF_LOG_ERROR << "Init nn model failed!";
    return false;
  }
  constexpr uint32_t imgInfoSize{4U};
  constexpr int32_t RGB_SCALE = 3;
  size_t index = 0U;
  if (HafDNNModelCreateInput(dnnHandle, index,
                             dvppOutput.width * dvppOutput.height * RGB_SCALE,
                             dvppOutput.rawData) != HAF_SUCCESS) {
    HAF_LOG_ERROR << "Create nn input failed!";
    (void)HafDNNRelease(dnnHandle);
    return false;
  }
  // index++;
  // if (HafDNNModelCreateInput(dnnHandle, index, imgInfoSize *
  // sizeof(float32_t),
  //                            imgInfo.data()) != HAF_SUCCESS) {
  //   HAF_LOG_ERROR << "Create nn input failed!";
  //   (void)HafDNNRelease(dnnHandle);
  //   return false;
  // }
  if (HafDNNModelCreateOutput(dnnHandle) != HAF_SUCCESS) {
    HAF_LOG_ERROR << "Create nn output failed!";
    (void)HafDNNRelease(dnnHandle);
    return false;
  }
  return true;
}

/**
 * @brief
 * 这个API用于准备神经网络推理的过程。如果是多个线程的推理过程，每个线程里面要做一次初始化。
 *
 */
bool ImageNnInference::Initialize() {
  // 每个线程需要创建一次context
  if (HafCreateContext(context) != HAF_SUCCESS) {
    HAF_LOG_ERROR << "Create context failed";
    return false;
  }
  if (!LoadModelPrepareInputOutput()) {
    HAF_LOG_ERROR << "Load model prepare input/output failed.";
    return false;
  }
  if (HafStreamCreate(stream) != HAF_SUCCESS) {
    HAF_LOG_ERROR << "Create stream failed!";
    (void)HafDNNRelease(dnnHandle);
    return false;
  }
  if (HafCreateChannel(channelId) != HAF_SUCCESS) {
    HAF_LOG_ERROR << "HafCreateChannel fail";
    return false;
  }
  HAF_LOG_INFO << "Initialize NN finished.";
  return true;
}

HafStatus ImageNnInference::DNNModelUpdateInput(void* const buffer,
                                                const size_t bufferSize,
                                                const size_t index) {
  return HafDNNModelUpdateInput(dnnHandle, buffer, bufferSize, index);
}

HafStatus ImageNnInference::DNNModelProcess() {
  return HafDNNModelProcess(dnnHandle);
}

HafStatus ImageNnInference::DNNModelGetOutputBuffer(const size_t index,
                                                    void** buffer,
                                                    size_t bufferSize) {
  return HafDNNModelGetOutputBuffer(dnnHandle, index, buffer, bufferSize);
}

bool ImageNnInference::ImageResize(ImageData& inputImage,
                                   ImageData& outputImage,
                                   const HafImageInterpolationType type) {
  if (!dvppMemoryPrepared) {
    HAF_LOG_ERROR
        << "Dvpp memory not prepared. Call method PrepareDvppMemory first.";
    return false;
  }

  if (inputImage.rawData == nullptr && inputImage.mbufData == 0) {
    HAF_LOG_ERROR << "Input image is null";
    return false;
  }

  // 打印关键调试信息
  // HAF_LOG_INFO << "[Resize] in W=" << inputImage.width
  //              << " H=" << inputImage.height << " type=" <<
  //              inputImage.imageType
  //              << " bufType=" << inputImage.bufferType;

  // 把 CPU/MBUF/DVPP 任意输入拷到预申请的 DVPP 输入
  auto ret = HafMemcpyToDvpp(inputImage, dvppInput);
  if (ret != HAF_SUCCESS) {
    HAF_LOG_ERROR << "Copy image to dvpp failed, ret=" << ret;
    return false;
  }

  // 只有来源是 MBUF 并且由我们接管释放责任时，才去销毁
  if (inputImage.bufferType == HAF_BUFFER_MBUF && inputImage.mbufData != 0) {
    auto d = HafImageDestroy(inputImage);
    if (d != HAF_SUCCESS) {
      HAF_LOG_WARN << "Destroy inputImage (mbuf) failed, ret=" << d;
    }
  }

  // 注意插值常量名：HAF_INTER_LINEAR
  ret = HafImageResize(channelId, dvppInput, dvppOutput, HAF_INTER_LINEAR);
  if (ret != HAF_SUCCESS) {
    HAF_LOG_ERROR << "Resize failed, ret=" << ret;
    return false;
  }

  outputImage = dvppOutput;
  // HAF_LOG_INFO << "[Resize] out W=" << outputImage.width
  //              << " H=" << outputImage.height
  //              << " type=" << outputImage.imageType
  //              << " bufType=" << outputImage.bufferType;
  return true;
}

// bool ImageNnInference::ImageResize(ImageData& inputImage,
//                                    ImageData& outputImage,
//                                    const HafImageInterpolationType type) {
//   if (!dvppMemoryPrepared) {
//     HAF_LOG_ERROR
//         << "Dvpp memory not prepared. Call method PrepareDvppMemory first.";
//     return false;
//   }
//   // if (inputImage.rawData == nullptr) {
//   //   HAF_LOG_ERROR << "Input image is null";
//   //   return false;
//   // }
//   // if (HafMemcpyToDvpp(inputImage, dvppInput) != HAF_SUCCESS) {
//   //   HAF_LOG_ERROR << "Copy image to dvpp failed";
//   //   return false;
//   // }
//   // // mbuf图像使用结束后手动释放
//   // if (HafImageDestroy(inputImage) != HAF_SUCCESS) {
//   //   HAF_LOG_ERROR << "Destroy inputImage buffer failed.";
//   // }
//   // if (HafImageResize(channelId, dvppInput, dvppOutput, type) !=
//   HAF_SUCCESS)
//   // {
//   //   HAF_LOG_ERROR << "Resize failed.";
//   //   return false;
//   // }

//   if (inputImage.bufferType == HAF_BUFFER_CPU) {
//     // CPU → 你预先 malloc 的 dvppInput
//     if (inputImage.rawData == nullptr) {
//       HAF_LOG_ERROR << "Input image is null";
//       return false;
//     }
//     if (HafMemcpyToDvpp(inputImage, dvppInput) != HAF_SUCCESS) {
//       HAF_LOG_ERROR << "Copy image to dvpp failed";
//       return false;
//     }
//     if (HafImageResize(channelId, dvppInput, dvppOutput, type) !=
//     HAF_SUCCESS) {
//       HAF_LOG_ERROR << "Resize failed.";
//       return false;
//     }
//   } else {  // HAF_BUFFER_MBUF：上游就是 MBUF，零拷贝直通
//     if (HafImageResize(channelId, inputImage, dvppOutput, type) !=
//         HAF_SUCCESS) {
//       HAF_LOG_ERROR << "Resize failed.";
//       return false;
//     }
//   }

//   outputImage = dvppOutput;
//   return true;
// }

bool ImageNnInference::PrepareDvppMemory(const ImageData& imgIn,
                                         const ImageData& imgOut) {
  // 从入参获取 图像大小和类型、buffer类型
  dvppInput = imgIn;  // 获取输入图片的width/height/imageType信息
  dvppInput.bufferType = HAF_BUFFER_DVPP;

  dvppOutput = imgOut;  // 获取输出图片的width/height/imageType信息
  dvppOutput.bufferType = HAF_BUFFER_DVPP;
  dvppOutput.imageType = HAF_IMAGE_RGB_UINT8;
  // 根据图片的width/height/imageType信息计算要多少DVPP内存空间
  if (HafImageMallocAligned(dvppInput) != HAF_SUCCESS) {
    HAF_LOG_ERROR << "Apply for DVPP memory failed. Input part.";
    return false;
  }
  if (HafImageMallocAligned(dvppOutput) != HAF_SUCCESS) {
    HAF_LOG_ERROR << "Apply for DVPP memory failed. Output part.";
    return false;
  }
  dvppMemoryPrepared = true;
  return true;
}

void ImageNnInference::DestoryDvppMemory() {
  if (HafImageDestroy(dvppInput) != HAF_SUCCESS) {
    HAF_LOG_ERROR << "Destroy dvpp input buffer failed.";
  }
  if (HafImageDestroy(dvppOutput) != HAF_SUCCESS) {
    HAF_LOG_ERROR << "Destroy dvpp output buffer failed.";
  }
  return;
}

ImageNnInference::~ImageNnInference() {
  (void)DestoryDvppMemory();
  (void)HafSetCurrentContext(context);
  (void)HafStreamDestroy(stream);
  (void)HafDNNRelease(dnnHandle);
  (void)HafDestroyChannel(channelId);
  (void)HafDestroyContext(context);
}

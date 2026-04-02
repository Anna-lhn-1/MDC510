/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef MDC_CAM_CAMERA_CAMERAINTERNALDATAMETHODSERVICEINTERFACE_SKELETON_H
#define MDC_CAM_CAMERA_CAMERAINTERNALDATAMETHODSERVICEINTERFACE_SKELETON_H

#include "ara/com/internal/skeleton/skeleton_adapter.h"
#include "ara/com/internal/skeleton/event_adapter.h"
#include "ara/com/internal/skeleton/field_adapter.h"
#include "ara/com/internal/skeleton/method_adapter.h"
#include "ara/com/crc_verification.h"
#include "mdc/cam/camera/camerainternaldatamethodserviceinterface_common.h"
#include <cstdint>

namespace mdc {
namespace cam {
namespace camera {
namespace skeleton {
namespace events
{
}

namespace methods
{
    using GetCameraInternalDataHandle = ara::com::internal::skeleton::method::MethodAdapter;
    static constexpr ara::com::internal::EntityId CameraInternalDataMethodServiceInterfaceGetCameraInternalDataId = 37965U; //GetCameraInternalData_method_hash
}

namespace fields
{
}

class CameraInternalDataMethodServiceInterfaceSkeleton {
private:
    std::unique_ptr<ara::com::internal::skeleton::SkeletonAdapter> skeletonAdapter;
    void ConstructSkeleton(const ara::com::MethodCallProcessingMode mode)
    {
        if (mode == ara::com::MethodCallProcessingMode::kEvent) {
            if (!(skeletonAdapter->SetMethodThreadNumber(skeletonAdapter->GetMethodThreadNumber(1U), 1024U))) {
#ifndef NOT_SUPPORT_EXCEPTIONS
                ara::core::ErrorCode errorcode(ara::com::ComErrc::kNetworkBindingFailure);
                throw ara::com::ComException(std::move(errorcode));
#else
                std::cerr << "Error: Not support exception, create skeleton failed!" << std::endl;
#endif
            }
        }
        const ara::core::Result<void> resultGetCameraInternalData = GetCameraInternalDataHandle.Initialize<ara::core::Future<GetCameraInternalDataOutput>>();
        ThrowError(resultGetCameraInternalData);
    }

    CameraInternalDataMethodServiceInterfaceSkeleton& operator=(const CameraInternalDataMethodServiceInterfaceSkeleton&) = delete;

    static void ThrowError(const ara::core::Result<void>& result)
    {
        if (!(result.HasValue())) {
#ifndef NOT_SUPPORT_EXCEPTIONS
            ara::core::ErrorCode errorcode(result.Error());
            throw ara::com::ComException(std::move(errorcode));
#else
            std::cerr << "Error: Not support exception, create skeleton failed!" << std::endl;
#endif
        }
    }
public:
    using GetCameraInternalDataOutput = mdc::cam::camera::methods::GetCameraInternalData::Output;
    
    class ConstructionToken {
    public:
        explicit ConstructionToken(const ara::com::InstanceIdentifier& instanceId,
            const ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
            : processMode(mode),
              ptr(std::make_unique<ara::com::internal::skeleton::SkeletonAdapter>(::mdc::cam::camera::CameraInternalDataMethodServiceInterface::ServiceIdentifier, instanceId, mode)),
              GetCameraInternalDataHandle(ptr->GetSkeleton(), methods::CameraInternalDataMethodServiceInterfaceGetCameraInternalDataId, ::mdc::cam::camera::CameraInternalDataMethodServiceInterface::ServiceIdentifier, instanceId, mode){
        }

        explicit ConstructionToken(const ara::core::InstanceSpecifier& instanceSpec,
            const ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
            : processMode(mode),
              ptr(std::make_unique<ara::com::internal::skeleton::SkeletonAdapter>(::mdc::cam::camera::CameraInternalDataMethodServiceInterface::ServiceIdentifier, instanceSpec, mode)),
              GetCameraInternalDataHandle(ptr->GetSkeleton(), methods::CameraInternalDataMethodServiceInterfaceGetCameraInternalDataId, ::mdc::cam::camera::CameraInternalDataMethodServiceInterface::ServiceIdentifier, instanceSpec, mode){
        }

        explicit ConstructionToken(const ara::com::InstanceIdentifierContainer instanceContainer,
            const ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
            : processMode(mode),
              ptr(std::make_unique<ara::com::internal::skeleton::SkeletonAdapter>(::mdc::cam::camera::CameraInternalDataMethodServiceInterface::ServiceIdentifier, instanceContainer, mode)),
              GetCameraInternalDataHandle(ptr->GetSkeleton(), methods::CameraInternalDataMethodServiceInterfaceGetCameraInternalDataId, ::mdc::cam::camera::CameraInternalDataMethodServiceInterface::ServiceIdentifier, instanceContainer, mode){
        }

        ConstructionToken(ConstructionToken&& other)
            : processMode(std::move(other.processMode)),
              ptr(std::move(other.ptr)),
              GetCameraInternalDataHandle(std::move(other.GetCameraInternalDataHandle)){
        }
        ConstructionToken& operator=(ConstructionToken && other)
        {
            if (&other != this) {
                processMode = std::move(other.processMode);
                ptr = std::move(other.ptr);
                GetCameraInternalDataHandle = std::move(other.GetCameraInternalDataHandle);
            }
            return *this;
        }
        ConstructionToken(const ConstructionToken&) = delete;
        ConstructionToken& operator = (const ConstructionToken&) = delete;
        std::unique_ptr<ara::com::internal::skeleton::SkeletonAdapter> GetSkeletonAdapter()
        {
            return std::move(ptr);
        }
        methods::GetCameraInternalDataHandle GetGetCameraInternalDataHandle()
        {
            return std::move(GetCameraInternalDataHandle);
        }
        ara::core::Result<void> Initialize()
        {
            ara::core::Result<void> initResult;
            do {
                if (processMode == ara::com::MethodCallProcessingMode::kEvent) {
                    if(!ptr->SetMethodThreadNumber(ptr->GetMethodThreadNumber(1U), 1024U)) {
                        ara::core::ErrorCode errorCode(ara::com::ComErrc::kNetworkBindingFailure);
                        initResult.EmplaceError(errorCode);
                        break;
                    }
                }
                initResult = GetCameraInternalDataHandle.Initialize<ara::core::Future<GetCameraInternalDataOutput>>();
                if (!initResult.HasValue()) {
                    break;
                }
            } while(false);

            return initResult;
        }
    private:
        ara::com::MethodCallProcessingMode processMode;
        std::unique_ptr<ara::com::internal::skeleton::SkeletonAdapter> ptr;
        methods::GetCameraInternalDataHandle GetCameraInternalDataHandle;
    };
    explicit CameraInternalDataMethodServiceInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceId,
                           const ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
        : skeletonAdapter(std::make_unique<ara::com::internal::skeleton::SkeletonAdapter>(::mdc::cam::camera::CameraInternalDataMethodServiceInterface::ServiceIdentifier, instanceId, mode)),
          GetCameraInternalDataHandle(skeletonAdapter->GetSkeleton(), methods::CameraInternalDataMethodServiceInterfaceGetCameraInternalDataId, ::mdc::cam::camera::CameraInternalDataMethodServiceInterface::ServiceIdentifier, instanceId, mode){
        ConstructSkeleton(mode);
    }

    explicit CameraInternalDataMethodServiceInterfaceSkeleton(const ara::core::InstanceSpecifier& instanceSpec,
                           const ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
        :skeletonAdapter(std::make_unique<ara::com::internal::skeleton::SkeletonAdapter>(::mdc::cam::camera::CameraInternalDataMethodServiceInterface::ServiceIdentifier, instanceSpec, mode)),
          GetCameraInternalDataHandle(skeletonAdapter->GetSkeleton(), methods::CameraInternalDataMethodServiceInterfaceGetCameraInternalDataId, ::mdc::cam::camera::CameraInternalDataMethodServiceInterface::ServiceIdentifier, instanceSpec, mode){
        ConstructSkeleton(mode);
    }

    explicit CameraInternalDataMethodServiceInterfaceSkeleton(const ara::com::InstanceIdentifierContainer instanceContainer,
                           const ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
        :skeletonAdapter(std::make_unique<ara::com::internal::skeleton::SkeletonAdapter>(::mdc::cam::camera::CameraInternalDataMethodServiceInterface::ServiceIdentifier, instanceContainer, mode)),
          GetCameraInternalDataHandle(skeletonAdapter->GetSkeleton(), methods::CameraInternalDataMethodServiceInterfaceGetCameraInternalDataId, ::mdc::cam::camera::CameraInternalDataMethodServiceInterface::ServiceIdentifier, instanceContainer, mode){
        ConstructSkeleton(mode);
    }

    CameraInternalDataMethodServiceInterfaceSkeleton(const CameraInternalDataMethodServiceInterfaceSkeleton&) = delete;

    CameraInternalDataMethodServiceInterfaceSkeleton(CameraInternalDataMethodServiceInterfaceSkeleton&&) = default;
    CameraInternalDataMethodServiceInterfaceSkeleton& operator=(CameraInternalDataMethodServiceInterfaceSkeleton&&) = default;
    CameraInternalDataMethodServiceInterfaceSkeleton(ConstructionToken&& token) noexcept
        : skeletonAdapter(token.GetSkeletonAdapter()),
          GetCameraInternalDataHandle(token.GetGetCameraInternalDataHandle()){
    }

    static ara::core::Result<ConstructionToken> Preconstruct(
        ara::com::InstanceIdentifier instanceId,
        const ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
    {
        ConstructionToken token(instanceId, mode);
        const auto initResult = token.Initialize();
        ara::core::Result<ConstructionToken> result(std::move(token));
        if (!initResult.HasValue()) {
            const ara::core::ErrorCode errorCode(initResult.Error());
            result.EmplaceError(errorCode);
        }
        return result;
    }

    static ara::core::Result<ConstructionToken> Preconstruct(
        ara::core::InstanceSpecifier instanceSpec,
        const ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
    {
        ConstructionToken token(instanceSpec, mode);
        const auto initResult = token.Initialize();
        ara::core::Result<ConstructionToken> result(std::move(token));
        if (!initResult.HasValue()) {
            const ara::core::ErrorCode errorCode(initResult.Error());
            result.EmplaceError(errorCode);
        }
        return result;
    }

    static ara::core::Result<ConstructionToken> Preconstruct(
        ara::com::InstanceIdentifierContainer instanceIdContainer,
        const ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
    {
        ConstructionToken token(instanceIdContainer, mode);
        const auto initResult = token.Initialize();
        ara::core::Result<ConstructionToken> result(std::move(token));
        if (!initResult.HasValue()) {
            const ara::core::ErrorCode errorCode(initResult.Error());
            result.EmplaceError(errorCode);
        }
        return result;
    }

    virtual ~CameraInternalDataMethodServiceInterfaceSkeleton()
    {
        StopOfferService();
    }

    void OfferService()
    {
        skeletonAdapter->RegisterE2EErrorHandler(&CameraInternalDataMethodServiceInterfaceSkeleton::E2EErrorHandler, *this);
        skeletonAdapter->RegisterMethod(&CameraInternalDataMethodServiceInterfaceSkeleton::GetCameraInternalData, *this, methods::CameraInternalDataMethodServiceInterfaceGetCameraInternalDataId);
        skeletonAdapter->OfferService();
    }
    void StopOfferService()
    {
        skeletonAdapter->StopOfferService();
    }
    ara::core::Future<bool> ProcessNextMethodCall()
    {
        return skeletonAdapter->ProcessNextMethodCall();
    }
    bool SetMethodThreadNumber(const std::uint16_t& number, const std::uint16_t& queueSize)
    {
        return skeletonAdapter->SetMethodThreadNumber(number, queueSize);
    }

    virtual ara::core::Future<GetCameraInternalDataOutput> GetCameraInternalData(const ::Int32& camId) = 0;
    virtual void E2EErrorHandler(ara::com::e2e::E2EErrorCode, ara::com::e2e::DataID, ara::com::e2e::MessageCounter){}

    methods::GetCameraInternalDataHandle GetCameraInternalDataHandle;
};
} // namespace skeleton
} // namespace camera
} // namespace cam
} // namespace mdc

#endif // MDC_CAM_CAMERA_CAMERAINTERNALDATAMETHODSERVICEINTERFACE_SKELETON_H

/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef MDC_CAM_CAMERA_CAMERAENCODEDMBUFSERVICEINTERFACE_SKELETON_H
#define MDC_CAM_CAMERA_CAMERAENCODEDMBUFSERVICEINTERFACE_SKELETON_H

#include "ara/com/internal/skeleton/skeleton_adapter.h"
#include "ara/com/internal/skeleton/event_adapter.h"
#include "ara/com/internal/skeleton/field_adapter.h"
#include "ara/com/internal/skeleton/method_adapter.h"
#include "ara/com/crc_verification.h"
#include "mdc/cam/camera/cameraencodedmbufserviceinterface_common.h"
#include <cstdint>

namespace mdc {
namespace cam {
namespace camera {
namespace skeleton {
namespace events
{
    using cameraEncodedMbufEvent = ara::com::internal::skeleton::event::EventAdapter<::ara::camera::CameraEncodedMbufStruct>;
    static constexpr ara::com::internal::EntityId CameraEncodedMbufServiceInterfacecameraEncodedMbufEventId = 27111U; //cameraEncodedMbufEvent_event_hash
}

namespace methods
{
}

namespace fields
{
}

class CameraEncodedMbufServiceInterfaceSkeleton {
private:
    std::unique_ptr<ara::com::internal::skeleton::SkeletonAdapter> skeletonAdapter;
    void ConstructSkeleton(const ara::com::MethodCallProcessingMode mode)
    {
        if (mode == ara::com::MethodCallProcessingMode::kEvent) {
            if (!(skeletonAdapter->SetMethodThreadNumber(skeletonAdapter->GetMethodThreadNumber(0U), 1024U))) {
#ifndef NOT_SUPPORT_EXCEPTIONS
                ara::core::ErrorCode errorcode(ara::com::ComErrc::kNetworkBindingFailure);
                throw ara::com::ComException(std::move(errorcode));
#else
                std::cerr << "Error: Not support exception, create skeleton failed!" << std::endl;
#endif
            }
        }
        const ara::core::Result<void> resultcameraEncodedMbufEvent = cameraEncodedMbufEvent.Initialize();
        ThrowError(resultcameraEncodedMbufEvent);
    }

    CameraEncodedMbufServiceInterfaceSkeleton& operator=(const CameraEncodedMbufServiceInterfaceSkeleton&) = delete;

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
    class ConstructionToken {
    public:
        explicit ConstructionToken(const ara::com::InstanceIdentifier& instanceId,
            const ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
            : processMode(mode),
              ptr(std::make_unique<ara::com::internal::skeleton::SkeletonAdapter>(::mdc::cam::camera::CameraEncodedMbufServiceInterface::ServiceIdentifier, instanceId, mode)),
              cameraEncodedMbufEvent(ptr->GetSkeleton(), events::CameraEncodedMbufServiceInterfacecameraEncodedMbufEventId, ::mdc::cam::camera::CameraEncodedMbufServiceInterface::ServiceIdentifier, instanceId){
        }

        explicit ConstructionToken(const ara::core::InstanceSpecifier& instanceSpec,
            const ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
            : processMode(mode),
              ptr(std::make_unique<ara::com::internal::skeleton::SkeletonAdapter>(::mdc::cam::camera::CameraEncodedMbufServiceInterface::ServiceIdentifier, instanceSpec, mode)),
              cameraEncodedMbufEvent(ptr->GetSkeleton(), events::CameraEncodedMbufServiceInterfacecameraEncodedMbufEventId, ::mdc::cam::camera::CameraEncodedMbufServiceInterface::ServiceIdentifier, instanceSpec){
        }

        explicit ConstructionToken(const ara::com::InstanceIdentifierContainer instanceContainer,
            const ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
            : processMode(mode),
              ptr(std::make_unique<ara::com::internal::skeleton::SkeletonAdapter>(::mdc::cam::camera::CameraEncodedMbufServiceInterface::ServiceIdentifier, instanceContainer, mode)),
              cameraEncodedMbufEvent(ptr->GetSkeleton(), events::CameraEncodedMbufServiceInterfacecameraEncodedMbufEventId, ::mdc::cam::camera::CameraEncodedMbufServiceInterface::ServiceIdentifier, instanceContainer){
        }

        ConstructionToken(ConstructionToken&& other)
            : processMode(std::move(other.processMode)),
              ptr(std::move(other.ptr)),
              cameraEncodedMbufEvent(std::move(other.cameraEncodedMbufEvent)){
        }
        ConstructionToken& operator=(ConstructionToken && other)
        {
            if (&other != this) {
                processMode = std::move(other.processMode);
                ptr = std::move(other.ptr);
                cameraEncodedMbufEvent = std::move(other.cameraEncodedMbufEvent);
            }
            return *this;
        }
        ConstructionToken(const ConstructionToken&) = delete;
        ConstructionToken& operator = (const ConstructionToken&) = delete;
        std::unique_ptr<ara::com::internal::skeleton::SkeletonAdapter> GetSkeletonAdapter()
        {
            return std::move(ptr);
        }
        events::cameraEncodedMbufEvent GetcameraEncodedMbufEvent()
        {
            return std::move(cameraEncodedMbufEvent);
        }
        ara::core::Result<void> Initialize()
        {
            ara::core::Result<void> initResult;
            do {
                if (processMode == ara::com::MethodCallProcessingMode::kEvent) {
                    if(!ptr->SetMethodThreadNumber(ptr->GetMethodThreadNumber(0U), 1024U)) {
                        ara::core::ErrorCode errorCode(ara::com::ComErrc::kNetworkBindingFailure);
                        initResult.EmplaceError(errorCode);
                        break;
                    }
                }
                initResult = cameraEncodedMbufEvent.Initialize();
                if (!initResult.HasValue()) {
                    break;
                }
            } while(false);

            return initResult;
        }
    private:
        ara::com::MethodCallProcessingMode processMode;
        std::unique_ptr<ara::com::internal::skeleton::SkeletonAdapter> ptr;
        events::cameraEncodedMbufEvent cameraEncodedMbufEvent;
    };
    explicit CameraEncodedMbufServiceInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceId,
                           const ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
        : skeletonAdapter(std::make_unique<ara::com::internal::skeleton::SkeletonAdapter>(::mdc::cam::camera::CameraEncodedMbufServiceInterface::ServiceIdentifier, instanceId, mode)),
          cameraEncodedMbufEvent(skeletonAdapter->GetSkeleton(), events::CameraEncodedMbufServiceInterfacecameraEncodedMbufEventId, ::mdc::cam::camera::CameraEncodedMbufServiceInterface::ServiceIdentifier, instanceId){
        ConstructSkeleton(mode);
    }

    explicit CameraEncodedMbufServiceInterfaceSkeleton(const ara::core::InstanceSpecifier& instanceSpec,
                           const ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
        :skeletonAdapter(std::make_unique<ara::com::internal::skeleton::SkeletonAdapter>(::mdc::cam::camera::CameraEncodedMbufServiceInterface::ServiceIdentifier, instanceSpec, mode)),
          cameraEncodedMbufEvent(skeletonAdapter->GetSkeleton(), events::CameraEncodedMbufServiceInterfacecameraEncodedMbufEventId, ::mdc::cam::camera::CameraEncodedMbufServiceInterface::ServiceIdentifier, instanceSpec){
        ConstructSkeleton(mode);
    }

    explicit CameraEncodedMbufServiceInterfaceSkeleton(const ara::com::InstanceIdentifierContainer instanceContainer,
                           const ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
        :skeletonAdapter(std::make_unique<ara::com::internal::skeleton::SkeletonAdapter>(::mdc::cam::camera::CameraEncodedMbufServiceInterface::ServiceIdentifier, instanceContainer, mode)),
          cameraEncodedMbufEvent(skeletonAdapter->GetSkeleton(), events::CameraEncodedMbufServiceInterfacecameraEncodedMbufEventId, ::mdc::cam::camera::CameraEncodedMbufServiceInterface::ServiceIdentifier, instanceContainer){
        ConstructSkeleton(mode);
    }

    CameraEncodedMbufServiceInterfaceSkeleton(const CameraEncodedMbufServiceInterfaceSkeleton&) = delete;

    CameraEncodedMbufServiceInterfaceSkeleton(CameraEncodedMbufServiceInterfaceSkeleton&&) = default;
    CameraEncodedMbufServiceInterfaceSkeleton& operator=(CameraEncodedMbufServiceInterfaceSkeleton&&) = default;
    CameraEncodedMbufServiceInterfaceSkeleton(ConstructionToken&& token) noexcept
        : skeletonAdapter(token.GetSkeletonAdapter()),
          cameraEncodedMbufEvent(token.GetcameraEncodedMbufEvent()){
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

    virtual ~CameraEncodedMbufServiceInterfaceSkeleton()
    {
        StopOfferService();
    }

    void OfferService()
    {
        skeletonAdapter->RegisterE2EErrorHandler(&CameraEncodedMbufServiceInterfaceSkeleton::E2EErrorHandler, *this);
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

    virtual void E2EErrorHandler(ara::com::e2e::E2EErrorCode, ara::com::e2e::DataID, ara::com::e2e::MessageCounter){}

    events::cameraEncodedMbufEvent cameraEncodedMbufEvent;
};
} // namespace skeleton
} // namespace camera
} // namespace cam
} // namespace mdc

#endif // MDC_CAM_CAMERA_CAMERAENCODEDMBUFSERVICEINTERFACE_SKELETON_H

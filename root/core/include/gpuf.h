#pragma once


#include "Image.h"
#include "vulkan/vulkan.hpp"
#include <array>
#include <cglm/types.h>
#include <memory>
#include <vector>
#include <vulkan/vulkan_core.h>
#include "cpuf.h"

namespace Nova::Graphics {

    namespace CreateInfo {
        struct GPUFLow {
            vk::Format format;
        };
    };

    struct Attachment {
        vk::Format format;
        vk::AttachmentLoadOp loadOp = vk::AttachmentLoadOp::eClear;
        vk::AttachmentStoreOp storeOp = vk::AttachmentStoreOp::eStore;
        vk::ClearValue clear{};

        vk::ImageView resolveView = nullptr;
        vk::ResolveModeFlagBits resolveMode = vk::ResolveModeFlagBits::eNone;
    };

    struct AttachmentSet {
        std::vector<Attachment> colors;
        std::vector<Attachment> depth;
    };

    struct GPUFLow {
        AttachmentSet set;
        std::array<vk::CommandBuffer, 64>*job;
        vk::CommandBuffer stagingCB;
    };

    Attachment makeAttachmentFromRenderTarget(const GE::Render::RenderTarget& target);

    // A GPUFlow should be used for different sources
    class GPUF {
        private:
            std::vector<GPUFLow> sources;
            
        public:
            
    };
};
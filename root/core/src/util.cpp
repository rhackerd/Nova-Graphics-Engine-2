#include "util.hpp"
#include "buffer.h"
#include "commandBuffer.h"

namespace Nova::GE {
    vk::DeviceSize getFormatSize(vk::Format format) {
        switch (format) {
            case vk::Format::eR8G8B8A8Srgb:
            case vk::Format::eR8G8B8A8Unorm:        return 4;
            case vk::Format::eR16G16B16A16Sfloat:   return 8;
            case vk::Format::eR32G32B32A32Sfloat:   return 16;
            case vk::Format::eR8Unorm:              return 1;
            case vk::Format::eR16Unorm:             return 2;
            default:
                printf("device getFormatSize(): unknown format size");
                return 0;
        }
    }

    void UploadToImage(ref<Image> image, void *pixels, ref<CommandBuffer> cb, VmaAllocator allocator) {
        vec2 out;
        image->getExtent(out);
        vk::DeviceSize size = out[0] * out[1] * getFormatSize(image->getFormat());

        auto stagingCI = CreateInfo::Buffer::Builder()
            .setSize(size)
            .asStaging()
            .setAllocator(allocator)
            .build();

        Buffer staging;
        staging.init(stagingCI);
        staging.upload(pixels, size);

        auto cbci = CreateInfo::CommandBuffer::Builder()
            .setCommandBufferCount(1)
            .setPrimary()
            .build();
    }
}
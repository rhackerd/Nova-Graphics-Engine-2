#pragma once
#include "Image.h"
#include "commandBuffer.h"
#include "core.h"

namespace Nova::GE {
    vk::DeviceSize getFormatSize(vk::Format format);
    void UploadToImage(ref<Image> image, void* pixels, ref<CommandBuffer> cb);
};
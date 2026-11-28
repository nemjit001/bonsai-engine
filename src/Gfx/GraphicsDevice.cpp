#include "GraphicsDevice.hpp"

#include "Gfx/Vulkan/VulkanGraphicsDevice.hpp"

namespace Bonsai
{
    GraphicsDevice* GraphicsDevice::TryCreate(GraphicsDeviceDesc const& graphicsDeviceDesc)
    {
        return VulkanGraphicsDevice::TryCreate(graphicsDeviceDesc);
    }

    void GraphicsDevice::Destroy(GraphicsDevice* graphicsDevice)
    {
        delete graphicsDevice;
    }
} // namespace Bonsai

#include "RenderWorld.hpp"

namespace Bonsai
{
    void RenderWorld::Clear()
    {
        // Clear geometry cache
        geometryCache.clear();
        renderMeshes.clear();

        // Clear sampler cache
        samplerCache.clear();
        samplers.clear();

        // Clear texture cache
        textureCache.clear();
        textures.clear();

        // Clear entity mappings
        entityToCamera.clear();
        entityToRenderObject.clear();

        // Clear host side data
        meshes.clear();
        subMeshes.clear();
        materials.clear();
        cameras.clear();
        renderObjects.clear();

        // Release device side data
        cameraBuffer.buffer.Reset();
        meshBuffer.buffer.Reset();
        subMeshBuffer.buffer.Reset();
        materialBuffer.buffer.Reset();
        renderObjectBuffer.buffer.Reset();

        // Clear render queues
        geometryRenderQueue.clear();
    }
} // namespace Bonsai


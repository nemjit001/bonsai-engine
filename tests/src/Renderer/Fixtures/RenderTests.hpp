#pragma once
#ifndef BONSAI_TESTS_RENDER_TESTS
#define BONSAI_TESTS_RENDER_TESTS

#include <gtest/gtest.h>
#include "Gfx/BonsaiGraphics.hpp"
#include "MockGraphicsDevice.hpp"

namespace Bonsai::Test
{
    class RenderTests : public testing::Test
    {
    public:
        inline virtual void SetUp() override
        {
            // Initialize SDL
            ASSERT_TRUE(SDL_Init(SDL_INIT_VIDEO));

            // Create graphics device
            GraphicsDeviceDesc graphicsDeviceDesc{};
            graphicsDeviceDesc.framesInFlight = 1u;

            _graphicsDevice = GraphicsDevice::TryCreate(graphicsDeviceDesc);
            ASSERT_NE(_graphicsDevice, nullptr);
        }

        inline virtual void TearDown() override
        {
            GraphicsDevice::Destroy(_graphicsDevice);
            SDL_Quit();
        }

    protected:
        GraphicsDevice* _graphicsDevice = nullptr;
    };    
} // namespace Bonsai::Test


#endif //BONSAI_TESTS_RENDER_TESTS

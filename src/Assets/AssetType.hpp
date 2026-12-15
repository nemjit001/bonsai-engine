#pragma once
#ifndef BONSAI_ASSET_TYPE_HPP
#define BONSAI_ASSET_TYPE_HPP

#include <cstdint>

namespace Bonsai
{
    using AssetId = uint32_t;

    /// @brief The Asset Type interface must be implemented by assets.
    class AssetType
    {
    public:
        virtual ~AssetType() = default;
    };
} // namespace Bonsai

#endif //BONSAI_ASSET_TYPE_HPP

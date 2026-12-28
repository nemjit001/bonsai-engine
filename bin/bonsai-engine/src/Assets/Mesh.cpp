#include "Mesh.hpp"

namespace Bonsai
{
    Vertex const* Mesh::GetVertices(size_t& outCount) const
    {
        outCount = _vertices.size();
        return _vertices.data();
    }

    Mesh::IndexType const* Mesh::GetIndices(size_t& outCount) const
    {
        outCount = _indices.size();
        return _indices.data();
    }
} // namespace Bonsai

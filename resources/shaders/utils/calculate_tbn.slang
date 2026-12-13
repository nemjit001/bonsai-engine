module calculate_tbn;

/// @brief Calculate the TBN matrix for a normal and tangent vector.
/// @param normal Normal vector.
/// @param tangent Tangent vector.
/// @return The output TBN matrix.
public float3x3 calculateTBN(float3 normal, float3 tangent)
{
    // Reorthogonalize Normal and Tangent
    float3 N = normalize(normal);
    float3 T = normalize(tangent + dot(tangent, N) * N);

    // Calculate Bitangent and output TBN matrix
    float3 B = cross(N, T);
    return float3x3(T, B, N);
}

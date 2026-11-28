module shader_types;

public struct Camera
{
    public float4x4 viewProjectMatrix;
};

public struct Mesh
{
    public uint subMeshOffset;
    public uint materialOffset;
};

public struct SubMesh
{
    public uint materialId;
    public uint vertexOffset;
    public uint indexOffset;
    public uint vertexCount;
    public uint indexCount;
};

public struct Material
{
    public float3 albedo;
    public float metallic;
    public float roughness;
};

public struct RenderObject
{
    public float4x4 modelMatrix;
    public float4x4 normalMatrix;
};

public struct DrawParams
{
    public uint cameraId;
    public uint objectId;
    public uint meshId;
    public uint subMeshId;
};

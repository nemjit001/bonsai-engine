module shader_types;

public static const uint    UNUSED_RESOURCE_ID          = ~0u;
public static const uint    MATERIAL_TEXTURE_SLOT_COUNT = 4;

public static const uint    MATERIAL_TEXTURE_SLOT_ALBEDO_MAP    = 0;
public static const uint    MATERIAL_TEXTURE_SLOT_NORMAL_MAP    = 1;
public static const uint    MATERIAL_TEXTURE_SLOT_METALLIC_MAP  = 2;
public static const uint    MATERIAL_TEXTURE_SLOT_ROUGHNESS_MAP = 3;

public struct TextureBinding
{
    public uint samplerId;
    public uint textureId;
};

public struct Camera
{
    public float4x4 viewProjectMatrix;
};

public struct Mesh
{
    public uint subMeshOffset;
    public uint subMeshCount;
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
    public TextureBinding textures[MATERIAL_TEXTURE_SLOT_COUNT];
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

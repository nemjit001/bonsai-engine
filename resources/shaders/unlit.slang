module unlit;

import shader_types;
import scene_bindings;

struct VertexInput
{
    float3 position     : POSITION0;
    float3 normal       : NORMAL0;
    float3 tangent      : TANGENT0;
    float2 texCoords    : TEXCOORD0;
};

struct VertexOutput
{
    float4 position     : SV_Position;
    float4 normal       : NORMAL0;
    float4 tangent      : TANGENT0;
    float2 texCoords    : TEXCOORD0;
};

struct PixelOutput
{
    float4 color : SV_Target0;
};

[[vk::push_constant]] ConstantBuffer<DrawParams> gDrawParams;

[shader("vertex")]
VertexOutput VSUnlitMain(VertexInput input)
{
    // Get camera & object properties
    Camera camera = gCameras[gDrawParams.cameraId];
    RenderObject renderObject = gRenderObjects[gDrawParams.objectId];

    // Transform vertex data
    float4 position = mul(float4(input.position, 1.0), renderObject.modelMatrix);
    float4 normal = mul(float4(input.normal, 0.0), renderObject.normalMatrix);
    float4 tangent = mul(float4(input.tangent, 0.0), renderObject.normalMatrix);

    // Output vertex data
    VertexOutput result = (VertexOutput)0;
    result.position = mul(position, camera.viewProjectMatrix);
    result.normal = normal;
    result.tangent = tangent;
    result.texCoords = input.texCoords;
    return result;
}

[shader("pixel")]
PixelOutput PSUnlitMain(VertexOutput input)
{
    // Get mesh & material properties
    Mesh mesh = gMeshes[gDrawParams.meshId];
    SubMesh subMesh = gSubMeshes[mesh.subMeshOffset + gDrawParams.subMeshId];
    Material material = gMaterials[subMesh.materialId];

    // Sample optional albedo map
    float4 albedo = float4(material.albedo, 1.0);
    TextureBinding albedoMap = material.textures[MATERIAL_TEXTURE_SLOT_ALBEDO_MAP];
    if (albedoMap.samplerId != UNUSED_RESOURCE_ID && albedoMap.textureId != UNUSED_RESOURCE_ID) {
        SamplerState sampler = gSamplerHeap[albedoMap.samplerId];
        Texture2D albedoMap = gTextureHeap2D[albedoMap.textureId];
        albedo = albedoMap.Sample(sampler, input.texCoords);
    }

    // Output unlit pixel color
    PixelOutput result = (PixelOutput)0;
    result.color = float4(albedo.xyz, 1.0);
    return result;
}

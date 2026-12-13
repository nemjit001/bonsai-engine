module scene_bindings;

import shader_types;

// Bindless descriptor heaps
[[vk::binding(0, 0)]] public SamplerState[] gSamplerHeap    : register(s0, space1);
[[vk::binding(1, 0)]] public Texture1D[]    gTextureHeap1D  : register(t1, space1);
[[vk::binding(1, 0)]] public Texture2D[]    gTextureHeap2D  : register(t1, space1);
[[vk::binding(1, 0)]] public Texture3D[]    gTextureHeap3D  : register(t1, space1);

// Scene data buffers
[[vk::binding(0, 1)]] public StructuredBuffer<Mesh>            gMeshes          : register(t0, space0);
[[vk::binding(1, 1)]] public StructuredBuffer<SubMesh>         gSubMeshes       : register(t1, space0);
[[vk::binding(2, 1)]] public StructuredBuffer<Material>        gMaterials       : register(t2, space0);
[[vk::binding(3, 1)]] public StructuredBuffer<Camera>          gCameras         : register(t3, space0);
[[vk::binding(4, 1)]] public StructuredBuffer<RenderObject>    gRenderObjects   : register(t4, space0);

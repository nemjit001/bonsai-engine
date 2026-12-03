module scene_bindings;

import shader_types;

// Bindless descriptor heaps
[[vk::binding(0, 0)]] public SamplerState[] _samplerHeap    : register(s0, space1);
[[vk::binding(1, 0)]] public Texture1D[]    _textureHeap1D  : register(t1, space1);
[[vk::binding(1, 0)]] public Texture2D[]    _textureHeap2D  : register(t1, space1);
[[vk::binding(1, 0)]] public Texture3D[]    _textureHeap3D  : register(t1, space1);

// Scene data buffers
[[vk::binding(0, 1)]] public StructuredBuffer<Mesh>            _meshes          : register(t0, space0);
[[vk::binding(1, 1)]] public StructuredBuffer<SubMesh>         _subMeshes       : register(t1, space0);
[[vk::binding(2, 1)]] public StructuredBuffer<Material>        _materials       : register(t2, space0);
[[vk::binding(3, 1)]] public StructuredBuffer<Camera>          _cameras         : register(t3, space0);
[[vk::binding(4, 1)]] public StructuredBuffer<RenderObject>    _renderObjects   : register(t4, space0);

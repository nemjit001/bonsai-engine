module scene_bindings;

import shader_types;

[[vk::binding(0, 0)]] public StructuredBuffer<Mesh>            _meshes          : register(t0, space0);
[[vk::binding(1, 0)]] public StructuredBuffer<SubMesh>         _subMeshes       : register(t1, space0);
[[vk::binding(2, 0)]] public StructuredBuffer<Material>        _materials       : register(t2, space0);
[[vk::binding(3, 0)]] public StructuredBuffer<Camera>          _cameras         : register(t3, space0);
[[vk::binding(4, 0)]] public StructuredBuffer<RenderObject>    _renderObjects   : register(t4, space0);

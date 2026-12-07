HEADQUARTERS · RECEPTION & SECURITY
==================================

01_Combined/
  HQ_Reception_Security_All_17.fbx     All 17 props in one arranged scene
  Textures/                            Shared Base Color and normal texture files
  Material_Setup.csv                   Material slot settings and file names

02_Individual/
  17 FBXs, one named Static Mesh per file

Each independent prop has its origin at (0,0,0), horizontally centred on
the model and aligned with the lowest point. The arranged scene keeps
the same local pivots on its 17 separate named objects, all seated at Z=0.
The FBX units are centimetres. Asset_List.csv gives physical dimensions.

No runtime setup is required to view the geometry. Use the individual files
for independently placeable meshes, or import the single scene to preserve
the group layout. If an importer offers a Combine Meshes switch, leave it
off to preserve the scene's separate meshes and pivots.

The FBXs embed Base Color textures and carry UV0 and authored normals.
Separate normal-map files are included once. Use _N_UE for DirectX-style
normal maps and _N_GL for OpenGL-style normal maps. See Material_Setup.csv
for approximate material settings. In an engine, glass is a translucent
material and LED panels are emissive; set those properties manually if your
FBX importer does not restore them. The gate, monitor setup, paper clutter,
and light rods are grouped with the corresponding prop as shown in the
reference sheets. All models are static meshes.

Every FBX was reimported in Blender. All 17 object pivots, mesh dimensions,
triangle counts, material assignments, UVs and embedded Base Color maps
were checked in both export layouts. Preview.jpg shows the actual 3D models
under studio lighting. The package was not imported into Unreal Editor.

"""
THE LAST HEADQUARTERS - build the industrial materials in Unreal and put them on the building

USE THIS WITH TheLastHQ_Textured.fbx.  (If you import TheLastHQ_Textured.glb instead, Unreal creates the
materials by itself and you do not need this script.)

HOW TO RUN
  1. Copy the HQ_Textures folder somewhere on your PC and put its full path in TEXTURE_FOLDER below.
  2. Import TheLastHQ_Textured.fbx, then click the imported static mesh in the Content Browser.
  3. Tools > Execute Python Script...  and pick this file.
Textures go to /Game/HQ/Textures, materials to /Game/HQ/Materials. Check the Output Log for messages.
"""
import unreal

TEXTURE_FOLDER = r"C:\path\to\HQ_Textures"      # <<< EDIT THIS

GAME_TEX, GAME_MAT = "/Game/HQ/Textures", "/Game/HQ/Materials"
SETS = ["concrete", "brick", "rust_panel", "planks"]
# material slot name -> (texture set, brightness)
TEXTURED = {
    "M_Wall_Exterior": ("concrete", 0.90), "M_Wall_Brick": ("brick", 1.0), "M_Wall_Interior": ("concrete", 1.0),
    "M_Concrete_Floor": ("concrete", 0.75), "M_Roof": ("concrete", 0.50), "M_Stair_Core": ("concrete", 0.85),
    "M_Window_Frame": ("rust_panel", 0.85), "M_Door_Frame": ("rust_panel", 0.70), "M_Railing": ("rust_panel", 1.0),
    "M_Props": ("planks", 1.0), "M_Props_Dark": ("rust_panel", 0.35),
}
EMISSIVE = {"M_Light_Panel": ((1.0, 0.93, 0.75), 8.0), "M_Hardpoint": ((1.0, 0.05, 0.05), 3.0)}

tools = unreal.AssetToolsHelpers.get_asset_tools()
eal, mel = unreal.EditorAssetLibrary, unreal.MaterialEditingLibrary

# 1) import the texture files ------------------------------------------------------------
tasks = []
for s in SETS:
    for kind in ("BaseColor", "Normal", "ORM"):
        t = unreal.AssetImportTask()
        t.set_editor_property("filename", "%s\\%s_%s.png" % (TEXTURE_FOLDER, s, kind))
        t.set_editor_property("destination_path", GAME_TEX)
        t.set_editor_property("destination_name", "T_%s_%s" % (s, kind))
        t.set_editor_property("automated", True); t.set_editor_property("replace_existing", True); t.set_editor_property("save", False)
        tasks.append(t)
tools.import_asset_tasks(tasks)

tex = {}
for s in SETS:
    for kind in ("BaseColor", "Normal", "ORM"):
        a = eal.load_asset("%s/T_%s_%s" % (GAME_TEX, s, kind))
        if a is None:
            unreal.log_error("Could not import %s_%s.png - check TEXTURE_FOLDER" % (s, kind)); continue
        if kind == "Normal":
            a.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_NORMALMAP)
        elif kind == "ORM":
            a.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_MASKS)
            a.set_editor_property("srgb", False)
        eal.save_loaded_asset(a); tex[(s, kind)] = a

# 2) build the materials -----------------------------------------------------------------
def new_material(name):
    path = "%s/%s" % (GAME_MAT, name)
    if eal.does_asset_exist(path): eal.delete_asset(path)
    return tools.create_asset(name, GAME_MAT, unreal.Material, unreal.MaterialFactoryNew())

def sample(mat, texture, x, y, sampler):
    n = mel.create_material_expression(mat, unreal.MaterialExpressionTextureSample, x, y)
    n.set_editor_property("texture", texture); n.set_editor_property("sampler_type", sampler); return n

made = {}
for name, (s, bright) in TEXTURED.items():
    if (s, "BaseColor") not in tex: continue
    m = new_material(name)
    base = sample(m, tex[(s, "BaseColor")], -700, -300, unreal.MaterialSamplerType.SAMPLERTYPE_COLOR)
    nrm = sample(m, tex[(s, "Normal")], -700, 0, unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL)
    orm = sample(m, tex[(s, "ORM")], -700, 300, unreal.MaterialSamplerType.SAMPLERTYPE_MASKS)
    tint = mel.create_material_expression(m, unreal.MaterialExpressionConstant3Vector, -700, -500)
    tint.set_editor_property("constant", unreal.LinearColor(bright, bright, bright, 1.0))
    mul = mel.create_material_expression(m, unreal.MaterialExpressionMultiply, -400, -350)
    mel.connect_material_expressions(base, "RGB", mul, "A"); mel.connect_material_expressions(tint, "", mul, "B")
    mel.connect_material_property(mul, "", unreal.MaterialProperty.MP_BASE_COLOR)
    mel.connect_material_property(nrm, "RGB", unreal.MaterialProperty.MP_NORMAL)
    mel.connect_material_property(orm, "R", unreal.MaterialProperty.MP_AMBIENT_OCCLUSION)
    mel.connect_material_property(orm, "G", unreal.MaterialProperty.MP_ROUGHNESS)
    mel.connect_material_property(orm, "B", unreal.MaterialProperty.MP_METALLIC)
    mel.recompile_material(m); eal.save_loaded_asset(m); made[name] = m

for name, (rgb, power) in EMISSIVE.items():
    m = new_material(name)
    c = mel.create_material_expression(m, unreal.MaterialExpressionConstant3Vector, -500, 0)
    c.set_editor_property("constant", unreal.LinearColor(rgb[0] * power, rgb[1] * power, rgb[2] * power, 1.0))
    mel.connect_material_property(c, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    mel.recompile_material(m); eal.save_loaded_asset(m); made[name] = m
unreal.log("Built %d materials in %s" % (len(made), GAME_MAT))

# 3) put them on the selected static mesh(es) -------------------------------------------
meshes = [a for a in unreal.EditorUtilityLibrary.get_selected_assets() if isinstance(a, unreal.StaticMesh)]
if not meshes:
    unreal.log_warning("No static mesh selected - materials were built; select the building mesh and run again to assign them.")
for mesh in meshes:
    n = 0
    for i, sm in enumerate(mesh.get_editor_property("static_materials")):
        slot = str(sm.get_editor_property("material_slot_name"))
        for key, mat in made.items():
            if slot == key or slot.startswith(key):
                mesh.set_material(i, mat); n += 1; break
    eal.save_loaded_asset(mesh)
    unreal.log("%s: assigned %d material slots" % (mesh.get_name(), n))

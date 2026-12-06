# UE Editor: Tools > Execute Python Script...  (Python Editor Script Plugin aktiv olmalidir)
# Bu fayl FBX/ ve Textures/ qovluqlarinin yaninda qalmalidir. Seviyyeye hec ne yerlesdirmir.
import os
import unreal

SRC = os.path.dirname(os.path.abspath(__file__))
DEST = "/Game/PortoBelluno/FlagMotion"                      # Content Browser qovlugu
FLAGS = ["Blue_Crow", "Red_Snake"]

tools = unreal.AssetToolsHelpers.get_asset_tools()
eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary


def import_file(path, folder, name, options=None):
    if not os.path.isfile(path):
        raise RuntimeError("Fayl tapilmadi: " + path)
    existing = eal.load_asset(folder + "/" + name) if eal.does_asset_exist(folder + "/" + name) else None
    if existing:
        return existing
    t = unreal.AssetImportTask()
    t.set_editor_property("filename", path)
    t.set_editor_property("destination_path", folder)
    t.set_editor_property("destination_name", name)
    t.set_editor_property("automated", True)
    t.set_editor_property("replace_existing", False)
    t.set_editor_property("save", True)
    if options:
        t.set_editor_property("options", options)
    tools.import_asset_tasks([t])
    asset = eal.load_asset(folder + "/" + name)
    if not asset:
        raise RuntimeError("Import alinmadi: " + path + " (Output Log-a bax)")
    return asset


def texture(flag, suffix):
    name = "T_Flag_%s_%s" % (flag, suffix)
    tex = import_file(os.path.join(SRC, "Textures", name + ".png"), DEST + "/Textures", name)
    if suffix == "N":
        tex.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_NORMALMAP)
        tex.set_editor_property("srgb", False)
    elif suffix == "ORM":
        tex.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_MASKS)
        tex.set_editor_property("srgb", False)
    else:
        tex.set_editor_property("srgb", True)
    tex.set_editor_property("address_x", unreal.TextureAddress.TA_CLAMP)
    tex.set_editor_property("address_y", unreal.TextureAddress.TA_CLAMP)
    eal.save_loaded_asset(tex)
    return tex


def master_material(defaults):
    path = DEST + "/Materials/M_PB_FlagWind_Master"
    if eal.does_asset_exist(path):            # movcud materiali (ve senin deyisikliklerini) silmir
        existing = eal.load_asset(path)
        if eal.get_metadata_tag(existing, "PBFlagMotionVersion") != "1":
            raise RuntimeError("Existing master is not a complete PBFlagMotion asset. Review it before deleting or renaming it: " + path)
        return existing
    m = tools.create_asset("M_PB_FlagWind_Master", DEST + "/Materials", unreal.Material, unreal.MaterialFactoryNew())
    m.set_editor_property("two_sided", True)
    m.set_editor_property("max_world_position_offset_displacement", 150.0)

    def node(cls, x, y, **props):
        e = mel.create_material_expression(m, cls, x, y)
        for k, v in props.items():
            e.set_editor_property(k, v)
        return e

    def link(a, out, b, inp):
        if not mel.connect_material_expressions(a, out, b, inp):
            raise RuntimeError("Cannot connect material pin: %s -> %s" % (out, inp))

    def output(a, out, prop):
        if not mel.connect_material_property(a, out, prop):
            raise RuntimeError("Cannot connect material output: %s" % prop)

    bc = node(unreal.MaterialExpressionTextureSampleParameter2D, -900, -300,
              parameter_name="BaseColorMap", texture=defaults["BC"],
              sampler_type=unreal.MaterialSamplerType.SAMPLERTYPE_COLOR)
    nm = node(unreal.MaterialExpressionTextureSampleParameter2D, -900, 100,
              parameter_name="NormalMap", texture=defaults["N"],
              sampler_type=unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL)
    orm = node(unreal.MaterialExpressionTextureSampleParameter2D, -900, 500,
               parameter_name="ORMMap", texture=defaults["ORM"],
               sampler_type=unreal.MaterialSamplerType.SAMPLERTYPE_MASKS)

    tint = node(unreal.MaterialExpressionVectorParameter, -900, -500,
                parameter_name="ColorTint", default_value=unreal.LinearColor(1, 1, 1, 1))
    color = node(unreal.MaterialExpressionMultiply, -400, -350)
    link(bc, "RGB", color, "A")
    link(tint, "", color, "B")
    output(color, "", unreal.MaterialProperty.MP_BASE_COLOR)

    flat = node(unreal.MaterialExpressionConstant3Vector, -600, 0,
                constant=unreal.LinearColor(0, 0, 1, 1))
    nstr = node(unreal.MaterialExpressionScalarParameter, -600, 250,
                parameter_name="NormalStrength", default_value=0.7)
    nmix = node(unreal.MaterialExpressionLinearInterpolate, -300, 100)
    link(flat, "", nmix, "A")
    link(nm, "RGB", nmix, "B")
    link(nstr, "", nmix, "Alpha")
    output(nmix, "", unreal.MaterialProperty.MP_NORMAL)

    rs = node(unreal.MaterialExpressionScalarParameter, -600, 450,
              parameter_name="RoughnessScale", default_value=1.0)
    rough = node(unreal.MaterialExpressionMultiply, -300, 450)
    link(orm, "G", rough, "A")
    link(rs, "", rough, "B")
    output(rough, "", unreal.MaterialProperty.MP_ROUGHNESS)

    ms = node(unreal.MaterialExpressionScalarParameter, -600, 650,
              parameter_name="MetallicScale", default_value=1.0)
    metal = node(unreal.MaterialExpressionMultiply, -300, 650)
    link(orm, "B", metal, "A")
    link(ms, "", metal, "B")
    output(metal, "", unreal.MaterialProperty.MP_METALLIC)

    output(orm, "R", unreal.MaterialProperty.MP_AMBIENT_OCCLUSION)

    # CPD index contract shared with PBWindFlag.cpp. No per-frame CPU work.
    vertex = node(unreal.MaterialExpressionVertexColor, -1400, -900)
    clock = node(unreal.MaterialExpressionTime, -1400, -1050)
    local = node(unreal.MaterialExpressionLocalPosition, -1400, -1200,
                 included_offsets=unreal.PositionIncludedOffsets.EXCLUDE_OFFSETS)
    params = [("Amp", 18.0), ("Speed", .85), ("Flutter", .28), ("Phase", 0.0),
              ("WindX", 0.0), ("WindY", 1.0), ("WindZ", 0.0),
              ("UpX", 0.0), ("UpY", 0.0), ("UpZ", 1.0), ("Axis", 0.0), ("HalfWidth", 32.0)]
    inputs = [("Mask", vertex, "R"), ("Clock", clock, ""), ("Local", local, "")]
    for i, (name, value) in enumerate(params):
        param = node(unreal.MaterialExpressionScalarParameter, -1100 + (i//6)*230, -1900+(i%6)*110,
                     parameter_name="PB_" + name, default_value=value,
                     use_custom_primitive_data=True, primitive_data_index=i)
        inputs.append((name, param, ""))
    custom_inputs = []
    for name, _, _ in inputs:
        ci = unreal.CustomInput()
        ci.set_editor_property("input_name", name)
        custom_inputs.append(ci)
    code = """float w = saturate(Mask);
float pin = w * w * (3.0 - 2.0*w);
float side = lerp(Local.x, Local.y, saturate(Axis)) / max(HalfWidth, 1.0);
float t = Clock * Speed * 6.2831853 + Phase;
float p = t - w*6.2 + side*0.75;
float gust = 0.80 + 0.20*sin(t*0.39 + side*0.6);
float wave = (0.30 + 0.52*sin(p) + 0.12*sin(p*1.8 + side*1.3))*gust;
wave += 0.18*saturate(Flutter)*sin(t*2.7 - w*14.0 + side*2.5)*w;
float lift = 0.12*(0.5 + 0.5*sin(p+0.8));
return max(Amp,0.0)*pin*(float3(WindX,WindY,WindZ)*wave + float3(UpX,UpY,UpZ)*lift);"""
    wpo = node(unreal.MaterialExpressionCustom, -300, -1150,
               code=code, output_type=unreal.CustomMaterialOutputType.CMOT_FLOAT3,
               inputs=custom_inputs, desc="PB flag wind: vertex R pin + travelling waves")
    for name, expr, out in inputs:
        link(expr, out, wpo, name)
    output(wpo, "", unreal.MaterialProperty.MP_WORLD_POSITION_OFFSET)
    mel.recompile_material(m)
    eal.set_metadata_tag(m, "PBFlagMotionVersion", "1")
    eal.save_loaded_asset(m)
    return m


def instance(flag, parent, tex):
    name = "MI_Flag_" + flag
    path = DEST + "/Materials/" + name
    if eal.does_asset_exist(path):
        return eal.load_asset(path)
    else:
        mi = tools.create_asset(name, DEST + "/Materials", unreal.MaterialInstanceConstant,
                                unreal.MaterialInstanceConstantFactoryNew())
    mel.set_material_instance_parent(mi, parent)
    for param, key in (("BaseColorMap", "BC"), ("NormalMap", "N"), ("ORMMap", "ORM")):
        mel.set_material_instance_texture_parameter_value(mi, param, tex[key])
    mel.update_material_instance(mi)
    eal.save_loaded_asset(mi)
    return mi


def mesh(flag, mi):
    name = "SM_Flag_" + flag
    mesh_path = DEST + "/Meshes/" + name
    if eal.does_asset_exist(mesh_path):
        sm = eal.load_asset(mesh_path)
        if eal.get_metadata_tag(sm, "PBFlagMotionVersion") == "1":
            return sm
    ui = unreal.FbxImportUI()
    ui.set_editor_property("automated_import_should_detect_type", False)
    ui.set_editor_property("import_mesh", True)
    ui.set_editor_property("import_as_skeletal", False)
    ui.set_editor_property("import_materials", False)
    ui.set_editor_property("import_textures", False)
    ui.set_editor_property("mesh_type_to_import", unreal.FBXImportType.FBXIT_STATIC_MESH)
    ui.static_mesh_import_data.set_editor_property("build_nanite", False)
    ui.static_mesh_import_data.set_editor_property("combine_meshes", True)
    ui.static_mesh_import_data.set_editor_property("auto_generate_collision", False)
    ui.static_mesh_import_data.set_editor_property(
        "vertex_color_import_option", unreal.VertexColorImportOption.REPLACE)
    sm = import_file(os.path.join(SRC, "FBX", name + ".fbx"), DEST + "/Meshes", name, ui)
    for i in range(len(sm.get_editor_property("static_materials"))):
        sm.set_material(i, mi)
    eal.set_metadata_tag(sm, "PBFlagMotionVersion", "1")
    eal.save_loaded_asset(sm)
    unreal.log("PBFlagMotion: imported " + name)


textures = {f: {k: texture(f, k) for k in ("BC", "N", "ORM")} for f in FLAGS}
master = master_material(textures[FLAGS[0]])
for f in FLAGS:
    mesh(f, instance(f, master, textures[f]))
unreal.log("PBFlagMotion: asset import complete: " + DEST)

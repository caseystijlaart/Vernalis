"""
Builds the post-process material behind the grey-to-colour spread:
    /Game/Vernalis/Materials/PP/M_PP_ColourSpread

Run inside the Unreal Editor (Tools > Execute Python Script). Safe to re-run:
the material is rebuilt from scratch each time.

Look: photoreal assets, but the world reacts to life.
  - Not uncovered yet: darker, cooler, almost grey.
  - Uncovered: warmer and slightly richer than reality.
  - The front between them: a soft golden glow.
  - The sky brightens as more of the world comes back (SkyLife).

Because it runs on the final image, every mesh (Megascans, Megaplants, your
own) gets the effect without touching its materials.
UVernalisSpreadSubsystem drives SpreadCenter, SpreadRadius and SkyLife.
Tune the look by editing the defaults below, or live in a material instance.
"""

import unreal

PATH = "/Game/Vernalis/Materials/PP"
NAME = "M_PP_ColourSpread"
FULL = f"{PATH}/{NAME}"

# name: default value. All exposed as material parameters.
SCALARS = {
    "SpreadRadius": 10000000.0,   # cm; huge default = full colour in the editor
    "SpreadSoftness": 2500.0,     # cm; width of the soft edge
    "SkyLife": 1.0,               # 0 = dead sky, 1 = alive sky
    "DeadDesaturation": 0.85,     # 0..1, how grey the covered world is
    "DeadBrightness": 0.55,       # multiplier, how dark the covered world is
    "AliveSaturation": 0.12,      # extra saturation in uncovered areas
    "AliveWarmth": 0.6,           # 0..1, warm golden tint in uncovered areas
    "EdgeGlow": 0.8,              # strength of the golden glow at the front
}

HLSL = r"""
float d = distance(WorldPos.xy, Center.xy);
float alive = 1.0 - smoothstep(Radius - Soft, Radius, d);

// The sky has no meaningful distance: it follows overall progress instead.
float sky = smoothstep(400000.0, 800000.0, Depth);
alive = lerp(alive, SkyLife, sky);

float luma = dot(Scene, float3(0.2126, 0.7152, 0.0722));

float3 dead = lerp(Scene, luma.xxx, DeadDesat) * DeadBright * float3(0.86, 0.92, 1.05);

float3 living = lerp(luma.xxx, Scene, 1.0 + AliveSat);
living *= lerp(float3(1.0, 1.0, 1.0), float3(1.08, 1.0, 0.88), AliveWarm);
living = max(living, 0.0);

float3 col = lerp(dead, living, alive);

// Golden glow along the spreading front (not on the sky).
float halfSoft = max(Soft * 0.5, 1.0);
float edge = saturate(1.0 - abs(d - (Radius - halfSoft)) / halfSoft);
edge *= (1.0 - sky) * step(1.0, Radius);
col *= 1.0 + edge * EdgeGlow * float3(1.0, 0.78, 0.4);

return col;
"""

# Custom node input name -> scalar parameter feeding it
SCALAR_INPUTS = {
    "Radius": "SpreadRadius",
    "Soft": "SpreadSoftness",
    "SkyLife": "SkyLife",
    "DeadDesat": "DeadDesaturation",
    "DeadBright": "DeadBrightness",
    "AliveSat": "AliveSaturation",
    "AliveWarm": "AliveWarmth",
    "EdgeGlow": "EdgeGlow",
}

asset_lib = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary


def enum_value(enum_cls, *names):
    """Return the first enum member that exists (names differ across UE versions)."""
    for name in names:
        if hasattr(enum_cls, name):
            return getattr(enum_cls, name)
    raise AttributeError(f"{enum_cls} has none of {names}")


def node(material, cls, x, y):
    return mel.create_material_expression(material, cls, x, y)


def build():
    if asset_lib.does_asset_exist(FULL):
        material = unreal.load_asset(FULL)
        mel.delete_all_material_expressions(material)
    else:
        tools = unreal.AssetToolsHelpers.get_asset_tools()
        material = tools.create_asset(NAME, PATH, unreal.Material, unreal.MaterialFactoryNew())

    material.set_editor_property("material_domain", unreal.MaterialDomain.MD_POST_PROCESS)
    # Before tonemapping so the result still gets normal exposure and grading.
    material.set_editor_property(
        "blendable_location",
        enum_value(unreal.BlendableLocation, "BL_SCENE_COLOR_BEFORE_DOF", "BL_BEFORE_TONEMAPPING"))

    # The effect itself is one custom HLSL node.
    custom = node(material, unreal.MaterialExpressionCustom, -200, 0)
    custom.set_editor_property("code", HLSL)
    custom.set_editor_property("description", "Vernalis colour spread")
    custom.set_editor_property(
        "output_type", enum_value(unreal.CustomMaterialOutputType, "CMOT_FLOAT3"))
    input_names = ["Scene", "WorldPos", "Depth", "Center"] + list(SCALAR_INPUTS)
    inputs = []
    for name in input_names:
        ci = unreal.CustomInput()
        ci.set_editor_property("input_name", name)
        inputs.append(ci)
    custom.set_editor_property("inputs", inputs)

    # Scene colour (rgb)
    scene = node(material, unreal.MaterialExpressionSceneTexture, -900, -300)
    scene.set_editor_property("scene_texture_id", unreal.SceneTextureId.PPI_POST_PROCESS_INPUT0)
    scene_rgb = node(material, unreal.MaterialExpressionComponentMask, -650, -300)
    for c in ("r", "g", "b"):
        scene_rgb.set_editor_property(c, True)
    mel.connect_material_expressions(scene, "Color", scene_rgb, "")
    mel.connect_material_expressions(scene_rgb, "", custom, "Scene")

    world_pos = node(material, unreal.MaterialExpressionWorldPosition, -900, -180)
    mel.connect_material_expressions(world_pos, "", custom, "WorldPos")

    depth = node(material, unreal.MaterialExpressionSceneDepth, -900, -80)
    mel.connect_material_expressions(depth, "", custom, "Depth")

    center = node(material, unreal.MaterialExpressionVectorParameter, -900, 20)
    center.set_editor_property("parameter_name", "SpreadCenter")
    center.set_editor_property("default_value", unreal.LinearColor(0, 0, 0, 0))
    mel.connect_material_expressions(center, "", custom, "Center")

    y = 160
    for input_name, param_name in SCALAR_INPUTS.items():
        p = node(material, unreal.MaterialExpressionScalarParameter, -900, y)
        p.set_editor_property("parameter_name", param_name)
        p.set_editor_property("default_value", SCALARS[param_name])
        mel.connect_material_expressions(p, "", custom, input_name)
        y += 100

    mel.connect_material_property(custom, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)

    mel.recompile_material(material)
    asset_lib.save_asset(FULL)
    unreal.log("Vernalis: built " + FULL)


build()

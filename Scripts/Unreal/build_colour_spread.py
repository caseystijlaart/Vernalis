"""
Builds the post-process material behind the grey-to-colour spread:
    /Game/Vernalis/Materials/PP/M_PP_ColourSpread

Run inside the Unreal Editor (Tools > Execute Python Script). Safe to re-run:
the material is rebuilt from scratch each time.

How it works: for each pixel the scene depth gives a world position. Its
horizontal distance to SpreadCenter decides how much colour it keeps.
Inside SpreadRadius the scene is untouched, outside it is desaturated by
GreyAmount, with a soft edge of SpreadSoftness. Because this runs on the
final image, every mesh (Megascans, Megaplants, your own) gets the effect.

UVernalisSpreadSubsystem drives SpreadCenter and SpreadRadius at runtime.
"""

import unreal

PATH = "/Game/Vernalis/Materials/PP"
NAME = "M_PP_ColourSpread"
FULL = f"{PATH}/{NAME}"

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
    # Before tonemapping so the grey still gets the normal exposure and grading.
    material.set_editor_property(
        "blendable_location",
        enum_value(unreal.BlendableLocation, "BL_SCENE_COLOR_BEFORE_DOF", "BL_BEFORE_TONEMAPPING"))

    # Inputs
    scene = node(material, unreal.MaterialExpressionSceneTexture, -1200, -200)
    scene.set_editor_property("scene_texture_id", unreal.SceneTextureId.PPI_POST_PROCESS_INPUT0)

    world_pos = node(material, unreal.MaterialExpressionWorldPosition, -1200, 100)
    world_xy = node(material, unreal.MaterialExpressionComponentMask, -1000, 100)
    world_xy.set_editor_property("r", True)
    world_xy.set_editor_property("g", True)
    mel.connect_material_expressions(world_pos, "", world_xy, "")

    center = node(material, unreal.MaterialExpressionVectorParameter, -1200, 250)
    center.set_editor_property("parameter_name", "SpreadCenter")
    center.set_editor_property("default_value", unreal.LinearColor(0, 0, 0, 0))
    center_xy = node(material, unreal.MaterialExpressionComponentMask, -1000, 250)
    center_xy.set_editor_property("r", True)
    center_xy.set_editor_property("g", True)
    mel.connect_material_expressions(center, "", center_xy, "")

    radius = node(material, unreal.MaterialExpressionScalarParameter, -1000, 420)
    radius.set_editor_property("parameter_name", "SpreadRadius")
    radius.set_editor_property("default_value", 10000000.0)   # full colour in the editor

    softness = node(material, unreal.MaterialExpressionScalarParameter, -1000, 520)
    softness.set_editor_property("parameter_name", "SpreadSoftness")
    softness.set_editor_property("default_value", 2500.0)

    grey_amount = node(material, unreal.MaterialExpressionScalarParameter, -600, -40)
    grey_amount.set_editor_property("parameter_name", "GreyAmount")
    grey_amount.set_editor_property("default_value", 0.92)

    # distance from the spread centre
    distance = node(material, unreal.MaterialExpressionDistance, -800, 170)
    mel.connect_material_expressions(world_xy, "", distance, "A")
    mel.connect_material_expressions(center_xy, "", distance, "B")

    # alive = smoothstep(radius, radius - softness, distance): 1 inside, 0 outside
    inner = node(material, unreal.MaterialExpressionSubtract, -800, 460)
    mel.connect_material_expressions(radius, "", inner, "A")
    mel.connect_material_expressions(softness, "", inner, "B")

    alive = node(material, unreal.MaterialExpressionSmoothStep, -600, 250)
    mel.connect_material_expressions(radius, "", alive, "Min")
    mel.connect_material_expressions(inner, "", alive, "Max")
    mel.connect_material_expressions(distance, "", alive, "Value")

    # grey fraction: GreyAmount outside, 0 inside
    fraction = node(material, unreal.MaterialExpressionLinearInterpolate, -400, 100)
    mel.connect_material_expressions(grey_amount, "", fraction, "A")
    zero = node(material, unreal.MaterialExpressionConstant, -600, 120)
    zero.set_editor_property("r", 0.0)
    mel.connect_material_expressions(zero, "", fraction, "B")
    mel.connect_material_expressions(alive, "", fraction, "Alpha")

    desaturate = node(material, unreal.MaterialExpressionDesaturation, -200, -100)
    mel.connect_material_expressions(scene, "Color", desaturate, "")
    mel.connect_material_expressions(fraction, "", desaturate, "Fraction")

    mel.connect_material_property(desaturate, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)

    mel.layout_material_expressions(material)
    mel.recompile_material(material)
    asset_lib.save_asset(FULL)
    unreal.log("Vernalis: built " + FULL)


build()

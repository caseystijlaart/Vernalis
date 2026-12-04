"""
Builds the Vernalis start screen level: /Game/Vernalis/Maps/L_MainMenu

Run inside the Unreal Editor:
    Tools > Execute Python Script... > pick this file

Re-running the script rebuilds the level from scratch.

The scene is a lightweight blockout using only engine basic shapes and a few
flat-colour materials: a low golden-hour sun, sky atmosphere, soft fog, a
white Danish farmhouse with a thatched roof, a red barn and a few trees.
Real assets: fill in Scripts/Unreal/vernalis_assets.py with Fab/Megascans
paths and re-run; any empty slot keeps the blockout. Run build_colour_spread.py
and import_plant_species.py first so the colour spread and plant bed work.

At runtime UVernalisSpreadSubsystem greys the scene out and the menu
controller lets colour spread back from the glasshouse garden.
"""

import os
import sys

import unreal

_here = os.path.dirname(os.path.abspath(__file__)) if "__file__" in globals() else \
    os.path.join(unreal.Paths.project_dir(), "Scripts", "Unreal")
if _here not in sys.path:
    sys.path.append(_here)
import vernalis_assets  # noqa: E402
import importlib  # noqa: E402
importlib.reload(vernalis_assets)
ASSETS = vernalis_assets.ASSETS

LEVEL_PATH = "/Game/Vernalis/Maps/L_MainMenu"
MATERIAL_DIR = "/Game/Vernalis/Materials/Preview"

asset_lib = unreal.EditorAssetLibrary
level_subsystem = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
actor_subsystem = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)

CUBE = unreal.load_asset("/Engine/BasicShapes/Cube")
PLANE = unreal.load_asset("/Engine/BasicShapes/Plane")
CYLINDER = unreal.load_asset("/Engine/BasicShapes/Cylinder")
SPHERE = unreal.load_asset("/Engine/BasicShapes/Sphere")


# --------------------------------------------------------------------------
# Materials
# --------------------------------------------------------------------------

def make_material(name, color, roughness=0.85):
    """Flat-colour material with a base colour and roughness."""
    full_path = f"{MATERIAL_DIR}/{name}"
    if asset_lib.does_asset_exist(full_path):
        return unreal.load_asset(full_path)

    tools = unreal.AssetToolsHelpers.get_asset_tools()
    material = tools.create_asset(name, MATERIAL_DIR, unreal.Material, unreal.MaterialFactoryNew())
    mel = unreal.MaterialEditingLibrary

    base = mel.create_material_expression(material, unreal.MaterialExpressionConstant3Vector, -400, 0)
    base.set_editor_property("constant", unreal.LinearColor(color[0], color[1], color[2], 1.0))
    mel.connect_material_property(base, "", unreal.MaterialProperty.MP_BASE_COLOR)

    rough = mel.create_material_expression(material, unreal.MaterialExpressionConstant, -400, 200)
    rough.set_editor_property("r", roughness)
    mel.connect_material_property(rough, "", unreal.MaterialProperty.MP_ROUGHNESS)

    mel.recompile_material(material)
    asset_lib.save_asset(full_path)
    return material


# --------------------------------------------------------------------------
# Helpers
# --------------------------------------------------------------------------

def rot(pitch=0.0, yaw=0.0, roll=0.0):
    return unreal.Rotator(roll=roll, pitch=pitch, yaw=yaw)


def spawn(actor_class, location, rotation=None, label=None):
    actor = actor_subsystem.spawn_actor_from_class(
        actor_class, unreal.Vector(*location), rotation or rot())
    if label:
        actor.set_actor_label(label)
    return actor


def mesh(static_mesh, material, location, scale, rotation=None, label=None, folder="Blockout"):
    """Spawn a static mesh actor. Basic shapes are 100 units in size."""
    actor = spawn(unreal.StaticMeshActor, location, rotation, label)
    component = actor.static_mesh_component
    component.set_static_mesh(static_mesh)
    component.set_material(0, material)
    actor.set_actor_scale3d(unreal.Vector(*scale))
    actor.set_folder_path(folder)
    return actor


def slot_mesh(slot):
    """Static mesh from vernalis_assets.py, or None to use the blockout."""
    path = ASSETS.get(slot, "")
    if not path:
        return None
    asset = unreal.load_asset(path)
    if not asset:
        unreal.log_warning(f"Vernalis: asset for '{slot}' not found: {path}")
    return asset


def place_slot(slot, location, yaw, scale, label):
    """Place the real asset for a slot. Returns True if it replaced the blockout."""
    asset = slot_mesh(slot)
    if not asset:
        return False
    actor = spawn(unreal.StaticMeshActor, location, rot(yaw=yaw), label)
    actor.static_mesh_component.set_static_mesh(asset)
    actor.set_actor_scale3d(unreal.Vector(scale, scale, scale))
    actor.set_folder_path("Assets")
    return True


def plant_bed(origin):
    """One plant of every species, in rows beside the glasshouse."""
    species_paths = asset_lib.list_assets("/Game/Vernalis/Data/Species", recursive=False)
    if not species_paths:
        unreal.log_warning("Vernalis: no species found; run import_plant_species.py first.")
        return
    for i, path in enumerate(sorted(species_paths)):
        species = unreal.load_asset(path)
        x = origin[0] + (i % 4) * 160
        y = origin[1] + (i // 4) * 180
        plant = spawn(unreal.VernalisPlant, (x, y, 0), label=f"Plant_{species.get_editor_property('species_id')}")
        plant.set_editor_property("species", species)
        plant.set_editor_property("dormant", False)
        plant.set_editor_property("growth_stage", 2)
        plant.rerun_construction_scripts()
        plant.set_folder_path("Plants")


# --------------------------------------------------------------------------
# Level
# --------------------------------------------------------------------------

def build():
    if asset_lib.does_asset_exist(LEVEL_PATH):
        # Rebuild in place: open the map and clear everything in it.
        level_subsystem.load_level(LEVEL_PATH)
        actor_subsystem.destroy_actors(actor_subsystem.get_all_level_actors())
    else:
        level_subsystem.new_level(LEVEL_PATH)

    m_grass = unreal.load_asset(ASSETS["ground_material"]) if ASSETS.get("ground_material") else \
        make_material("M_Preview_Grass", (0.20, 0.27, 0.09), 0.95)
    m_glass = make_material("M_Preview_GlassFrame", (0.90, 0.90, 0.86), 0.5)
    m_wall = make_material("M_Preview_LimeWall", (0.82, 0.80, 0.74), 0.9)
    m_thatch = make_material("M_Preview_Thatch", (0.36, 0.28, 0.16), 1.0)
    m_timber = make_material("M_Preview_Timber", (0.05, 0.045, 0.04), 0.8)
    m_barn = make_material("M_Preview_FaluRed", (0.36, 0.06, 0.04), 0.85)
    m_bark = make_material("M_Preview_Bark", (0.12, 0.09, 0.07), 1.0)
    m_leaf = make_material("M_Preview_Beech", (0.16, 0.30, 0.08), 0.9)

    # --- Lighting: low golden-hour sun, physical sky, soft fog --------------
    sun = spawn(unreal.DirectionalLight, (0, 0, 1000), rot(pitch=-9, yaw=-140), "Sun")
    sun_light = sun.light_component
    sun_light.set_editor_property("intensity", 7.0)
    sun_light.set_editor_property("light_color", unreal.Color(r=255, g=206, b=160, a=255))
    sun_light.set_editor_property("atmosphere_sun_light", True)
    sun.set_folder_path("Lighting")

    spawn(unreal.SkyAtmosphere, (0, 0, 0), label="SkyAtmosphere").set_folder_path("Lighting")

    sky = spawn(unreal.SkyLight, (0, 0, 300), label="SkyLight")
    sky.light_component.set_editor_property("real_time_capture", True)
    sky.set_folder_path("Lighting")

    fog = spawn(unreal.ExponentialHeightFog, (0, 0, -200), label="HeightFog")
    fog_component = fog.component
    fog_component.set_editor_property("fog_density", 0.035)
    fog_component.set_editor_property("fog_height_falloff", 0.25)
    fog_component.set_editor_property("volumetric_fog", True)
    fog.set_folder_path("Lighting")

    # --- Grade volume: UVernalisSpreadSubsystem adds the colour spread ------
    grade = spawn(unreal.PostProcessVolume, (0, 0, 0), label="Grade")
    grade.set_editor_property("unbound", True)
    grade.tags = ["VernalisGrade"]
    settings = grade.settings
    settings.set_editor_property("override_vignette_intensity", True)
    settings.set_editor_property("vignette_intensity", 0.45)
    settings.set_editor_property("override_bloom_intensity", True)
    settings.set_editor_property("bloom_intensity", 0.8)
    grade.set_editor_property("settings", settings)
    grade.set_folder_path("Lighting")

    # --- Ground -------------------------------------------------------------
    mesh(PLANE, m_grass, (0, 0, 0), (600, 600, 1), label="Field")

    # --- Farmhouse: long, low, white lime walls, black timber, thatch ------
    # Body is 1400 x 420 x 260, centred at the origin, long side along X.
    if not place_slot("farmhouse", (0, 0, 0), 0, vernalis_assets.BUILDING_SCALE, "Farmhouse"):
        build_farmhouse(m_wall, m_thatch, m_timber)

    # --- Barn: Falu-red wing at a right angle (start of a four-wing farm) ---
    if not place_slot("barn", (900, 600, 0), 90, vernalis_assets.BUILDING_SCALE, "Barn"):
        mesh(CUBE, m_barn, (900, 600, 120), (4, 10, 2.4), label="Barn_Walls")
        mesh(CUBE, m_timber, (900, 600, 262), (4.4, 10.4, 0.4), label="Barn_Roof")

    # --- Greenhold glasshouse, where the colour starts ----------------------
    if not place_slot("glasshouse", (-1100, 800, 0), 15, vernalis_assets.BUILDING_SCALE, "Glasshouse"):
        for i, x in enumerate(range(-400, 401, 100)):
            for y in (-180, 180):
                mesh(CUBE, m_glass, (-1100 + x, 800 + y, 110), (0.06, 0.06, 2.2), label=f"Glasshouse_Post_{i}_{y}")
        mesh(CUBE, m_glass, (-1100, 800, 225), (8.1, 3.7, 0.06), label="Glasshouse_Roof_Frame")
    origin = spawn(unreal.TargetPoint, (-1100, 800, 0), label="SpreadOrigin")
    origin.tags = ["VernalisSpreadOrigin"]

    plant_bed((-1500, 1150))

    # --- Beech trees ---------------------------------------------------------
    build_trees(m_bark, m_leaf)

    # --- Menu camera: low, looking across the field at the farm -------------
    _finish()


def build_farmhouse(m_wall, m_thatch, m_timber):
    mesh(CUBE, m_wall, (0, 0, 130), (14, 4.2, 2.6), label="House_Walls")
    # Two thatch slabs meeting at the ridge (roof pitch 42 degrees).
    mesh(CUBE, m_thatch, (0, 118, 355), (14.6, 3.1, 0.45), rot(roll=-42), label="House_Roof_N")
    mesh(CUBE, m_thatch, (0, -118, 355), (14.6, 3.1, 0.45), rot(roll=42), label="House_Roof_S")
    # Timber framing: vertical posts along the front wall.
    for i, x in enumerate(range(-650, 651, 130)):
        mesh(CUBE, m_timber, (x, -212, 130), (0.12, 0.06, 2.6), label=f"House_Post_{i:02d}")
    mesh(CUBE, m_timber, (0, -212, 255), (14, 0.06, 0.12), label="House_Beam_Top")
    mesh(CUBE, m_timber, (0, -212, 10), (14, 0.06, 0.2), label="House_Beam_Sill")


def build_trees(m_bark, m_leaf):
    trees = [(-1900, 1600), (-1700, 300), (1700, -500), (2200, 700), (-600, 2000)]
    tree_mesh = slot_mesh("tree_beech")
    for i, (x, y) in enumerate(trees):
        if tree_mesh:
            actor = spawn(unreal.StaticMeshActor, (x, y, 0), rot(yaw=i * 67), f"Tree_{i}")
            actor.static_mesh_component.set_static_mesh(tree_mesh)
            s = vernalis_assets.TREE_SCALE * (0.9 + 0.08 * i)
            actor.set_actor_scale3d(unreal.Vector(s, s, s))
            actor.set_folder_path("Trees")
        else:
            mesh(CYLINDER, m_bark, (x, y, 200), (0.45, 0.45, 4), label=f"Tree_{i}_Trunk", folder="Trees")
            mesh(SPHERE, m_leaf, (x, y, 560), (5.5, 5.5, 4.8), label=f"Tree_{i}_Canopy", folder="Trees")


def _finish():
    camera = spawn(unreal.CameraActor, (-2100, -1900, 240), rot(pitch=-3, yaw=42), "MenuCamera")
    camera.tags = ["VernalisMenuCamera"]
    camera.camera_component.set_editor_property("field_of_view", 55.0)

    # --- Game mode for this level -------------------------------------------
    world = unreal.EditorLevelLibrary.get_editor_world()
    menu_mode = unreal.load_class(None, "/Script/Vernalis.VernalisMenuGameMode")
    if menu_mode:
        world.get_world_settings().set_editor_property("default_game_mode", menu_mode)
    else:
        unreal.log_warning("VernalisMenuGameMode not found: compile the C++ module first.")

    level_subsystem.save_current_level()
    unreal.log("Vernalis: built " + LEVEL_PATH)


build()

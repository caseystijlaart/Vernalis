"""
Builds the Vernalis start screen level: /Game/Vernalis/Maps/L_MainMenu

Run inside the Unreal Editor:
    Tools > Execute Python Script... > pick this file

Re-running the script rebuilds the level from scratch.

The scene is a lightweight blockout using only engine basic shapes and a few
flat-colour materials: a low golden-hour sun, sky atmosphere, soft fog, a
white Danish farmhouse with a thatched roof, a red barn and a few trees.
The AVernalisMenuPlayerController fades it from grey to colour at runtime.
"""

import unreal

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

    m_grass = make_material("M_Preview_Grass", (0.20, 0.27, 0.09), 0.95)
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

    # --- Grade volume: starts grey, the menu controller adds colour ---------
    grade = spawn(unreal.PostProcessVolume, (0, 0, 0), label="Grade")
    grade.set_editor_property("unbound", True)
    grade.tags = ["VernalisGrade"]
    settings = grade.settings
    settings.set_editor_property("override_color_saturation", True)
    settings.set_editor_property("color_saturation", unreal.Vector4(0.08, 0.08, 0.08, 1.0))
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
    mesh(CUBE, m_wall, (0, 0, 130), (14, 4.2, 2.6), label="House_Walls")
    # Two thatch slabs meeting at the ridge (roof pitch 42 degrees).
    mesh(CUBE, m_thatch, (0, 118, 355), (14.6, 3.1, 0.45), rot(roll=-42), label="House_Roof_N")
    mesh(CUBE, m_thatch, (0, -118, 355), (14.6, 3.1, 0.45), rot(roll=42), label="House_Roof_S")
    # Timber framing: vertical posts along the front wall.
    for i, x in enumerate(range(-650, 651, 130)):
        mesh(CUBE, m_timber, (x, -212, 130), (0.12, 0.06, 2.6), label=f"House_Post_{i:02d}")
    mesh(CUBE, m_timber, (0, -212, 255), (14, 0.06, 0.12), label="House_Beam_Top")
    mesh(CUBE, m_timber, (0, -212, 10), (14, 0.06, 0.2), label="House_Beam_Sill")

    # --- Barn: Falu-red wing at a right angle (start of a four-wing farm) ---
    mesh(CUBE, m_barn, (900, 600, 120), (4, 10, 2.4), label="Barn_Walls")
    mesh(CUBE, m_timber, (900, 600, 262), (4.4, 10.4, 0.4), label="Barn_Roof")

    # --- Beech trees ---------------------------------------------------------
    trees = [(-1400, 900), (-1700, 300), (1700, -500), (2200, 700), (-900, 1500)]
    for i, (x, y) in enumerate(trees):
        mesh(CYLINDER, m_bark, (x, y, 200), (0.45, 0.45, 4), label=f"Tree_{i}_Trunk", folder="Trees")
        mesh(SPHERE, m_leaf, (x, y, 560), (5.5, 5.5, 4.8), label=f"Tree_{i}_Canopy", folder="Trees")

    # --- Menu camera: low, looking across the field at the farm -------------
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

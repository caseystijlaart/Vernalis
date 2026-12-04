"""
Asset slots for the start screen scene.

Paste the reference of a Fab / Megascans asset into a slot (in the Content
Browser: right-click the asset > Copy Reference, then keep only the part in
quotes, e.g. "/Game/Fab/Megascans/.../SM_Farmhouse.SM_Farmhouse").

Empty slots fall back to the simple blockout, so you can swap pieces in one
at a time. Re-run build_menu_level.py after changing this file.
"""

ASSETS = {
    # Buildings (static meshes). Placed with their pivot at the given spot.
    "farmhouse": "",
    "barn": "",
    "glasshouse": "",

    # Trees (static meshes, ideally Nanite). Used for every tree position.
    "tree_beech": "",

    # Ground material for the field, e.g. a Megascans grass/soil surface.
    "ground_material": "",
}

# Extra uniform scale applied to building meshes, in case an asset is
# modelled at a different size. 1.0 = as imported.
BUILDING_SCALE = 1.0
TREE_SCALE = 1.0

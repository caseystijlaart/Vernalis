"""
Builds the Vernalis start screen level: /Game/Vernalis/Maps/L_MainMenu

Run inside the Unreal Editor: Tools > Execute Python Script > this file.
Run build_colour_spread.py and import_plant_species.py first.
Re-running rebuilds the level from scratch.
"""

import importlib
import os
import sys

import unreal

_here = os.path.dirname(os.path.abspath(__file__)) if "__file__" in globals() else \
    os.path.join(unreal.Paths.project_dir(), "Scripts", "Unreal")
if _here not in sys.path:
    sys.path.append(_here)

import vernalis_assets  # noqa: E402
import vernalis_scene as vs  # noqa: E402
importlib.reload(vernalis_assets)
importlib.reload(vs)

LEVEL_PATH = "/Game/Vernalis/Maps/L_MainMenu"

vs.open_level(LEVEL_PATH)
vs.build_environment()
vs.plant_bed((-1500, 1150), awake=True)

camera = vs.spawn(unreal.CameraActor, (-2100, -1900, 240), vs.rot(pitch=-3, yaw=42), "MenuCamera")
camera.tags = ["VernalisMenuCamera"]
camera.camera_component.set_editor_property("field_of_view", 55.0)

vs.set_game_mode("/Script/Vernalis.VernalisMenuGameMode")
vs.save(LEVEL_PATH)

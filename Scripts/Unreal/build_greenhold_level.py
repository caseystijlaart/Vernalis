"""
Builds the first playable level: /Game/Vernalis/Maps/L_Greenhold

Run inside the Unreal Editor: Tools > Execute Python Script > this file.
Run build_colour_spread.py and import_plant_species.py first.
Re-running rebuilds the level from scratch.

Play: walk with WASD, look with the mouse, E wakes the dormant plant under the
crosshair (and records it in the herbarium), E again tends it to the next
growth stage, Tab opens the herbarium. Only a small circle around the
glasshouse has colour at the start; every plant you wake pushes the grey back.
"""

import importlib
import math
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

LEVEL_PATH = "/Game/Vernalis/Maps/L_Greenhold"
GARDEN = (-1100, 800)          # glasshouse / spread origin

vs.open_level(LEVEL_PATH)
vs.build_environment()

# Dormant plants: a ring around the garden, then further out into the field,
# so waking them pushes the colour outwards step by step.
species = vs.load_species()
for i, sp in enumerate(species):
    ring = 1 + i // 3                       # 3 plants per ring
    angle = (i * 2.4) % (2 * math.pi)       # golden-angle style spread
    dist = 700 + ring * 900
    x = GARDEN[0] + math.cos(angle) * dist
    y = GARDEN[1] + math.sin(angle) * dist
    vs.place_plant(sp, (x, y, 0), awake=False, yaw=math.degrees(angle))

# A second, smaller cluster of the first two species right by the glasshouse
# so there is something to wake within a few steps of the start.
for j, sp in enumerate(species[:2]):
    vs.place_plant(sp, (GARDEN[0] - 350 + j * 140, GARDEN[1] - 420, 0), awake=False)

start = vs.spawn(unreal.PlayerStart, (GARDEN[0] - 900, GARDEN[1] - 1300, 120), vs.rot(yaw=50), "PlayerStart")

vs.set_game_mode("/Script/Vernalis.VernalisGameMode")
vs.save(LEVEL_PATH)

"""
Creates or updates one UVernalisPlantSpecies data asset per entry in
Data/plant_species.json, in /Game/Vernalis/Data/Species (named DA_<Id>).

Run inside the Unreal Editor (Tools > Execute Python Script) after compiling
the C++ module. Safe to re-run: existing assets are updated in place, so you
can add mesh paths to the JSON later and run it again.
"""

import json
import os

import unreal

SPECIES_DIR = "/Game/Vernalis/Data/Species"
JSON_PATH = os.path.join(unreal.Paths.project_dir(), "Data", "plant_species.json")
STAGE_NAMES = ["Sprout", "Young", "Bloom"]

asset_lib = unreal.EditorAssetLibrary


def enum(enum_cls, name):
    """JSON uses PascalCase ('FullSun'); Python enums use UPPER_SNAKE ('FULL_SUN')."""
    snake = "".join("_" + c if c.isupper() and i else c for i, c in enumerate(name)).upper()
    return getattr(enum_cls, snake)


def get_or_create(asset_name):
    full = f"{SPECIES_DIR}/{asset_name}"
    if asset_lib.does_asset_exist(full):
        return unreal.load_asset(full), full
    factory = unreal.DataAssetFactory()
    factory.set_editor_property("data_asset_class", unreal.VernalisPlantSpecies)
    tools = unreal.AssetToolsHelpers.get_asset_tools()
    return tools.create_asset(asset_name, SPECIES_DIR, unreal.VernalisPlantSpecies, factory), full


def build_stages(mesh_paths):
    stages = []
    for i, name in enumerate(STAGE_NAMES):
        stage = unreal.VernalisGrowthStage()
        stage.set_editor_property("name", unreal.Text(name))
        stage.set_editor_property("scale", 1.0)
        stage.set_editor_property("days_to_next_stage", 2.0 + i)
        if i < len(mesh_paths) and mesh_paths[i]:
            mesh = unreal.load_asset(mesh_paths[i])
            if mesh:
                stage.set_editor_property("mesh", mesh)
            else:
                unreal.log_warning(f"Mesh not found: {mesh_paths[i]}")
        stages.append(stage)
    return stages


def run():
    with open(JSON_PATH, encoding="utf-8") as f:
        data = json.load(f)

    for entry in data["species"]:
        asset, full = get_or_create(f"DA_{entry['id']}")
        props = {
            "species_id": entry["id"],
            "common_name": unreal.Text(entry["common_name"]),
            "danish_name": unreal.Text(entry["danish_name"]),
            "latin_name": unreal.Text(entry["latin_name"]),
            "category": entry["category"],
            "lore": unreal.Text(entry["lore"]),
            "wake_season": enum(unreal.VernalisSeason, entry["wake_season"]),
            "light": enum(unreal.VernalisLight, entry["light"]),
            "moisture": enum(unreal.VernalisMoisture, entry["moisture"]),
            "soil": unreal.Text(entry["soil"]),
            "needs_cold_period": entry["needs_cold_period"],
            "companion_species": entry["companion"] or "None",
            "life_radius": float(entry["life_radius_cm"]),
            "growth_stages": build_stages(entry.get("meshes", [])),
        }
        for key, value in props.items():
            asset.set_editor_property(key, value)
        asset_lib.save_asset(full)
        unreal.log(f"Vernalis: species {entry['id']} -> {full}")


run()

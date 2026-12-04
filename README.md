# Vernalis

A story-driven, open-world garden game. Twenty years after a blight called the Grey wiped out most plant life, you inherit Greenhold, an abandoned botanical garden in the Danish countryside, and slowly bring lost species back to life.

The name comes from *vernalization*: the cold period some plants need before they can flower.

## Tech

- **Engine:** Unreal Engine 5.8
- **Code:** C++ module (`Source/Vernalis`) plus Blueprints
- **World:** World Partition, PCG for foliage
- **Lighting:** software Lumen (no hardware ray tracing required)

## Getting started

1. Install [Git LFS](https://git-lfs.com) and run `git lfs install` once.
2. Clone the repo.
3. Right-click `Vernalis.uproject` and choose **Generate Visual Studio project files**.
4. Open `Vernalis.uproject` (or build the `VernalisEditor` target from your IDE).

## Project layout

```
Vernalis/
├── Config/                  Engine, game, editor and input settings
├── Content/Vernalis/        All game assets live under this folder
│   ├── Core/                Game modes, player controller, save system
│   ├── Characters/Player/   Player character and animations
│   ├── Environment/
│   │   ├── Plants/          Revivable plant species and growth stages
│   │   ├── Landscape/       Terrain, materials, PCG graphs
│   │   ├── Buildings/       Danish farms, glasshouses, churches
│   │   └── Props/
│   ├── Materials/           Shared materials, grey-to-green colour spread
│   ├── VFX/                 Niagara systems
│   ├── UI/                  Herbarium, notebook, HUD
│   ├── Audio/{Music,SFX}/
│   ├── Maps/                Levels
│   └── Data/                Data assets and tables (plant definitions etc.)
├── Docs/                    Design notes
└── Source/Vernalis/         C++ game module
    ├── Public/
    └── Private/
```

## Conventions

- All project assets go under `Content/Vernalis/` so they never mix with marketplace or engine content.
- Asset prefixes follow the common Unreal style: `BP_` Blueprint, `M_` material, `MI_` material instance, `T_` texture, `SM_` static mesh, `SK_` skeletal mesh, `NS_` Niagara system, `WBP_` widget, `DA_` data asset, `DT_` data table, `L_` level.
- Binary assets are stored with Git LFS (see `.gitattributes`). Lock `.uasset`/`.umap` files before editing when working with others.

## Roadmap

1. Pre-production: story bible, plant list, mood boards
2. **Prototype:** Greenhold only, explore / find / revive / spread with a few plants
3. Vertical slice: Act 1 (spring) in final art style
4. Full content: Acts 2 to 4, all regions
5. Polish and release

## Start screen prototype

- **Unreal:** compile the `VernalisEditor` target, open the project, then run `Scripts/Unreal/build_menu_level.py` via *Tools > Execute Python Script*. It builds `L_MainMenu` (blockout farm, golden-hour sky, fog) and sets it as the startup map. Press Play: the scene starts grey and colour returns while the menu fades in.
- **Web look preview:** open `Tools/LookPreview/index.html` in a browser for a lightweight three.js version of the same scene and menu (`?menu=0` hides the menu, `?t=6` freezes a moment).

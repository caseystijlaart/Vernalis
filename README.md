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

Run these in the editor via *Tools > Execute Python Script*, in this order, after compiling the `VernalisEditor` target:

1. `Scripts/Unreal/build_colour_spread.py`: builds the post-process material for the grey-to-colour spread.
2. `Scripts/Unreal/import_plant_species.py`: creates a data asset per species from `Data/plant_species.json`.
3. `Scripts/Unreal/build_menu_level.py`: builds `L_MainMenu` (start screen, set as the startup map).
4. `Scripts/Unreal/build_greenhold_level.py`: builds `L_Greenhold`, the first playable level.

Press Play in `L_MainMenu`: the scene starts grey, colour spreads out from the glasshouse garden and the menu fades in. **Begin** loads `L_Greenhold`.

### Playing L_Greenhold

| Key | Action |
| --- | --- |
| WASD / mouse | Move / look |
| Shift | Sprint |
| Space | Jump |
| E | Wake the dormant plant under the crosshair (records it in the herbarium); press again to tend it to the next growth stage |
| Tab | Open / close the herbarium |

Only a small circle around the glasshouse has colour at the start. Every plant you wake pushes the grey back further.

### Code map

| Area | Files |
| --- | --- |
| Start screen | `UI/SVernalisMainMenu`, `Menu/VernalisMenuGameMode`, `Menu/VernalisMenuPlayerController` |
| Player | `Player/VernalisCharacter` (input built in code), `Player/VernalisPlayerController`, `Player/VernalisGameMode` |
| Plants | `Plants/VernalisPlantSpecies` (data asset), `Plants/VernalisPlant` (actor) |
| Colour spread | `World/VernalisSpreadSubsystem` + `M_PP_ColourSpread` |
| Herbarium / HUD | `Player/VernalisHerbariumSubsystem`, `UI/SVernalisHUD` |

### Making it realistic

The level starts as a blockout. To swap in real assets:

1. Add assets from Fab (Megascans and Megaplants are free): a farmhouse or barn, a beech tree, a ground material and plants for the species in `Data/plant_species.json`.
2. Paste their references into `Scripts/Unreal/vernalis_assets.py` (buildings, trees, ground) and into the `meshes` lists in `Data/plant_species.json` (one per growth stage).
3. Re-run steps 2 and 3. Empty slots keep the blockout, so you can swap pieces in one at a time.

To keep the build small: only import what you use, keep most textures at 2K, and use Nanite meshes.

### Web look preview

`Tools/LookPreview/index.html` is a rough three.js sketch of the layout and menu. It is not representative of the final visuals.

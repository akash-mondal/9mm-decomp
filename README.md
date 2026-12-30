# 9mm decompilation

A rewrite of the Mac version of 9mm (Gameloft, 2011) as readable C++. Every function is tested against the original machine code. The goal is a version that runs in the browser as WebAssembly.

**It is work in progress. Nothing playable yet.**

This repository has no game files: no program, no levels, no textures, no sound. You need your own copy of the game for the tools, and later to play.

## Progress

| | Functions | Machine code |
|---|---:|---:|
| Rewritten, every branch tested | 139 | 16 KB |
| Rewritten, some branches not reached by the test | 88 | 50 KB |
| Rewritten, cannot be run by the test yet | 16 | 9 KB |
| **To write in all** | **12,764** | **2,689 KB** |

Tested so far: **1.8 %** of the functions, **2.5 %** of the code.

The program has 23,534 functions. The ones not counted above come from the compiler, from the C++ library, from templates that are still to do, or from open-source libraries whose official releases can be used: FreeType 2.3.7, libpng 1.2.16, Lua 5.1, zlib, TinyXML, Musepack, stb_vorbis and DDHidLib.

Classes with the most finished functions:

| Class | Done | Of |
|---|---:|---:|
| `PlayerAnimationComponent` | 38 | 61 |
| `CustomSceneNodeAnimatorSet` | 17 | 21 |
| `CWeaponManager` | 15 | 71 |
| `CGameObject` | 12 | 81 |
| `Comms` | 12 | 69 |
| `VoxSoundManager` | 12 | 41 |
| `CHighwayComponent` | 11 | 12 |
| `CLevel` | 9 | 117 |
| `XPlayerLeaderBoard` | 9 | 31 |
| `Menus::JoinGameMenuBT` | 9 | 11 |
| `GS_InGameMenuFlash` | 9 | 10 |
| `CGameProgress` | 6 | 10 |
| `RenderFX` | 5 | 45 |
| `Menus::LeaderBoardMenu` | 5 | 10 |
| `CTriLooseOctTreeNode` | 5 | 7 |
| `Menus::IgmHelp` | 4 | 18 |
| `Menus::MainMenuInfo` | 4 | 13 |
| `FlashManager` | 3 | 66 |
| `CUpgradesManager` | 3 | 34 |
| `GS_IngameLoading` | 3 | 10 |
| `Menus::OnlineGameMenu` | 2 | 18 |
| `Menus::IgmUnlockSkillsMenu` | 2 | 17 |
| `Menus::SummaryScreen` | 2 | 17 |
| `CComponentBuiltinCollisionBox` | 2 | 2 |
| `CComponentEnemySounds` | 2 | 2 |

## How a function is tested

1. `tools/prep.py` reads the original program and finds its functions, calls and branches.
2. `tools/h.c` runs one original function by itself. Every call it makes to other game code is caught and written down. Memory is made up as the function asks for it, and the inputs are varied until all branches have run and small changes to the machine code are noticed.
3. The new C++ is compiled for the same processor and runs on the same inputs. Its result, its calls with their arguments, and everything it writes to memory have to match.

`tools/nine.py` hands out the work and stores what passes. `tools/GUIDE.md` explains how functions are written.

A passing test is strong evidence, not proof. Field names such as `m_unk_1C` mean the offset is known but the meaning is not yet.

## Where things are

- `src/`: the rewritten functions, by class
- `src/include/`: class layouts worked out from the program
- `tools/`: the tester and the work queue
- `progress.json`: the numbers above

## Open-source parts

Parts of the game's engine descend from open-source projects, and the rewritten code of those parts uses their official releases as a guide. It is altered and is not the original software:

- `glitch`: [Irrlicht Engine](https://irrlicht.sourceforge.io) 1.5, Copyright (C) 2002-2009 Nikolaus Gebhardt, zlib licence
- `gameswf`: gameswf by Thatcher Ulrich and others, public domain

9mm is a game by Gameloft. This project is not connected to Gameloft.

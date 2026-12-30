# 9mm decompilation

A rewrite of the Mac version of 9mm (Gameloft, 2011) as readable C++. Every function is tested against the original machine code. The goal is a version that runs in the browser as WebAssembly.

**It is work in progress. Nothing playable yet.**

This repository has no game files: no program, no levels, no textures, no sound. You need your own copy of the game for the tools, and later to play.

## Progress

| | Functions | Machine code |
|---|---:|---:|
| Rewritten, every branch tested | 1,571 | 121 KB |
| Rewritten, some branches not reached by the test | 366 | 156 KB |
| Rewritten, cannot be run by the test yet | 58 | 24 KB |
| **To write in all** | **12,764** | **2,689 KB** |

Tested so far: **15.2 %** of the functions, **10.3 %** of the code.

The program has 23,534 functions. The ones not counted above come from the compiler, from the C++ library, from templates that are still to do, or from open-source libraries whose official releases can be used: FreeType 2.3.7, libpng 1.2.16, Lua 5.1, zlib, TinyXML, Musepack, stb_vorbis and DDHidLib.

Classes with the most finished functions:

| Class | Done | Of |
|---|---:|---:|
| `CMemoryStream` | 41 | 43 |
| `NPCAnimationComponent` | 31 | 33 |
| `DataPacketLobby` | 30 | 46 |
| `PlayerAnimationComponent` | 28 | 61 |
| `CGameObject` | 26 | 81 |
| `CIPhoneSocket` | 25 | 31 |
| `CWeaponManager` | 24 | 71 |
| `GLXPlayerHttp` | 23 | 23 |
| `CHealthComponent` | 22 | 24 |
| `RemotePlayerComponent` | 21 | 38 |
| `CMotionComponent` | 20 | 55 |
| `RenderFX` | 20 | 45 |
| `CFpsParticleBoxEmitter` | 20 | 39 |
| `CLevel` | 18 | 117 |
| `CLuaScriptManager` | 18 | 19 |
| `Menus::JoinGameMenu` | 17 | 22 |
| `Menus::IgmCustomizeControls` | 16 | 22 |
| `CStateAutomatComponent` | 16 | 19 |
| `FlashJoystick` | 16 | 19 |
| `Menus::MainMenuHelpScrn` | 16 | 18 |
| `CAnimationComponent` | 15 | 23 |
| `Menus::OnlineAdvancedMenu` | 15 | 23 |
| `GenericDataPacket` | 15 | 16 |
| `StanceButton` | 15 | 15 |
| `Comms` | 14 | 69 |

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

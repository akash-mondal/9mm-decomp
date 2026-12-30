# 9mm decompilation

A rewrite of the Mac version of 9mm (Gameloft, 2011) as readable C++ that compiles back to the original machine code. A later goal is a version that runs in the browser as WebAssembly.

**It is work in progress. Nothing playable yet.**

This repository has no game files: no program, no levels, no textures, no sound. You need your own copy of the game for the tools, and later to play.

## Progress

| | Functions | Machine code |
|---|---:|---:|
| **Byte for byte the original** | **976** | **43 KB** |
| Rewritten, every branch tested or bytes identical | 2,235 | 195 KB |
| Rewritten, some branches not reached by the test | 561 | 271 KB |
| Rewritten, cannot be run by the test yet | 107 | 55 KB |
| **To write in all** | **12,764** | **2,689 KB** |

Tested so far: **21.9 %** of the functions, **17.3 %** of the code.

The program has 23,534 functions. The ones not counted above come from the compiler, from the C++ library, from templates that are still to do, or from open-source libraries whose official releases can be used: FreeType 2.3.7, libpng 1.2.16, Lua 5.1, zlib, TinyXML, Musepack, stb_vorbis and DDHidLib.

Classes with the most finished functions:

| Class | Done | Of |
|---|---:|---:|
| `CGameObject` | 57 | 81 |
| `PlayerAnimationComponent` | 55 | 61 |
| `CFpsParticleSystemSceneNode` | 47 | 56 |
| `CMemoryStream` | 41 | 43 |
| `CWeaponManager` | 38 | 71 |
| `RemotePlayerComponent` | 34 | 38 |
| `CLobbySkin` | 33 | 76 |
| `NPCAnimationComponent` | 32 | 33 |
| `DataPacketLobby` | 30 | 46 |
| `CLevel` | 27 | 117 |
| `MpManager` | 27 | 98 |
| `CWeaponComponent` | 27 | 34 |
| `FlashArrowMenu` | 26 | 33 |
| `GLXPlayerUser` | 26 | 31 |
| `CDestroyableComponent` | 26 | 28 |
| `CIPhoneSocket` | 25 | 31 |
| `CMotionComponent` | 24 | 55 |
| `WeaponSwitcher` | 23 | 24 |
| `CPlayerBaseComponent` | 23 | 23 |
| `GLXPlayerHttp` | 23 | 23 |
| `CHealthComponent` | 22 | 24 |
| `RenderFX` | 21 | 45 |
| `DefaultDataPacket` | 21 | 39 |
| `CCylinderSceneNode` | 21 | 24 |
| `CFpsParticleBoxEmitter` | 20 | 39 |

Also on [ByteMatch](https://bytematch.dev/akash-mondal/9mm-decomp).

## Identical bytes

The original was built with Apple GCC 4.2.1 (build 5666.3, official open-source release) and `-Os -mtune=core2`. The rewritten code is compiled with the same compiler and compared byte for byte; addresses of calls and data are compared by what they point to. A function that gives identical bytes is finished. The others behave like the original in the test below, but the compiler still makes different instructions from them. `tools/m9.py` does the comparison.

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

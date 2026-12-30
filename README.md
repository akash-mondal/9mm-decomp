# 9mm decompilation

A rewrite of the Mac version of 9mm (Gameloft, 2011) as readable C++ that compiles back to the original machine code. A later goal is a version that runs in the browser as WebAssembly.

**It is work in progress. Nothing playable yet.**

This repository has no game files: no program, no levels, no textures, no sound. You need your own copy of the game for the tools, and later to play.

## Progress

| | Functions | Machine code |
|---|---:|---:|
| **Byte for byte the original** | **5,473** | **288 KB** |
| Rewritten, every branch tested or bytes identical | 6,030 | 396 KB |
| Rewritten, some branches not reached by the test | 474 | 257 KB |
| Rewritten, cannot be run by the test yet | 95 | 50 KB |
| **To write in all** | **12,764** | **2,689 KB** |

Of the original's 617 source files, **46 are fully linked** (12 with code of their own, 34 of which only the start-up routine is left). Another 1,655 start-up routines and template functions, not counted in the table, come out identical when whole files are compiled.

Tested so far: **51.0 %** of the functions, **24.3 %** of the code.

The program has 23,534 functions. The ones not counted above come from the compiler, from the C++ library, from templates that are still to do, or from open-source libraries whose official releases can be used: FreeType 2.3.7, libpng 1.2.16, Lua 5.1, zlib, TinyXML, Musepack, stb_vorbis and DDHidLib.

Classes with the most finished functions:

| Class | Done | Of |
|---|---:|---:|
| `(free functions)` | 136 | 717 |
| `glitch::video::CNullDriver` | 102 | 114 |
| `gameswf::character` | 64 | 85 |
| `CGameObject` | 60 | 81 |
| `CLevel` | 59 | 117 |
| `PlayerAnimationComponent` | 56 | 61 |
| `CWeaponManager` | 48 | 71 |
| `CFpsParticleSystemSceneNode` | 48 | 56 |
| `CLobbySkin` | 44 | 76 |
| `PlayerComponent` | 43 | 87 |
| `glitch::scene::ISceneNode` | 43 | 73 |
| `CMemoryStream` | 43 | 43 |
| `MpManager` | 41 | 98 |
| `DataPacketLobby` | 37 | 46 |
| `vox::VoxEngineInternal` | 36 | 65 |
| `FlashManager` | 35 | 66 |
| `CFpsParticleBoxEmitter` | 35 | 39 |
| `RemotePlayerComponent` | 35 | 38 |
| `Menus::HudState` | 34 | 63 |
| `glitch::video::CCommonGLDriverBase` | 34 | 49 |
| `CTrophyManager` | 34 | 41 |
| `MenuState` | 33 | 36 |
| `RenderFX` | 32 | 45 |
| `NPCAnimationComponent` | 32 | 33 |
| `Comms` | 31 | 69 |

Also on [ByteMatch](https://bytematch.dev/akash-mondal/9mm-decomp).

## Identical bytes

The original was built with Apple GCC 4.2.1 (build 5666.3, official open-source release) and `-Os -mtune=core2`. The rewritten code is compiled with the same compiler and compared byte for byte; addresses of calls and data are compared by what they point to. A function that gives identical bytes is finished. The others behave like the original in the test below, but the compiler still makes different instructions from them. `tools/m9.py` does the comparison.

The parts of the game were built with different switches, and the program shows which: the game with `-fno-regmove`, the audio, engine and Flash libraries with `-fno-exceptions -fvisibility=hidden`, the online library as position-independent code. GCC 4.2 also carries one number from function to function (where it starts to look for a scratch register), so for a single function the comparer tries its six possible values.

## Fully linked files

The order of the functions in the program shows where one original source file ends and the next begins (`tools/tu.py`). `tools/link.py` compiles everything we have of one file as one text, puts every function, start-up routine, template, table, exception table and unwind entry at its original address and compares all of it. A file counts as linked only if nothing is missing and nothing differs. Constructors and templates that nothing uses may be left out, because the original was linked with `-dead_strip`. At the end the program is written again with these files taken only from our objects, and its SHA-256 has to be that of the original.

## Code written without a model

Most of the small functions are written by a program: `tools/gen.py` turns the output of the [Kuna](https://github.com/Noelo-Lab/kuna) decompiler and our headers into C++, repairs it by the compiler's messages, and keeps it only if the bytes are identical. `tools/perm.py` takes the near misses and rewrites them at random, without changing the meaning, until they match. `tools/auto.py` runs both over everything that is open.

## How a function is tested

1. `tools/prep.py` reads the original program and finds its functions, calls and branches.
2. `tools/h.c` runs one original function by itself. Every call it makes to other game code is caught and written down. Memory is made up as the function asks for it, and the inputs are varied until all branches have run and small changes to the machine code are noticed.
3. The new C++ is compiled for the same processor and runs on the same inputs. Its result, its calls with their arguments, and everything it writes to memory have to match.

`tools/nine.py` hands out the work and stores what passes. `tools/GUIDE.md` explains how functions are written.

A passing test is strong evidence, not proof. Field names such as `m_unk_1C` mean the offset is known but the meaning is not yet.

## Where things are

- `src/`: the rewritten functions, by class
- `src/include/`: class layouts worked out from the program
- `src/start/`: files of which the original's linker left only the start-up routine
- `tools/`: the tester and the work queue
- `progress.json`: the numbers above

## Open-source parts

Parts of the game's engine descend from open-source projects, and the rewritten code of those parts uses their official releases as a guide. It is altered and is not the original software:

- `glitch`: [Irrlicht Engine](https://irrlicht.sourceforge.io) 1.5, Copyright (C) 2002-2009 Nikolaus Gebhardt, zlib licence
- `gameswf`: gameswf by Thatcher Ulrich and others, public domain
- Some menu, Flash and app classes (`RenderFX`, `MenuFX`, `MenuState`, `MenuWidget`, `Application`, `PostEffects`): the [OpenGangstar](https://github.com/OpenGangstar) decompilations of other games on the same engine served as a guide. MIT licence, Copyright (c) 2026 the Gangstar: Miami Vindication, Gangstar Rio: City of Saints and Gangstar: West Coast Hustle decompilation contributors. The licence text is in `LICENSE.OpenGangstar`

- `tools/mutate.py`: from [Byte Tactics](https://github.com/gibbo101/ra2-decomp), MIT licence, Copyright (c) 2026 Hector Bailey. The licence text is in the file

9mm is a game by Gameloft. This project is not connected to Gameloft.

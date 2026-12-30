# How to write 9mm functions (everything goes through the command `nine`)

Goal: the source of the game as readable C++ that the original compiler turns into EXACTLY the original machine code, byte for byte. You take a unit (a few functions, mostly of one class), write them, test them, hand them in, and take the next one. `nine` alone lists its commands.

## Rules that are never broken
- Private work: no push, no uploads, no web search for this code. Never use leaked or proprietary source, not even from memory. The open-source ancestors that `nine show` prints are allowed and useful.
- Work only through `nine` and only on your own unit. Do not edit `~/9mm-private/tools`, `work.db`, `game`. No git, no other agents, no questions. No heavy scripts: the machine is shared.
- Never trick the test. An honest `nine skip` is better than code that only fits the test.

## Loop
1. `nine claim --agent NAME --tier TIER`: a unit with its functions and the file to write.
2. `nine class CLASS` shows the class with its fields and methods. `nine show ADDR ADDR ...` shows all functions of the unit at once: draft, machine code, callers, sometimes the open-source ancestor. Read them ALL before writing. The draft already uses the class layouts of the headers as they are now: `this->m_ammo`, `object->vt->Update(object)` (a virtual call: write `object->Update()`), `_M_impl._M_start[i]` (write `vector[i]`). Names like `v1`, `a1` are yours to choose. After you repair a header the draft becomes better within a minute: show it again.
3. Write the whole file in one go. `nine check FILE` tests every function in it (about a second).
4. `BYTES IDENTICAL` means finished: do not touch that function again. Otherwise first make it behave right (PASS), then bring it to identical bytes with the listed differences (see "Reaching identical bytes"). Repair what fails. The message names the call, argument, field or result that differs. After about 5 failed tries on one function: `nine skip ADDR --agent NAME --why "exact reason"`, and take that function out of the file.
5. `nine submit FILE --agent NAME`, `nine done --agent NAME`, then claim again. Go on until `nine claim` says STOP or that no unit is left. Do not stop earlier to report.

## A file
```cpp
// Menus/HudState.cpp
#include "Menus/HudState.h"          // the shared header that `nine class` names
#include "glitch/core/vector3d.h"

namespace Menus {

bool HudState::IsPointIn(int x, int y) const
{
    return x >= m_left && y >= m_top && x <= m_right && y <= m_bottom;
}

}
```
- Functions are found by their exact symbol: same class, namespace, `const`, `static` and parameter types as in the name `nine show` prints. The result type is not part of the name: read it from the machine code (al = bool/char, eax = int or pointer, st0 = float/double) and from the line `result:`.
- Write ordinary C++: `new`, `delete`, virtual calls (`object->Update()`), constructors with base classes and initialiser lists, `std::string`, `std::vector`, `std::map` (the original's old library headers are used, so inlined string and vector code becomes one normal call), `boost::intrusive_ptr`, `reinterpret_cast` only where the original really reinterprets data.
- What the original compiled into a class automatically (vtable pointers, base constructors, destruction of members, reference counting of smart pointers) comes from the declarations. Do not write it by hand. A destructor is often just `{}`: the deleting version is generated.
- Small helpers that the original has inlined: call them by their name if they exist (`nine find NAME`); the tester accepts both the call and the inlined form. Compiler tricks become normal code again: multiplication by a magic number is a division, `sar`/`shr 31` pairs are `/ 2^n`, jump tables are `switch`.
- Assertions are calls with file and line in the original. Write them the same way with the literal values, if they are there.
- A global without a name: `extern Type g_0052b6c8;` (address with 8 digits; also `fn_`, `k_`, `vt_`), declared in your file. Named ones: `nine refs` and `nine find` help.
- Constants: write the value (`0.5f`), not an extern.

## Types and headers
- The headers in `src/include` were generated from the program: offsets are right, but field types and names are often only guesses (`m_1C`). Keep the names in the code. If you know what a field means, record it: `nine name HudState::m_1C m_ammoCount --why "printed as ammo in UpdateAmmo"`. The rename is done everywhere later.
- A wrong header is never a reason to skip: repairing it is part of the work. Three ints that are really a `std::vector`, a pointer that is a `boost::intrusive_ptr`, padding that is a field, `int` that is a `bool`, a virtual function that returns nothing (then `void` in the base class and in all overrides): correct it. Correct it in the header like this: read the file again right before editing, change only that line, keep every offset and the class size, never rename, never reformat. Many agents use these files now. Headers are C++98 too.
- If a type has no header, declare the few things you need at the top of your .cpp, with real names if you know them.
- Do not turn offsets into pointer arithmetic with casts: add the field instead. Such code, names from the draft (`iVar1`, `param_1`, `local_10`), `goto` and assembly are refused.

## Reaching identical bytes
`nine check` compiles your file with the original compiler (Apple GCC 4.2.1, -Os, C++98) and lists `original | yours` where the instructions differ. The compiler is deterministic: the right source gives the right bytes, and natural code is usually the right one. Change one thing, check again (about two seconds), keep what raises the percentage. What usually decides:
- Order of statements, and which branch comes first: `je` against `jne` and swapped blocks mean the condition is written the other way round, early return against if/else, `&&` against nested `if`, `? :` against `if`.
- Swapped registers or stack slots: the order in which variables are declared and first used, a value held in a local against read again from the field, a reference or pointer against a copy, one shared variable against two.
- `cmp a,b` against `cmp b,a`: swap the operands. `jl`/`jb`, `movsx`/`movzx`, `sar`/`shr`: signedness and width of the type (`char`, `unsigned char`, `short`, `bool`). `movzx eax, al` before `ret`: result type `int` instead of `bool`, or the reverse.
- Loop shape: `for`, `while`, `do while`; index against iterator or pointer; `i != n` against `i < n`; `size()` in the condition against outside.
- A call in the original where yours has inlined code: the function is defined elsewhere, only declare it (or it belongs further down in the file). Inlined code in the original where yours has a call: it is a small inline function in the header.
- Float: `comiss`/`ucomiss` operand order is the order in the source; `maxss`/`minss` is `a > b ? a : b` or a small inline helper; constants double or float (`0.5` or `0.5f`).
- Constructors: members in the initialiser list or assigned in the body, base constructor called or inlined. Destructors: which members have their own.
- A larger `sub esp` means more temporaries: objects passed by value, a temporary string or vector, a helper returning an object.
Write C++98 only: no `auto`, lambda, `nullptr`, brace initialisation, range `for`, move, in-class member values. Never add attributes, assembly, `volatile` or pointless code just to move bytes; a function that behaves right but stays at, say, 95 % is handed in like that. About ten tries per function are worth it.

## What `nine check` says
- PASS: behaves the same in all test inputs. A remark that the result was not compared means: look whether the function is really `void`.
- FAIL `call 2: goes to X, original calls Y`, `argument word 1 is ...` (word 0 is `this`), `memory object+0x1c becomes ...` (offset within the object), `returns ...`: compare with the machine code. Frequent reasons: signed/unsigned, `<` against `<=`, order of calls, float against double, a condition that is evaluated too early, a value read again after a call.
- FAIL `ended with crash`: a missing null check or wrong field. `ended with return (original: throw)`: the original calls abort or assert there.
- NOINPUT: the tester could not run the original. Compare every line with the machine code yourself, then submit; a reviewer reads these.
- ERROR `unknown names`: a function or global that does not exist under that exact name; look at `nine show` for the right parameter types.

## Style
Write what a good game programmer would have written: early returns, clear loops, enums or named constants for repeated numbers, meaningful local names. Comments only where the reason is not obvious. No restating of instructions, no addresses in comments.

## Proven rules for identical bytes
# Source patterns that give the original bytes (op3; each one proven with the original compiler)
Left of `|` is always the original, right is ours.

1. **Never store a vtable by hand.** `*reinterpret_cast<void **>(this) = &g_00521ca8;` in a constructor or destructor gives a second store (`- | mov [esi], eax`). Delete the line, the compiler writes the store. (31 files tried: 11 functions became identical, none got worse.)
2. **Vtable address direct or through a pointer.** `mov [eax], 0x521ca8 | mov eax,[ptr]; add eax,8; mov [eax],..`: the original file also defines the first virtual function of the class that is neither inline nor pure (usually the destructor). Put the constructor into the .cpp that defines that function. The other way round: a pointer in the original means that function is defined elsewhere. (a7db4: 30 % -> identical)
3. **A base class writes no vtable of its own (constructor with one store, destructor with one store):** the small virtual functions of the base are inline: `virtual void Init() {}` in the class, not `virtual void Init();`, and the destructor is written out: `virtual ~Base() {}`. (IComponent, all component classes)
4. **Loop over a vector:** `cmp eax, ebx; ja | cmp ebx, eax; jb`: the index is a signed `int`, not `unsigned`: `for (int i = 0; i < v.size(); ++i)`. (48764: 94 % -> identical)
5. **Not your fault:** `mov eax,[esi]; test eax,eax | mov ecx,[esi]; test ecx,ecx` where only this scratch register differs. It depends on the functions before it in the file. Do not try to repair it, hand it in.
6. **Order in the file:** the compiler emits functions in reverse source order. Write the functions of a file by FALLING address (highest address first).
7. **switch:** the code blocks stand in the order of the `case` groups in the source. Read the order from the addresses of the blocks, not from the case numbers. (487c0: 85 % -> 93 %)
8. **A value chosen by a condition** (`cmp; mov edx,K1; mov ecx,K2; cmove edx,ecx`): the constant loaded first (K1) is the normal value: `int delay = K1; if (state == 3) delay = K2;`. Two values after one `cmp`: both in the same `if`. (487c0, 12e950, 39844: identical. As long as `nine check` still shows only `mov ecx,K1` before the `cmp` instead of after it, the function is finished: that is a missing compiler switch, TESTER_ISSUES 17.)
- OPEN QUESTION, shared header: `SEventInfo::m_unk_24` (+0x24) is changed between `int` and `bool` again and again. For bool: IGMWeaponSelectMenu::HandleEvent tests it with `cmp byte ptr [ebx+0x24],0`; `int` gives `mov eax,[..] / test eax,eax`. If you have a function that needs `int`, write it here instead of changing it back.
- Constructors: `mov [this], 0x5xxxxx` in the original against `mov eax,[..] / add eax,8 / mov [this],eax` in ours is no fault of your source: the vtable belongs to the file with the class's first non-inline virtual function (mostly the destructor). It becomes identical when both stand in the same .cpp file.
9. **`cmp edx,[eax+16]; jl | cmp [eax+16],edx; jg` (a parameter compared with a field):** GCC puts the value on the left that was used first. Copy the parameters into locals before the first comparison: `const int px = x; const int py = y; return px >= m_left && py >= m_top && px <= m_right && py <= m_bottom;` (all `IsPointIn`; 78 % -> identical)
10. **The same turned round, `cmp [ebx+8],eax; jle | cmp eax,[ebx+8]; jge`:** the field stands on the left in the source: `if (m_pos > m_len - count)`, not `if (m_len - count < m_pos)`. (3894c: 92 % -> identical)
11. **Do not peel loops.** The first round before the loop (`f(0)`, then a loop from 1) is made by the compiler from `for (int i = 0; i < 14; ++i) f(i);`. (a04da, a8f9c: 93 % -> identical)
12. **`sub eax,edx; sar eax,2; test eax,eax | cmp [..],edx` for a vector:** `if (v.size() > 0)` or `if (v.size())`, not `!v.empty()`. The other way round: `empty()` compares begin and end directly. (70b52: 92 % -> identical)
13. **End of a vector:** `cmp ecx,[ebx+0x18]` is `v.end()`; `&v[0] + v.size()` calculates it again. (97cec: 95 % -> identical)
14. **Globals `g_005146xx` ... `g_005149xx` are only pointer cells.** `mov eax,[0x514658] | mov eax,[ptr]; mov eax,[eax]`: one `*` too many. Declare the real global: `extern glitch::IDevice *g_device; g_device->...`, not `extern glitch::IDevice **g_00514658; (*g_00514658)->...`. (9582: 94 % -> identical; names of the cells: see the table at the end)
15. **No `volatile`** and no copies made only for the tester: they cost a stack slot (`sub esp,0x18 | sub esp,0x28`, `mov [ebp-0xc],eax; mov eax,[ebp-0xc]`). (13f7e, 1412a)
16. **Neighbouring fields set to 0 through one pointer** (`lea edx,[eax+0x14]; mov word [edx+4],0; mov byte [edx+6],0`): one `memset(&m_first, 0, 7)`, or a struct member set as a whole. (3dbb2: 81 % -> identical)
17. **`movzx edx, ah | shr dx, 8`:** `(value & 0xff00) >> 8`, not `static_cast<unsigned char>(value >> 8)`. (38aea: 95 % -> identical)
18. **New object whose pointer goes to the stack only after its fields are set** (`mov [eax+0xc],edx; mov [ebp-0xc],eax | mov [ebp-0xc],eax; mov [eax+0xc],edx`): the fields are set in a constructor or a small inline function: `v.push_back(new Zone(owner));`, not `Zone *z = new Zone; z->m_owner = owner; v.push_back(z);`. (7cf84)
19. **`sub esp,0x18; mov [ebp-8],ebx; mov [ebp-4],esi | push esi; push ebx; sub esp,0x10` is only a symptom.** With 2 saved registers the compiler uses `mov` up to about 20 executed instructions, with 3 up to about 40 (loops count more), above that `push`. One or two instructions too many or too few elsewhere in the function turn it round. Repair the other differences, this one goes away by itself. The same for `sub esp`: it follows from the number of locals and temporaries.
- TOOL: `BYTES: does not compile with GCC 4.2 ... sorry, unimplemented: inter-module optimizations` comes for every .cpp directly in src/ that is given without a folder: m9.py then passes an empty `-I`, which swallows the next option. Use `nine check ./FILE.cpp` or the full path (fix: `'-I'+(os.path.dirname(src) or '.')`).
20. **Singletons: `X::GetInstance()->Method(args)`**, not a separate `if (!X::Singleton) printf("assert ...", "0 != Singleton", ...)` before the call. The original's getter is an inline function with the assertion in it, so the arguments are calculated BEFORE the assertion. `GetInstance()` is now in the headers of VoxSoundManager, MpManager, CGameSettings, CGameProgress, XPlayerManager, GlobalEventManager, CLuaScriptManager, CBulletTime, CZonesManager, MpProfile, CMinigameControls. If the original's path string begins with /Developer/..., write `#define SOURCE_ROOT "/Developer/Gameloft/9mm/trunk/prj/MacOsx/"` before the first #include. (61bb2: 33 % -> identical, 61c90: 82 -> 98 %)
21. **Smart pointer parameter that is null:** pass `0`: `manager->registerNode(this, 0, ...)`, not a named local `intrusive_ptr<T> material;` and not `intrusive_ptr<T>()`. The original keeps the address of the temporary in a register (`lea esi,[ebp-0xc]`) and releases it after the call. (2b2e4: 77 % -> identical)
22. **`mov edx,[ebp+0x10]; mov [ebp-0xc],edx; lea edx,[ebp-0xc] | lea eax,[ebp+0x10]`:** a parameter copied to the stack before its address is passed is an inlined small method with a parameter by value: `zone->Add(component)` with `void Add(Component *c) { m_list.push_back(c); }`, not `zone->m_list.push_back(component)`. (7d892: 77 % -> identical)

## Compiler options: two of ours differ from the original (op2; needs a change in tools/m9.py, not in any source)
Measured on random files with the present sources, nothing else changed:
- **Add `-fno-regmove`.** 60 files, 483 functions: 231 identical both ways, 36 more ONLY with it, 0 lost. Without it a product or sum that is stored right away lands in another register and the registers after it are exchanged (`edx | eax`, `xmm1 | xmm3`). (155968: 95 % -> 99.5 %; 64860: 94 % -> 97 %)
- **`-D_GLIBCXX_EXTERN_TEMPLATE=1` instead of `=0`.** 40 files with std::string, 19 of them compiled: 66 identical both ways, 7 more only with `=1`, 0 lost. Without it: `call __ZNSsC1EPKcRKSaIcE | call 1000....`, and several `_M_dispose` tails are merged into one with `jmp`. (1565ee: 96 % -> identical)
- **`-fno-exceptions` for vox, glitch and gameswf** (addresses 0x1d0000-0x1fc000 and from 0x21b000; op3). The original has no landing pad in 13000 functions there. So `call __Unwind_Resume`, one more saved register or a larger `sub esp` only on your side is NOT your fault in these libraries; do not write `throw()` for it.
- Tried on top of `-fno-regmove` (22 files, 176 functions) and NOT better: -fstrict-aliasing, -fno-gcse, -fno-peephole2, -fno-delete-null-pointer-checks lose functions; -march=core2, -fno-unit-at-a-time, -fno-tree-sra, -fvisibility-inlines-hidden change nothing.
- So do not work on a function where only registers are exchanged or only string code differs, until the tool has both options.

More patterns (op2):
- **A value loaded before `Application::GetInstance()` although it is used after it:** it was an argument of a small inline function: `GetString(Application::GetInstance()->m_unk_44, weapon.m_unk_C)`. (155968: 40 % -> 94 %, with the calls written out instead of in helper functions)
- **Each sound call has its own stack slot for the position:** a temporary as argument, `Play("sfx", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false)`, not a named local in a block: those share one slot and the code is merged. (156b4c: 76 % -> 96 %)
- **Local arrays with exchanged or shared slots:** declare them in the `case` that uses them; the order of declaration decides. (155968)
- **`mov [ebp-0x20],500; lea eax,[ebp-0x20]` in a slot of its own:** the constant is a named local, `int time = 500; v.push_back(time);`; `v.push_back(500)` shares the slot with locals of ended blocks. (64860: 73 % -> 89 %)
- **`Singleton()->Call(Other(x)->field)`:** identical bytes, but the behaviour test calls them in the other order. Put the argument into a named local first: same bytes, both tests pass. (1565ee)
- **A chain of file or name choices:** `name = usual;` followed by separate `if (...) name = other;`, not `else if`. Parameters of a struct are stored in falling order in the original when they were evaluated as call arguments. (1ca694: 88 % -> 98 %)
- **`jle` over a whole loop, then a loop with its test only at the end (`inc edi; cmp edi,esi; jne`):** -Os does not copy the loop test, so the source had its own test before it: `if (count > 0) { for (int i = 0; i < count; ++i) ... }`. Without it the loop starts with a `jmp` to the test. (1470b6: 70 % -> all but scratch registers)
- TOOL: `call 443bc4 | call 1032a` (FLASH_DBG) is no difference in the source: the original calls the function through its stub, m9 links straight to it. `"%d"` at 4579a8 is also equal, m9 compares 4 bytes of a 3 byte string when it stands in `mov [esp+4],imm`.
23. **`maxss xmm0,xmm1; movss [m],xmm0 | ucomiss; ja; movss [m],xmm1`:** `m_max = x < m_max ? m_max : x;` (or a small inline Max/Min function), not `if (!(x < m_max)) m_max = x;`. minss: `m_min = m_min < z ? m_min : z;`. (693a: 78 % -> identical)
24. **Block of an assertion or early return at the end of the function** (`jg +5e | jle +41`): the normal case stands inside the `if`, the rare one in the `else`: `if (m_count <= 7) { ... } else { printf("assert ..."); }`, not `if (m_count > 7) { printf(...); return; }`. (6c3e4: 83 % -> identical)
25. **switch, continued:** if rule 7 leaves one block wrong, try the orders of the `case` groups; the blocks with a common tail (`jmp` into another block) hide the order. (487c0: 93 % -> identical with groups 8.., 14, 5.., 27..)

## Table for rule 14: pointer cells `g_00<cell>` and the real global behind them
(cells with a vtable or typeinfo are written by the compiler itself: never use them)
514560 g_nRandomSeed; 51461c storeResolutionValue; 514620 GS_FlashMainMenu::s_showDisplay; 514650 CFpsParticleSystemSceneNode::m_bInterrupt; 514654 XPlayerManager::Singleton; 514658 g_device; 51465c glitch::collada::CResFileManager::Inst; 514660 CLevel::s_iDebugInfoCollTris1; 514664 CGameSettings::Singleton; 514668 MpManager::Singleton; 51466c CLevel::s_iDebugInfoActiveMetaZones; 514674 CLevel::s_iDebugInfoActiveZones; 514678 VoxSoundManager::Singleton; 51467c g_bInterruptReceived_Pause; 514684 GS_FlashMainMenu::s_showIntro; 514690 MpManager::POSITION_SYNC_INTERVAL; 514694 QuickTapMinigame::Singleton; 514698 CBulletTime::Singleton; 51469c CLuaScriptManager::Singleton; 5146a0 CGameProgress::Singleton; 5146a4 CLevel::s_iDebugInfoCollTris0; 5146a8 g_ScreenH; 5146ac MpProfile::Singleton; 5146b0 g_sceneManager; 5146b4 CMinigameControls::Singleton; 5146bc TouchScreenMacOSX::Singleton; 5146c0 TrackingLog::Singleton; 5146c4 CEffectsManager::Singleton; 5146c8 g_ScreenW; 5146cc CLevel::s_iDebugInfoActiveEnemies; 5146d4 g_customResFactory; 5146d8 CLevel::s_bDebugInfo; 5146e0 GlobalEventManager::Singleton; 5146e4 CLevel::m_bNoSaveToDisk; 5146e8 std::basic_string<char, std::char_traits<char>, glitch::core::SAllocator<char, (glitch::memory::E_MEMORY_HINT)0> >::_Rep::_S_empty_rep_storage; 5146fc CLevel::s_bDebugEntities; 514704 FlashManager::s_loadingTexture; 514714 CLevel::s_bHideInterface; 514728 glitch::CIrrFactory::s_instance; 51473c glitch::collada::CColladaDatabase::DefaultFactory; 514740 GS_FlashMainMenu::s_showCredits; 514744 CAIController::Singleton; 514748 CLevel::s_bDebugCol; 51474c CGameCamera::FOV; 514750 CLevel::consts; 514754 CSpawnPointObject::startPointSet; 514758 CGameCamera::s_animObject; 51475c CZonesManager::Singleton; 514784 CLevel::m_instance; 5147c8 CLevel::s_bThirdPersonCamera; 5147d4 CGameCamera::DEFAULT_FOV; 5147e0 CGameCamera::ZNEAR; 514870 GyroscopeMacOSX::Singleton; 514874 GS_FlashMainMenu::s_showSplash; 51489c g_customColladaFactory; 5148a4 CLevel::s_bDebugTrigger; 5148c8 CParticleArray::s_particlesArray; 5148e4 CLevel::s_iDebugInfoCollTris3; 5148e8 CLevel::s_iDebugInfoCollTris2; 514908 CLuaScr
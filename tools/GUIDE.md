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
8. **Two values chosen by one condition** (two `cmov` after one `cmp`): one `if (type != 30) { a = 0x88; b = 0x89; } else { a = 0x31c; b = 0x54; }`, the usual values first, not two `? :`. (487c0: 93 % -> 99 %)

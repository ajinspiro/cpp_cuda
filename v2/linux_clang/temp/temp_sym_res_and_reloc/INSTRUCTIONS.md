Let's learn this with a tiny two-file program you can take apart.

Every `.o` file is compiled on its own, so it has **holes** wherever it refers to something it can't place yet. The linker does two jobs:

1. **Symbol resolution:** decide which definition each name refers to.
2. **Relocation:** lay out the sections, assign addresses, and fill the holes.

## A two-file experiment

```c
// main.c
extern int counter;
int add(int x);

int main(void) { return add(counter); }
```

```c
// lib.c
int counter = 41;
int add(int x) { return x + 1; }
```

The following assumes x86-64 Linux. `-fno-pic` and `-no-pie` keep the first example simple.

```bash
clang -O1 -fno-pic -c main.c lib.c
nm main.o lib.o
```

In `main.o` you'll see `U add`, `U counter` and `T main`. In `lib.o` you'll see `T add` and `D counter`. `U` means "I need this, someone else must define it."

## The holes

```bash
objdump -dr main.o
```

You should see roughly this:

```
0: 8b 3d 00 00 00 00   mov  0x0(%rip),%edi
        2: R_X86_64_PC32   counter-0x4
6: e9 00 00 00 00      jmp  b <main+0xb>
        7: R_X86_64_PLT32  add-0x4
```

(It's `jmp` rather than `call` because of tail-call optimization.)

The zeros are the holes. Each relocation entry says **where** to patch (offset 2 or 7), **how** (the type), **which symbol**, and an **addend** (-4). `readelf -r main.o` shows the raw table.

## Patching

```bash
clang -no-pie main.o lib.o -o app
objdump -d app
```

For both of these relocations, the linker here computes **S + A − P**:

- S is the symbol's final address.
- A is the addend.
- P is the address of the hole.

Say `main` lands at `0x401130` and `add` at `0x401140`. The `jmp` hole is at `0x401137`, so:

`0x401140 + (-4) - 0x401137 = 5`

The CPU measures the jump from the *next* instruction, `0x40113b`, and `0x40113b + 5 = 0x401140`. The -4 makes up for the gap between the start of the 4-byte hole and the next instruction. Check this against your own binary's addresses.

`PLT32` allows the linker to route through the PLT (a stub for dynamic calls), but since `add` is in the same executable, it jumps directly.

## Break it on purpose

- Link `main.o` alone to get **undefined reference**.
- Add `int counter = 5;` to `main.c` (replacing the `extern` line) to get **multiple definition**.
- Keep that, but put `__attribute__((weak))` on the definition in `lib.c`. The link now succeeds, because a strong definition beats a weak one.
- Restore the original files, run `ar rcs libx.a lib.o`, then try `clang -no-pie libx.a main.o`. With GNU ld this typically fails, because it scans left to right and nothing needed `add` yet when it passed the archive. `lld` is more forgiving.

**A link to yesterday:** a hidden symbol still shows as `T` in a `.o`, since other object files in the same link must be able to see it. It typically becomes `t` once linked into the `.so`.

A good next step is to recompile with `-fPIC`, build a shared library, and compare the relocations. That leads into the GOT, the PLT and the dynamic loader.

To build a solid, first-principles foundation for Praseed Pai’s session on static libraries, shared objects (`.so`), and dynamic loading—and to write about them with real clarity in your book or blog—these are the cornerstone topics you'll want under your belt:

### 1. The Compilation & Linking Pipeline

* **Translation Units & Stages:** Knowing the exact handoffs from preprocessing $\to$ compilation $\to$ assembly (`.o` object files) $\to$ linking (executables or libraries).
* **Symbol Resolution & Relocation:** How the linker matches undefined symbol references in one `.o` file to definitions in another, and how relocation entries patch final memory addresses.
* **Inspection Tools:** Getting comfortable with `nm`, `ldd`, `readelf`, and `objdump` (and `ar` for static archives) so you can literally see symbols, dynamic dependencies, and sections inside binaries instead of treating them as black boxes.

### 2. ELF Format & Process Memory Layout

* **ELF (Executable and Linkable Format):** The on-disk and in-memory structure of Linux binaries and `.so` files—especially key sections like `.text` (code), `.data`/`.bss` (globals), `.symtab`/`.dynsym` (symbol tables), and `.dynamic`.
* **Virtual Address Space:** How the OS kernel maps segments into a process, why code pages can be shared across processes while writable data stays private (copy-on-write), and where shared libraries live in memory.

### 3. Position-Independent Code (PIC) & Indirection

* **Why `-fPIC` matters:** Because a shared object can be loaded at different virtual addresses in different processes, its machine code can't hardcode absolute addresses.
* **GOT and PLT Mechanics:** How the Global Offset Table (GOT) and Procedure Linkage Table (PLT) work together to enable dynamic address resolution and lazy binding at runtime.

### 4. ABIs, Calling Conventions & Name Mangling

* **Application Binary Interface (ABI):** The binary-level contract governing register usage, stack alignment, struct padding, and parameter passing (on x86-64 Linux, the System V AMD64 ABI).
* **C++ Name Mangling & `extern "C"`:** C++ encodes function signatures (types, namespaces, classes) into symbol names to support overloading. Understanding this explains why runtime lookups with `dlsym` almost always require `extern "C"` wrappers to preserve clean, predictable symbol names.

### 5. Runtime Loader Mechanics & Dynamic Loading APIs

* **Load-Time vs. Runtime Linking:** How `ld-linux.so` locates libraries using `RPATH`/`RUNPATH`, `LD_LIBRARY_PATH`, and standard system paths (and `ldconfig` cache).
* **The `dlfcn.h` API:** The core lifecycle of on-the-fly loading—`dlopen()`, `dlsym()`, `dlerror()`, and `dlclose()`—including flags like `RTLD_LAZY` vs. `RTLD_NOW`, and casting `void*` symbol pointers safely.

### 6. POSIX Standards & Library Design

* **Source vs. Binary Portability:** Understanding what POSIX (IEEE Std 1003.1) guarantees at the source/C-API level versus what remains platform-specific (e.g., ELF `.so` on Linux vs. Mach-O `.dylib` on macOS vs. PE `.dll` on Windows).
* **API/ABI Versioning & Visibility:** Basics of `soname` conventions, semantic versioning for `.so` files, and hiding internal symbols so you only export your intended public surface.
# Building ContactLibConnection: a trace

For Sarath, as a reference. How I built a C++ RAII wrapper for a `sqlite3*` connection, with Claude reviewing and hinting. 27 December 2026.

## The goal

A small contact management app with two entities, a contact and a contact group (a contact belongs to only one group). The plan is a C++ RAII layer over the SQLite C API, domain logic on top, then a C boundary built as a shared object for Java. Errors are returned as result types, not thrown.

I already knew open, close, prepare, bind, step and finalize. Ownership was new to me.

## Background questions first

- `Classname obj(123);` creates the object itself. `new Classname(123)` returns a pointer that must be deleted.
- `std::unique_ptr` is the owning type; `std::make_unique` is a helper that creates one. Its destructor runs the object’s destructor.
- C# needs no `*` because a `class` is always a reference type.

## The ownership idea

Each resource has exactly one owner that releases it. Others may borrow it but must not outlive the owner.

| Resource | Acquire | Release |
| --- | --- | --- |
| `sqlite3*` | open | close |
| `sqlite3_stmt*` | prepare | finalize |
| transaction | BEGIN | COMMIT or ROLLBACK |

A constructor cannot return a result, so creation goes through a static `create()` returning `std::expected`.

## 1. First draft

A private constructor, `create()`, `Get()`, a destructor calling `sqlite3_close_v2`, and an `operator=` taking a pointer.

**Bug:** a successful `create()` returned a closed connection. The pointer `operator=` was also wrong: it deleted something the class did not own.

## 2. Seeing the bug

My `debug.sh` printed nothing because it only compiled and never ran the program. AddressSanitizer can also miss this bug, since the bad access happens inside the uninstrumented SQLite library.

**Why `return cnn;` copied:** the return type is `std::expected<...>`, so a new connection object has to be built from `cnn`. My destructor stopped the compiler from generating a move constructor, so the generated copy constructor was used. Both objects held the same pointer, and `cnn` closed it on the way out.

## 3. Move constructor

It takes the pointer and sets the source to `nullptr`. This fixed the bug and also disabled the implicit copy operations.

## 4. Move assignment

I asked how to release the handle already held, since `delete this` is not an option. The insight: keep the object, release only the resource.

1. Return early on self-assignment.
2. Close the current handle.
3. Take the other handle.
4. Null the source.
5. Return `*this` by reference.

## 5. Cleanup and configuration

- Marked both move operations `noexcept`.
- Put the release logic in one `close()` helper that warns on failure.
- Enabled `PRAGMA foreign_keys`.
- **Wrap first, then configure:** once the handle is inside `cnn`, every error path closes it automatically.
- Fell back to `sqlite3_errstr` when `errmsg` is null.
- Used early returns to flatten `create()`.

I chose my own application error codes over SQLite’s, and a hardcoded database path.

## 6. The `explicit` error

Adding `explicit` produced “no suitable user-defined conversion”. It belongs on the private `sqlite3*` constructor, not on the move constructor, which `return cnn;` needs implicitly.

## 7. Splitting into header and source

Claude generated the header, since I was tired. It forward-declares `sqlite3`, deletes copy operations and declares the rest.

The build then failed with `undefined reference`. My `.cpp` still defined its own class, so its in-class functions were implicitly inline and never emitted for `main.cpp`. The fix is to include the header and define each function as `ContactLibConnection::name`.

## Where it stands

- [ ] Finish the `.cpp` refactor and confirm it links
- [ ] Test move construction, move assignment and self-move under ASan
- [ ] Check `res` before using it
- [ ] Optional: named `enum class` error codes, `const` database path
- [ ] Next: the statement class, starting with how `step` reports row, done and error

## Takeaways

- Declaring a destructor changes which special members the compiler generates.
- A move is only a move if you empty the source.
- A clean sanitizer run does not prove the code is correct.
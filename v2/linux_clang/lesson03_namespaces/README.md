> https://en.cppreference.com/cpp/language/namespace
>
> im learning namespaces in cpp using this cppreference.com page. enter into a teaching loop to teach me this.

We'll work through the page in small steps. I explain one idea, you answer a question, and I adjust based on your answer before moving on.

**Roadmap**
1. Why namespaces exist, and `::`
2. Reopening namespaces and nesting
3. Using-declarations vs using-directives
4. Unnamed namespaces
5. Inline namespaces

**Lesson 1: the problem namespaces solve**

Suppose two libraries both define a function called `print()`. In one shared scope, their names clash. A namespace puts each one under its own "surname":

```cpp
#include <iostream>

namespace audio {
    void print() { std::cout << "audio\n"; }
}

namespace video {
    void print() { std::cout << "video\n"; }
}

int main() {
    audio::print();   // prints: audio
    video::print();   // prints: video
}
```

`::` is the **scope resolution operator**. Read `audio::print` as "the `print` that lives inside `audio`".

Anything declared outside every namespace belongs to the **global namespace**. You can refer to it explicitly with a leading `::`, as in `::print()`.

**Your turn.** What does this program print, and why?

```cpp
#include <iostream>

void hello() { std::cout << "global "; }

namespace app {
    void hello() { std::cout << "app "; }

    void run() {
        hello();
        ::hello();
    }
}

int main() {
    app::run();
    hello();
}
```

Make a guess before you compile it. A wrong guess is useful too, because it shows us what to look at next.

> "app global global "

**Correct: `app global global`.**

1. Inside `app::run()`, the plain `hello()` is looked up in `app` first. It finds `app::hello` and stops searching, so the global one is *hidden*.
2. `::hello()` skips straight to the global namespace.
3. In `main()`, which is outside `app`, the plain `hello()` can only see the global one.

**Lesson 2: reopening and nesting**

A namespace isn't sealed like a class. You can close it and open it again later, even in another file, and everything goes into the same namespace. This is how `std` can be spread across many headers.

```cpp
namespace shop {
    void open();        // declared here
}

namespace shop {        // same namespace, reopened
    void close() {}
}

void shop::open() {}    // defined outside, using shop::
```

Namespaces can also be nested. Since C++17, `namespace a::b { }` is shorthand for `namespace a { namespace b { } }`.

**Your turn.** Exactly one line below fails to compile. Which one, and why?

```cpp
namespace zoo {
    void feed();              // A
}

void zoo::feed() {}           // B

void zoo::clean() {}          // C

namespace zoo {
    void sleep() { feed(); }  // D
}
```

> C

**Right, it's C.** Writing `zoo::clean` from outside can only *define* or redeclare something `zoo` already has; it can't add a new member. `feed` was declared at A, so B is fine. To fix C, declare `void clean();` inside a `namespace zoo` block first.

D works because reopening `zoo` puts you back in the same scope, so `feed()` is visible.

**Lesson 3: using-declaration vs using-directive**

Typing `audio::` every time gets tiring, so there are two shortcuts:

```cpp
using audio::print;      // declaration: brings in ONE name
using namespace audio;   // directive: makes ALL names visible
```

The key difference is what happens on a clash. A **using-declaration** acts as if you declared that name *right here*, so it hides outer names. A **using-directive** declares nothing here. For unqualified lookup, it makes the names appear to live in the nearest namespace enclosing both, which here is the global one.

**Your turn.** What happens at lines X and Y? For each, give the output or say it's a compile error.

```cpp
#include <iostream>

namespace lib {
    int value = 1;
}

int value = 2;

void first() {
    using lib::value;
    std::cout << value;   // X
}

void second() {
    using namespace lib;
    std::cout << value;   // Y
}
```

> X 1
> Y error

**Both right.**

At X, `using lib::value;` puts the name `value` directly inside `first()`, so it hides the global `value`. At Y, the directive makes `lib::value` appear at global level, *alongside* `::value`. Neither wins, so the reference is ambiguous. Writing `lib::value` or `::value` fixes it.

Note that the error comes from *using* `value`, not from the `using namespace` line itself. That's why `using namespace std;` in a header is risky: clashes can surface much later, in someone else's code.

**Lesson 4: unnamed namespaces**

A namespace can have no name:

```cpp
namespace {
    int counter = 0;

    void tick() { ++counter; }
}

int main() {
    tick();   // no prefix needed
}
```

The compiler gives it a hidden unique name and adds a using-directive for it. So you can use its members directly in that file, but **other `.cpp` files can't reach them**. This is called *internal linkage*. It's the usual C++ way to keep helpers private to one file.

**Your turn.** You have two files, compiled and linked into one program:

```cpp
// a.cpp
namespace { int id = 1; }
int getA() { return id; }

// b.cpp
namespace { int id = 2; }
int getB() { return id; }

// main.cpp
#include <iostream>
int getA();
int getB();

int main() { std::cout << getA() << getB(); }
```

Does it link? If so, what does it print? And what would change if you removed both `namespace { }` wrappers, leaving just `int id = ...;`?

> i think this wouldnt compile let alone link. because getA is trying to access id which is inside a namespace.

**It does compile and link, and it prints `12`.** It's a reasonable worry, because in Lesson 1 you needed `audio::` to get inside a namespace.

An *unnamed* namespace is different. The compiler treats your code roughly like this:

```cpp
// a.cpp
namespace hidden_A { }
using namespace hidden_A;          // added for you
namespace hidden_A { int id = 1; }

int getA() { return id; }          // finds hidden_A::id
```

`getA` can see `id` because of that automatic using-directive. `b.cpp` gets its own `hidden_B::id`, so there are two separate variables that never clash.

Also note *where* `getA` and `getB` are: outside the wrapper. That makes them visible to `main.cpp`, while each `id` stays private to its file.

**Without the wrappers**, each file still compiles on its own, but **linking fails**. Both files now define the same global `::id`, which breaks the One Definition Rule, and you'll typically see a "multiple definition" or "duplicate symbol" error.

**Check your understanding.** Here is a single file:

```cpp
#include <iostream>

namespace tools {
    void use() { std::cout << secret; }   // P

    namespace {
        int secret = 7;
    }

    void again() { std::cout << secret; } // Q
}

int main() {
    std::cout << tools::secret;           // R
}
```

Which of P, Q and R compile? Think about *where* the hidden using-directive gets added, and from which point it takes effect.

> only Q compiles

**Half right: P fails and Q compiles, but R compiles too.**

- **P fails** because `secret` hasn't been declared yet at that point. C++ reads the file top to bottom.
- **Q compiles** because it comes after the unnamed namespace and its hidden using-directive.
- **R compiles** because the hidden directive sits inside `tools`. When you write `tools::secret`, the compiler looks in `tools`, finds no direct member called `secret`, and then follows the using-directives there.

So "unnamed" doesn't mean private to the enclosing namespace. It means **private to the file** (strictly, the translation unit). Anything later in the same file can reach it, including through `tools::`.

**One more on this before inline namespaces.** Both snippets below are in the same file:

```cpp
#include <iostream>

namespace tools {
    namespace {
        int secret = 7;
    }
    int secret = 100;
}

int main() {
    std::cout << tools::secret;   // S
}
```

What happens at S: `7`, `100`, or a compile error? Use the rule from R: when does qualified lookup bother following using-directives?

> compile error because the secret with value 7 and the secret with value 100 both lives in the same tools

**It actually compiles and prints `100`.**

The two variables aren't in quite the same place. The `7` is `tools::(hidden)::secret`, one level deeper, while the `100` is `tools::secret` itself. So declaring both is legal.

Qualified lookup of `tools::secret` works in order:

1. Look for `secret` declared **directly** in `tools` (and its inline namespaces).
2. Only if nothing is found, follow the using-directives.

Step 1 finds `100`, so the search stops. In R, step 1 found nothing, so step 2 found the `7`.

Your instinct does apply to **unqualified** lookup. If you wrote plain `secret` in a function inside `tools`, after both declarations, both would be found and you'd get an ambiguity error.

**Lesson 5: inline namespaces**

With `inline namespace`, members behave as if they belong to the parent too. The main use is library versioning:

```cpp
#include <iostream>

namespace lib {
    namespace v1 {
        void greet() { std::cout << "old "; }
    }
    inline namespace v2 {
        void greet() { std::cout << "new "; }
    }
}
```

Users who write `lib::greet()` get the current version, while anyone who needs the old one can still ask for it by name.

**Your turn.** What does this print?

```cpp
int main() {
    lib::greet();
    lib::v1::greet();
    lib::v2::greet();
}
```

And as a bonus, which **one word** would you move to make `lib::greet()` call the old version?

> inline from v2 namespace to v1 namespace

**Yes, moving `inline` to `v1` does it.** Then `lib::greet()` calls the old version, while `lib::v1::greet()` and `lib::v2::greet()` still work by name. Callers who wrote `lib::greet()` don't change their code at all, only recompile.

As written originally, the program prints `new old new`.

That completes the five lessons, so here's a **final challenge** that mixes them. What does this print?

```cpp
#include <iostream>

int x = 1;

namespace a {
    int x = 2;

    inline namespace b {
        int y = 3;
    }

    namespace {
        int z = 4;
    }
}

namespace a {
    void show() { std::cout << x << ::x << y << z; }
}

int main() {
    a::show();
    using a::x;
    std::cout << x << a::y << a::b::y;
}
```

Give the full output as one string, and if any part feels like a guess, say which. That tells us what to revisit.

> "21342133"

**Very close. The answer is `2134233`.** Your second part has four digits, `2133`, but that line only prints three things, so there's an extra `1`:

| Expression | Prints | Why |
|---|---|---|
| `x` | `2` | `using a::x;` puts `a::x` into `main`, hiding the global `x` |
| `a::y` | `3` | reached through the inline namespace `b` |
| `a::b::y` | `3` | the same variable, named in full |

The global `x` (the `1`) never appears in that line. It would only print if you wrote `::x`.

You've now covered the core of the page: `::`, reopening and nesting, both kinds of `using`, unnamed namespaces and inline namespaces. The points worth revisiting are:

- A directly declared member wins over one reached through a using-directive in **qualified** lookup.
- An unnamed namespace is visible **later in the same file**, but not from other files.

The page also covers **namespace aliases** (linked from it), **argument-dependent lookup** and `friend` declarations. ADL is the one I'd do next, because it explains why `std::cout << "hi"` works without writing `std::operator<<`. Here's a teaser:

```cpp
namespace geo {
    struct Point {};
    void draw(Point) {}
}

int main() {
    geo::Point p;
    draw(p);
}
```

No `geo::` on `draw` and no `using`. Do you think it compiles, and why?

> Compile error

**This one does compile**, and it's a surprising rule the first time you see it.

It's **argument-dependent lookup (ADL)**. When you call a function without any `::` qualification, the compiler also searches the namespaces of the **argument types**. `p` is a `geo::Point`, so it looks inside `geo` and finds `draw`.

So in `draw(p)`, the argument effectively brings its home namespace along.

This is what makes operators usable. In `std::cout << "hi"`, the `<<` for text is a function inside `std`. It's found because `std::cout` has a type from `std`. Without ADL you'd have to write `std::operator<<(std::cout, "hi")`.

**Your turn.** Which of these calls compile?

```cpp
namespace geo {
    struct Point {};
    void draw(Point) {}
    void reset(int) {}
}

int main() {
    geo::Point p;
    draw(p);        // 1
    reset(5);       // 2
    geo::reset(5);  // 3
}
```

Explain your choice for line 2 in particular. What namespace does an `int` bring with it?

> all will compile. 2 will compile because i think even if the argument was built in like int in this case, ADL will match

**Lines 1 and 3 compile, but line 2 doesn't.**

Built-in types like `int`, `double` and `char` have **no associated namespace**, not even the global one. So for `reset(5)`, ADL has nowhere extra to look. Ordinary lookup searches `main` and then the global namespace, finds no `reset`, and you get an error.

Line 3 works because you named the namespace yourself. Line 1 works because `Point` belongs to `geo`.

The rule to remember is that **ADL follows the argument's type, not the function's name**. The compiler doesn't hunt through every namespace for a matching `reset`.

**Try it once more.** Which of A, B and C compile?

```cpp
namespace geo {
    struct Point {};
    enum Color { red };

    void paint(Color) {}
    void scale(int) {}
    void move(Point, int) {}
}

int main() {
    geo::Point p;

    paint(geo::red);   // A
    move(p, 10);       // B
    scale(geo::red);   // C
}
```

Hints: an `enum` is a user-defined type, and for B, ask whether **one** argument from `geo` is enough. For C, check both steps: is the function *found*, and can the argument be *converted*?

> A is error   
> B will work   
> C is error   

**B is right, but A and C compile too**, so all three work.

- **A compiles.** `geo::red` has type `geo::Color`, which was declared in `geo`. ADL applies to enums as well as structs and classes, so `paint` is found.
- **B compiles.** One argument from `geo` is enough. The `int` adds nothing, but `p` brings in `geo`.
- **C compiles.** First, the argument's type is `geo::Color`, so ADL finds `geo::scale`. Then `Color` is a plain (unscoped) `enum`, so it converts implicitly to `int`.

So think of a call like this in two separate steps:

1. **Lookup:** which functions with this name can be found? The argument's *type* decides where ADL searches.
2. **Matching:** can the arguments be converted to the parameters?

In `reset(5)`, step 1 failed. In `scale(geo::red)`, both steps succeed.

**One change to test this.** Suppose the enum becomes a scoped one:

```cpp
namespace geo {
    enum class Color { red };

    void paint(Color) {}
    void scale(int) {}
}

int main() {
    paint(geo::Color::red);   // D
    scale(geo::Color::red);   // E
}
```

Which compiles? For each one that fails, say whether step 1 or step 2 is the problem.
`Classname obj(123);` is correct C++. `Classname obj = new Classname(123);` is Java/C# syntax and normally won't compile in C++.

```cpp
Classname* obj = new Classname(123);
obj->doSomething();
delete obj;   // no garbage collector
```

```cpp
#include <memory>
auto obj = std::make_unique<Classname>(123); // helper function for creating a std::unique_ptr
obj->doSomething();
// freed automatically
```

In C# the type itself decides whether a variable holds a reference or a value. A class is always a reference type, so object of that class holds a reference to a heap object.

```csharp
Classname obj = new Classname(123);  // obj holds a reference to a heap object
Classname other = obj;               // copies the reference, not the object
```
This is roughly what `Classname*` does in C++, with the pointer hidden.

C++ lets you choose at each point of use, so the syntax has to say which you mean:

```cpp
Classname a(123);                    // the object itself
Classname b = a;                     // copies the object
Classname* p = new Classname(123);   // pointer to a heap object
Classname* q = p;                    // copies the pointer
```
In C#, you make that choice when you define the type:

```csharp
class  PointRef { public int X; }   // assignment copies the reference
struct PointVal { public int X; }   // assignment copies the value
```

For deterministic cleanup of files, sockets and so on, implement `IDisposable` and use `using`.
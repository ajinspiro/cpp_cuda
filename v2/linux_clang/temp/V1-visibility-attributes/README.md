# Visibility attributes of symbols in a binary file in linux

```c
// harishree-lib.c
#include <stdio.h>

// __attribute__((visibility("default")))
void print_harishree() { printf("Harishree ganapathaye namah\n"); }
```

```c
// harishree-main.c
void print_harishree();

int main() {
  print_harishree();
  return 0;
}
```

To show T (Text i.e, global code),

```bash
$ clang harishree-main.c harishree-lib.c -o harishree
$ nm harishree
```

To show t (Text i.e, static code),
```bash
$ clang -shared -fPIC -fvisibility=hidden harishree-lib.c -o libharishree
$ nm libharishree
```

```bash
$ clang harishree-main.c ./libharishree -o harishree # link fail (print_harishree is hidden symbol)
```

To make it work, uncomment the commented line in `harishree-lib.c` to explicitly set the symbol's visibility to default.
```c
// harishree-lib.c
#include <stdio.h>

__attribute__((visibility("default")))
void print_harishree() { printf("Harishree ganapathaye namah\n"); }
```
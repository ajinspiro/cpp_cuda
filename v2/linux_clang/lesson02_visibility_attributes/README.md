$ clang++ -shared -fPIC alldefaultlib.cpp -o liballdefault.so
$ clang++ main_symbolleak.cpp ./liballdefault.so -o main_symbolleak

$ clang++ -shared -fPIC -fvisibility=hidden -fvisibility-inlines-hidden  alldefaultlib.cpp -o libinternalhidden.so
$ clang++ main_symbolleak.cpp ./libinternalhidden.so -o main_symbolleak # this will error out because internal symbol is now hidden
/usr/bin/x86_64-linux-gnu-ld.bfd: /tmp/main_symbolleak-58d512.o: in function `main':
main_symbolleak.cpp:(.text+0x121): undefined reference to `mylib_internal(int, int)'
clang++: error: linker command failed with exit code 1 (use -v to see invocation)

$ clang++ main_symbolleakfixed.cpp ./libinternalhidden.so -o main_symbolleakfixed

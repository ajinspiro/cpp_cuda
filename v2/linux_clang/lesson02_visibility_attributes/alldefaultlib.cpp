int mylib_internal(int a, int b) { return a + b; }

__attribute__((visibility("default"))) int mylib_visible_addfn(int a, int b) {
  return mylib_internal(a, b);
}

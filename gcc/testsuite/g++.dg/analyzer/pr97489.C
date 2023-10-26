struct X {
  virtual ~X() {}
  virtual void key_function();
};

void X::key_function() {}

// On aarch64 Darwin the deleting destructor returns this (darwinpcs D.16, as
// GCC does for ARM EABI), which -Wanalyzer-use-after-free reports as a return
// of a deleted pointer (PR127569).
// { dg-excess-errors "return of deleted pointer from D0" { target aarch64*-*-darwin* } }

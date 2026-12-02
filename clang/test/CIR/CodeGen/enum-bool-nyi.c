// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -std=c23 -fclangir -emit-cir -DPREFIX %s -verify -o /dev/null
// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -std=c23 -fclangir -emit-cir %s -verify -o /dev/null

// Atomic decrement of a bool-like value is not lowered yet: it must report an
// NYI diagnostic instead of building an atomic operation whose operand
// constraint excludes !cir.bool. The proper lowering is tracked in
// https://github.com/llvm/llvm-project/issues/247673.

enum E : bool { Zero, One };

#ifdef PREFIX
void pre(_Atomic(enum E) *p) { --*p; } // expected-error {{atomic decrement of a bool-like value}}
#else
void post(_Atomic(_Bool) *p) { (*p)--; } // expected-error {{atomic decrement of a bool-like value}}
#endif

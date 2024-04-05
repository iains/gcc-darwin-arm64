/* { dg-do run { target *-*-darwin* } } */
/* { dg-options "-std=gnu++17 -O2" } */

/* darwinpcs D.16: the C1 and C2 constructors, and the D1 and D2 destructors,
   return 'this'.
   darwinpcs D.17a: an array cookie is two size_t words, the element size
   followed by the number of elements.
   darwinpcs D.17b: the cookie is as large as the alignment of the element type
   when that is more than 16, with the two words at the start of it.  */

#define NOIPA __attribute__ ((noipa))

typedef __SIZE_TYPE__ size_t;

/* Overwrites the return register.  */
extern "C" NOIPA long clobber (void) { return 0x1234; }

struct A
{
  A ();
  ~A ();
  int x;
};

NOIPA A::A () { x = 42; clobber (); }
NOIPA A::~A () { clobber (); }

extern "C" {
void *A_C1 (void *) __asm__ ("__ZN1AC1Ev");
void *A_C2 (void *) __asm__ ("__ZN1AC2Ev");
void *A_D1 (void *) __asm__ ("__ZN1AD1Ev");
void *A_D2 (void *) __asm__ ("__ZN1AD2Ev");
}

alignas (64) static char buffer[512];
static size_t allocated;
static void *freed;

struct B
{
  ~B ();
  char c[3];
  static NOIPA void *operator new[] (size_t n) { allocated = n; return buffer; }
  static NOIPA void operator delete[] (void *p) { freed = p; }
};

struct alignas (16) C
{
  ~C ();
  char c[16];
  static NOIPA void *operator new[] (size_t n) { allocated = n; return buffer; }
  static NOIPA void operator delete[] (void *p) { freed = p; }
};

struct alignas (64) D
{
  ~D ();
  char c[64];
  static NOIPA void *operator new[] (size_t n) { allocated = n; return buffer; }
  static NOIPA void operator delete[] (void *p) { freed = p; }
};

static int destroyed;
NOIPA B::~B () { destroyed++; }
NOIPA C::~C () { destroyed++; }
NOIPA D::~D () { destroyed++; }

template <typename T> NOIPA T *make (size_t n) { return new T[n]; }
template <typename T> NOIPA void destroy (T *p) { delete[] p; }

template <typename T> void
check_cookie (size_t n)
{
  destroyed = 0;
  freed = nullptr;
  T *p = make<T> (n);
  size_t *cookie = (size_t *) buffer;
  size_t cookie_size = alignof (T) > 16 ? alignof (T) : 16;
  if ((char *) p != buffer + cookie_size
      || allocated != cookie_size + n * sizeof (T)
      || cookie[0] != sizeof (T)
      || cookie[1] != n)
    __builtin_abort ();
  destroy (p);
  if (freed != buffer || destroyed != (int) n)
    __builtin_abort ();
}

int
main ()
{
  alignas (A) char a[sizeof (A)];
  if (A_C1 (a) != a || A_D1 (a) != a || A_C2 (a) != a || A_D2 (a) != a)
    __builtin_abort ();

  check_cookie<B> (5);
  check_cookie<C> (3);
  check_cookie<D> (4);
  return 0;
}

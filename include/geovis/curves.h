#ifndef __Curves
#define __Curves

#include "smart.h"
#include "dib.h"
namespace curves {
  smart<TDib> gradiente2(smart<TDib> original,bool op);
  smart<TDib> Gradient(smart<TDib> original);
}
#endif

/* Geometric Algebra G+(3,0,1) */

#include "alg_defs.h"

namespace alg_defs02 {
  const int basis_elements[dim_of_algebra]= {0,1,2,12};
  const int basis_mult[dim_of_algebra][dim_of_algebra]= {
    {0,1,2,3},
    {1,0,3,2},
    {2,3,0,1},
    {3,2,1,0}
  };
  const int basis_mult_sign[dim_of_algebra][dim_of_algebra]= {
    {1,-1,-1,-1},
    {1, 1, 1,-1},
    {1,-1, 1, 1},
    {1, 1,-1, 1}
  };
}

namespace alg_defs301 {
  const int basis_elements[dim_of_algebra]=
    {0,23,31,12,41,42,43,1234};
  const int basis_mult[dim_of_algebra][dim_of_algebra]= {
    {0,1,2,3,4,5,6,7},
    {1,0,3,2,7,6,5,4},
    {2,3,0,1,6,7,4,5},
    {3,2,1,0,5,4,7,6},
    {4,7,6,5,0,3,2,1},
    {5,6,7,4,3,0,1,2},
    {6,5,4,7,2,1,0,3},
    {7,4,5,6,1,2,3,0}
  };
  const int basis_mult_sign[dim_of_algebra][dim_of_algebra]= {
    {1,-1,-1,-1, 0, 0, 0,0},
    {1, 1,-1, 1, 0, 0, 0,0},
    {1, 1, 1,-1, 0, 0, 0,0},
    {1,-1, 1, 1, 0, 0, 0,0},
    {1, 1,-1, 1, 1,-1, 1,1},
    {1, 1, 1,-1, 1, 1,-1,1},
    {1,-1, 1, 1,-1, 1, 1,1},
    {1,-1,-1,-1,-1,-1,-1,1}
  };
}


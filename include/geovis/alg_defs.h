#ifndef __alg_defs
#define __alg_defs

namespace alg_defs02 {
  const int dim_of_algebra= 4;
  const int alg_sig= 0;
  const int p_basis= 0;
  const int q_basis= 2;
  const int r_basis= 0;
  extern const int basis_elements[dim_of_algebra];
  extern const int basis_mult[dim_of_algebra][dim_of_algebra];
  extern const int basis_mult_sign[dim_of_algebra][dim_of_algebra];
}

namespace alg_defs301 {
  const int dim_of_algebra= 8;
  const int alg_sig= 0;
  const int p_basis= 3;
  const int q_basis= 0;
  const int r_basis= 1;
  extern const int basis_elements[dim_of_algebra];
  extern const int basis_mult[dim_of_algebra][dim_of_algebra];
  extern const int basis_mult_sign[dim_of_algebra][dim_of_algebra];
}

#endif



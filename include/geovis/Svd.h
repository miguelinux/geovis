#ifndef SVD_H
#define SVD_H

#include "TMatrix.h"

// Given matrix a[m][n], m >= n, Decomposes a = u w v'. a is overwritten to hold u
// Care must be taken to ensure that the dimenions of the matrices are:
// u[m][n], w[n][n] and v[n][n]
// NOTE, the singular values are returned in the first column, rather than in the main diagonal
// of W.
void SVDcmp(Matrix<double> &a, Matrix<double> &w, Matrix<double> &v);

/******************************* SVDbksb ****************************
* Given A[m][n], b[m], solves A x = b in the svd form U W V'x = b   *
* so x = V U'b/W                                                    *
* No input quantities are destroyed, so sequential calling is OK    *
********************************************************************/
void SVDbksb(Matrix<double> u, Matrix<double> w, Matrix<double> v, Matrix<double> b, Matrix<double> &x);

// Returns the singular vector corresponding to the smallest singular value of A
Matrix<double> &MatrixSolveSVDZero(Matrix<double> A);
void MatrixSolveSVD(Matrix<double> A, Matrix<double> b, Matrix<double> &x);

#endif

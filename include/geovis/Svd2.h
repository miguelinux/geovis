#ifndef SVD2
#define SVD2

#include "TMatrix.h"
#include "LinAlgIntf.h"

// Calculates the SVD of A[m][n]. Matrices must be:
// A[m][n], U[m][n], D[n][n], V[n][n]
void SVD(Matrix<double> &A, Matrix<double> &U, Matrix<double> &D, Matrix<double> &V);

// Calculates the SVD of A[m][n]. Matrices must be:
// A[m][n], U[m][n], D[n][1], V[n][n]
void SVDcmp(Matrix<double> &A, Matrix<double> &U, Matrix<double> &D, Matrix<double> &V);

// Finds the null vector of A
Matrix<double> MatrixSolveSVDZero(Matrix<double> A);
//Matrix<double> &MatrixSolveSVDZero(Matrix<double> A);

// Finds the smallest right singular values of A
// Returns in v1 the smallest SV and in v2 the next value
// if A is a m x n matrix, then v1 and v2 must be n x 1 vectors
void SmallestRightSV(Matrix<double> A, Matrix<double> &v1, Matrix<double> &v2);

// Finds the right singular values of A which are smaller than or equal to threshold
// Returns in v1 the smallest SV and in v2 the next value. If only one singular value is lower than threshold
// then the second singular value is meaningless and should not be taken into account
int SmallerThanRightSV(Matrix<double> A, Matrix<double> &v1, Matrix<double> &v2, double threshold);

#endif


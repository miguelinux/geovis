#ifndef LINALGINTF_H
#define LINALGINTF_H

/*
namespace Common {
#include "TMatrix.h"
};
*/


// Calculates the SVD of A[m][n]. Matrices must be:
// A[m][n], U[m][n], D[n][n], V[n][n]
void Svd(int rows, int cols, double **A, double **U, double **D, double **V);

// Calculates the SVD of A[m][n]. Matrices must be:
// A[m][n], U[m][n], D[n][1], V[n][n]
void Svdcmp(int rows, int cols, double **A, double **U, double **D, double **V);

#endif


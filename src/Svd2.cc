#include "Svd2.h"

// Calculates the SVD of A[m][n]. Matrices must be:
// A[m][n], U[m][n], D[n][n], V[n][n]
void SVD(Matrix<double> &A, Matrix<double> &U, Matrix<double> &D, Matrix<double> &V) {
  Svd(A.getNumOfRows(), A.getNumOfCols(), A.data, U.data, D.data, V.data);
}

// Calculates the SVD of A[m][n]. Matrices must be:
// A[m][n], U[m][n], D[n][1], V[n][n]
void SVDcmp(Matrix<double> &A, Matrix<double> &U, Matrix<double> &D, Matrix<double> &V) {
  Svdcmp(A.getNumOfRows(), A.getNumOfCols(), A.data, U.data, D.data, V.data);
}

// Finds the null vector of A
Matrix<double> MatrixSolveSVDZero(Matrix<double> A) {
//Matrix<double> &MatrixSolveSVDZero(Matrix<double> A) {
  int m = A.getNumOfRows(), n = A.getNumOfCols();
  Matrix<double> x(n,1);
//  Matrix<double> *x = new Matrix<double>(n,1);
  Matrix<double> U(m,n), D(n,1), V(n,n);
  SVDcmp(A, U, D, V);

  int minpos = 0;
  double min = D[0][0];
  for(int i = 1; i < n; i++)
    if(D[i][0] < min) {
      min = D[i][0];
      minpos = i;
	}

  x = V.extract(0, minpos, n, 1);	
//  *x = V.extract(0, minpos, n, 1);	
  return x;
//  return *x;
}

// Finds the smallest right singular values of A
// Returns in v1 the smallest SV and in v2 the next value
void SmallestRightSV(Matrix<double> A, Matrix<double> &v1, Matrix<double> &v2) {
  int m = A.getNumOfRows(), n = A.getNumOfCols();
  Matrix<double> U(m,n), D(n,1), V(n,n);
  SVDcmp(A, U, D, V);

  // Find the smallest right SV
  //cerr << "(SmallestRightSV) D:\n" << D << endl;
  int minpos = 0;
  double min = D[0][0];
  for(int i = 1; i < n; i++)
    if(D[i][0] < min) {
      min = D[i][0];
      minpos = i;
	}
  //cerr << "(SmallestRightSV) minpos: " << minpos << endl;
  v1 = V.extract(0, minpos, n, 1);	
  //cerr << "First Small Singular Value: " << min << endl;
  
  int minpos2 = 0, startidx = 1;
  min = D[0][0];
  if (minpos == 0) { min = D[1][0]; startidx = 2; }
  for(int i = startidx; i < n; i++)
    if (i != minpos && D[i][0] < min) {
      min = D[i][0];
      minpos2 = i;
	}
  //cerr << "(SmallestRightSV) minpos2: " << minpos2 << endl;
  v2 = V.extract(0, minpos2, n, 1);	
  //cerr << "Second Small Singular Value: " << min << endl;
}

// Finds the right singular values of A which are smaller than or equal to threshold
// Returns in v1 the smallest SV and in v2 the next value. If only one singular value is lower than threshold
// then the second singular value is meaningless and should not be taken into account
int SmallerThanRightSV(Matrix<double> A, Matrix<double> &v1, Matrix<double> &v2, double threshold) {
  int m = A.getNumOfRows(), n = A.getNumOfCols();
  Matrix<double> U(m,n), D(n,1), V(n,n);
  SVDcmp(A, U, D, V);

  // Find the smallest right SV
  //cerr << "(SmallestRightSV) D:\n" << D << endl;
  int minpos = 0;
  double min = D[0][0];
  for(int i = 1; i < n; i++)
    if(D[i][0] < min) {
      min = D[i][0];
      minpos = i;
	}
  if (min > threshold) return 0;  
  v1 = V.extract(0, minpos, n, 1);  
  
  int minpos2 = 0, startidx = 1;
  min = D[0][0];
  if (minpos == 0) { min = D[1][0]; startidx = 2; }
  for(int i = startidx; i < n; i++)
    if (i != minpos && D[i][0] < min) {
      min = D[i][0];
      minpos2 = i;
	}
  //cerr << "(SmallestRightSV) minpos2: " << minpos2 << endl;
  v2 = V.extract(0, minpos2, n, 1);
  if (min > threshold) return 1; else return 2;
}

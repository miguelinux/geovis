#ifndef MESCHACHINTF
#define MESCHACHINTF

namespace Meschach {
  extern "C" {
    #include "rtrack_pub/MeschachIntfC.h"
  }
};

#include "TMatrix.h"

namespace MeschachIntf {
  // Ur must have rows x rows space
  // Vr must have cols x cols space
  // Dr must have rows x cols size
  void SVD(Matrix<double> &M, Matrix<double> &Ur, Matrix<double> &Dr, Matrix<double> &Vr);
  void QRF(Matrix<double> &M, Matrix<double> &Qr, Matrix<double> &Rr);
  double Max(Matrix<double> &V, int *index);
  double Min(Matrix<double> &V, int *index);
  void MatrixSolveSVD(Matrix<double> A, Matrix<double> b, Matrix<double> &x);
  Matrix<double> MatrixSolveSVDZero(Matrix<double> A);
  Matrix<double> MeschachIntf::MatrixSolveSVDZero(Matrix<double> A, int Pos);
 };

#endif

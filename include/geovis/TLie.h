#ifndef LIE_H
#define LIE_H
//#include <iostream.h>
//#include <stdlib.h>
//#include <stdio.h>
#include <math.h>
#include "TMatrix.h"
#include "MeschachIntf.h"

#undef  ROUNDOFF_ERROR 
#define ROUNDOFF_ERROR 0.0000000000000001
//This File is for working with Lie Groups SE(3) and GA(2)

namespace GA2 {
  void InitGA2();
  Matrix<double> Bracket(Matrix<double> A, Matrix<double> B);
  Matrix<double> GatherCoefs(Matrix<double> Ai);
  Matrix<double> ExtractCoefs(Matrix<double> A);
  Matrix<double> Integrate(Matrix<double> Bi, Matrix<double> Ci);
  Matrix<double> Estimate(Matrix<double> points, Matrix<double> pointst);
//  Matrix<double> Estimate2(Matrix<double> points, Matrix<double> pointst);
}; // End of nameespace GA2

namespace SE3 {
  void InitSE3();
  Matrix<double> Bracket(Matrix<double> A, Matrix<double> B);
  Matrix<double> GatherCoefs(Matrix<double> Ai);
  Matrix<double> ExtractCoefs(Matrix<double> A);
  Matrix<double> Integrate(Matrix<double> Bi, Matrix<double> Ci);
  Matrix<double> Estimate(Matrix<double> points, Matrix<double> pointst);
//  Matrix<double> Estimate2(Matrix<double> points, Matrix<double> pointst);
}; //End of namespace SE3

#endif

#ifndef LIE_H
#define LIE_H
//#include <iostream.h>
//#include <stdlib.h>
//#include <stdio.h>
#include <math.h>
#include "TMatrix.h"
#include "MeschachIntf.h"

//This File is for working with Lie Groups SE(3) and GA(2)

namespace GA2 {
  Matrix<double> G[6];
  Matrix<double> G1(3,3), G2(3,3), G3(3,3), G4(3,3), G5(3,3), G6(3,3);
  typedef Matrix<double> (*PtrMatrix)(Matrix<double> p);

  void InitGA2() { 
    //The Lie Derivatives for GA(2) group and its transformations
    G1[0][0] = 0; G1[0][1] = 0; G1[0][2] = 1;  //  M1 = [ 1  0  a ]  //  x translation
    G1[1][0] = 0; G1[1][1] = 0; G1[1][2] = 0;  //       [ 0  1  0 ]  //
    G1[2][0] = 0; G1[2][1] = 0; G1[2][2] = 0;  //       [ 0  0  1 ]  //

    G2[0][0] = 0; G2[0][1] = 0; G2[0][2] = 0;  //  M2 = [ 1  0  0 ]  //  y translation
    G2[1][0] = 0; G2[1][1] = 0; G2[1][2] = 1;  //       [ 0  1  a ]  //
    G2[2][0] = 0; G2[2][1] = 0; G2[2][2] = 0;  //       [ 0  0  1 ]  //

    G3[0][0] = 0; G3[0][1] = -1; G3[0][2] = 0;  //  M3 = [ cos a  -sin a  0 ]  //  rotation about the origin
    G3[1][0] = 1; G3[1][1] = 0;  G3[1][2] = 0;  //       [ sin a  cos a   0 ]  //
    G3[2][0] = 0; G3[2][1] = 0;  G3[2][2] = 0;  //       [ 0        0     1 ]  //

    G4[0][0] = 1; G4[0][1] = 0; G4[0][2] = 0;  //  M4 = [ e^a  0   0 ]  //  dilation about the origin
    G4[1][0] = 0; G4[1][1] = 1; G4[1][2] = 0;  //       [ 0   e^a  0 ]  //
    G4[2][0] = 0; G4[2][1] = 0; G4[2][2] = 0;  //       [ 0    0   1 ]  //

    G5[0][0] = 1; G5[0][1] = 0;  G5[0][2] = 0;  //  M5 = [ e^a   0    0 ]  //  shear (squash y, strech x)
    G5[1][0] = 0; G5[1][1] = -1; G5[1][2] = 0;  //       [ 0    e^-a  0 ]  //
    G5[2][0] = 0; G5[2][1] = 0;  G5[2][2] = 0;  //       [ 0     0    1 ]  //

    G6[0][0] = 0; G6[0][1] = 1; G6[0][2] = 0;  //  M6 = [ cosh a  sinh a  0 ]  //  shear at 45 degrees to M5
    G6[1][0] = 1; G6[1][1] = 0; G6[1][2] = 0;  //       [ sinh a  cosh a  0 ]  //
    G6[2][0] = 0; G6[2][1] = 0; G6[2][2] = 0;  //       [ 0          0    1 ]  //
     
    G[0] = G1;  G[1] = G2; G[2] = G3; G[3] = G4; G[4] = G5; G[5] = G6;
  }

  
  //The Lie algebra generators
  //L1[0][0] = 1; L2[0][0] = 0; L3[0][0] = -y; L4[0][0] = x; L5[0][0] = x;  L6[0][0] = y;
  //L1[1][0] = 0; L2[1][0] = 1; L3[1][0] = x;  L4[1][0] = y; L5[1][0] = -y; L6[1][0] = x;   
  Matrix<double> L1(Matrix<double> p) {
    Matrix<double> result(2,1);
    double w = 1.0;
    if (p.getNumOfRows() >= 3 ) w = p[2][0];
    result[0][0] = 1 / w; // 1/w
    result[1][0] = 0 / w; // 0/w
    return result;
  }
  Matrix<double> L2(Matrix<double> p) {
    Matrix<double> result(2,1);
    double w = 1.0;
    if (p.getNumOfRows() >= 3 ) w = p[2][0];
    result[0][0] = 0 / w; // 0/w
    result[1][0] = 1 / w; // 1/w
    return result;
  }
  Matrix<double> L3(Matrix<double> p) {
    Matrix<double> result(2,1);
    double w = 1.0;
    if (p.getNumOfRows() >= 3 ) w = p[2][0];
    result[0][0] = -p[1][0] / w; // -y/w
    result[1][0] = p[0][0] / w; // x/w
    return result;
  }
  Matrix<double> L4(Matrix<double> p) {
    Matrix<double> result(2,1);
    double w = 1.0;
    if (p.getNumOfRows() >= 3 ) w = p[2][0];
    result[0][0] = p[0][0] / w; // x/w
    result[1][0] = p[1][0] / w; // y/w
    return result;
  }
  Matrix<double> L5(Matrix<double> p) {
    Matrix<double> result(2,1);
    double w = 1.0;
    if (p.getNumOfRows() >= 3 ) w = p[2][0];
    result[0][0] = p[0][0] / w; // x/w
    result[1][0] = -p[1][0] / w; // -y/w
    return result;
  }
  Matrix<double> L6(Matrix<double> p) {
    Matrix<double> result(2,1);
    double w = 1.0;
    if (p.getNumOfRows() >= 3 ) w = p[2][0];
    result[0][0] = p[1][0] / w; // y/w
    result[1][0] = p[0][0] / w; // x/w
    return result;
  }
  
  PtrMatrix LieGen[] = {L1, L2, L3, L4, L5, L6};

  Matrix<double> Bracket(Matrix<double> A, Matrix<double> B) {
    Matrix<double> result = A*B - B*A;
    return result;
  }

  Matrix<double> GatherCoefs(Matrix<double> Ai) {
    Matrix<double> A(3,3);
    if( G[0].getNumOfCols() == 0 ) InitGA2();
    for( register int i = 0; i < 6; i++)
      A = A + (Ai[i][0] * G[i]);
    return A;
  }
  
  Matrix<double> ExtractCoefs(Matrix<double> A) {
    //This function estimates the coeficents for the affine movement
    Matrix<double> Ai(6,1);
    Ai[0][0] = A[0][2]; //tx
    Ai[1][0] = A[1][2]; //ty
    Ai[2][0] = (A[1][0] - A[0][1])/2.0f;
    Ai[3][0] = (A[0][0] + A[1][1])/2.0f;
    Ai[4][0] = Ai[3][0] - A[1][1];
    Ai[5][0] = A[0][1] + Ai[2][0];
    return Ai;
  }

  Matrix<double> Integrate(Matrix<double> Bi, Matrix<double> Ci) {
    //This function integrates the affine movement
    //It can be done in two ways. e^(Sum(AiGi)) = e^(Sum(BiGi))e^(Sum(CiGi)), so if we want the coeficientes Ai takes
    // log(e^(Sum(AiGi))) = Sum(AiGi) and estimate the coeficients.
    //Or Ab=(Sum(AiGi)) doing so to obtain Bb and Cb. Ab = Bb + Cb + 1/2[Bb,Cb] + 1/12[Bb-Cb,[Bb.Cb]].
    //The problem with the former is the accuracy in the log function.
    //The problem with the latter is in th accuracy of the Taylor series expasion.
    //I prefer use the latter, in experiments it's more accurate.
    
    InitGA2();
    Matrix<double> Bb(3,3), Cb(3,3);
    Bb.setZero(); Cb.setZero();
    for (register int i = 0; i < 6; i++) {
      Bb = Bb + (Bi[i][0] * G[i]);
      Cb = Cb + (Ci[i][0] * G[i]);
    }
    Matrix<double> Diferenc = Bb - Cb;
    Matrix<double> Brackt = Bracket(Bb,Cb);
    Matrix<double> Ab = Bb + Cb + ( 0.5 * Bracket(Bb,Cb)) + (1.0/12.0 * Bracket(Diferenc, Brackt));
/*    Matrix<double> Eb = exp(Bb), Ec = exp(Cb);
    Matrix<double> Ea = Eb * Ec;
    //Matrix<double> Ab = log(Ea);
    double val = (Ea - exp(Ab)).norm();
    cerr << "norm(exp(log(a)) - a): " << val << endl;*/
    /*if (val > 0.001f) {
      //The logarithm isn't accurate enough, use the Taylor Series expansion.
      cerr << "norm(exp(log(a)) - a): " << val << "...Too High" << endl;
      cerr << "Using the Taylor Series Expansion" << endl;
      Matrix<double> Diferenc = Bb - Cb;
      Matrix<double> Brackt = Bracket(Bb,Cb);
      Ab = Bb + Cb + ( 0.5 * Bracket(Bb,Cb)) + (1.0/12.0 * Bracket(Diferenc, Brackt));
    }
    */
    Matrix<double> Ai = ExtractCoefs(Ab);
    return Ai;
  }

  Matrix<double> Estimate(Matrix<double> points, Matrix<double> pointst) {
    //This function estimates the affine movement from the normals with Least Squares. But it seems to estimate the matrix transformation
    //not the matrix in the exponential
    
    //First compute the normals and distances
    int numPoints =  points.getNumOfCols(); //get the number of points
    for (register int i = 0; i < numPoints; i++) { //normalize points
      points[0][i] /= points[2][i];
      points[1][i] /= points[2][i];
      points[2][i] = 1.0f;
      pointst[0][i] /= pointst[2][i];
      pointst[1][i] /= pointst[2][i];
      pointst[2][i] = 1.0f;
    }
    Matrix<double> normals(2,numPoints), normalshat(2,numPoints), d(1,numPoints); 
    normals = pointst.extract(0,0,2,numPoints) - points.extract(0,0,2,numPoints);
    double di;
    int mov = 0;
    for (register int i = 0; i < numPoints; i++) { //normalize normals
      di = sqrt((normals[0][i] * normals[0][i]) + (normals[1][i] * normals[1][i]));
      if (di > ROUNDOFF_ERROR) {
        normals[0][i] /= di; normalshat[1][i] = normals[0][i];
        normals[1][i] /= di; normalshat[0][i] = -normals[1][i];
        mov = 1;
      }
      d[0][i] = di;
    }
    
    if (mov == 0) return Matrix<double>(6,1);//There is no movement returns 0
    
    
    //Stack the coeficents to compute the LS with SVD. AX = B
    Matrix<double> A(2*numPoints,6), X(6,1), B(2*numPoints,1);
    Matrix<double> normal(2,1), normalhat(2,1), point3(3,1);
    
    for (register int i = 0; i < numPoints; i++) {
      normal = normals.extract(0,i,2,1);
      normalhat = normalshat.extract(0,i,2,1);
      point3 = points.extract(0,i,3,1);
      for( register int j = 0; j < 6; j++) {
        A[i*2][j] = normal.dot((*LieGen[j])(point3));
        A[i*2+1][j] = normalhat.dot((*LieGen[j])(point3));
      }
      B[i*2][0] = d[0][i];
      B[i*2+1][0] = 0;
    }
    
    //Now compute the vector solution (the coeficientes)
    MeschachIntf::MatrixSolveSVD(A,B,X);
    return X;

  }
  
/*  Matrix<double> Estimate2(Matrix<double> points, Matrix<double> pointst) {
    //This function estimates the affine movement from the normals with Least Squares.
    // But it seems to estimate the matrix transformation not the matrix in the exponential
    //Does the same that estimate, but using a diferent formula. That for Drummond & Cipolla 
    
    //First compute the normals and distances
    int numPoints =  points.getNumOfCols(); //get the number of points
    for (register int i = 0; i < numPoints; i++) { //normalize points
      points[0][i] /= points[2][i];
      points[1][i] /= points[2][i];
      points[2][i] = 1.0f;
      pointst[0][i] /= pointst[2][i];
      pointst[1][i] /= pointst[2][i];
      pointst[2][i] = 1.0f;
    }
    Matrix<double> normals(2,numPoints), d(1,numPoints); 
    normals = pointst.extract(0,0,2,numPoints) - points.extract(0,0,2,numPoints);
    double di;
    for (register int i = 0; i < numPoints; i++) { //normalize normals
      di = sqrt((normals[0][i] * normals[0][i]) + (normals[1][i] * normals[1][i]));
      normals[0][i] /= di; 
      normals[1][i] /= di; 
      d[0][i] = di;
    }
    
    //Stack the coeficents to compute the LS with SVD. AX = B
    Matrix<double> A(6,6), X(6,1), B(6,1);
    Matrix<double> normal(2,1), point3(3,1);
    
    for (register int i = 0; i < 6; i++) {
      for( register int k = 0; k < numPoints; k++) {
        normal = normals.extract(0,i,2,1);
        point3 = points.extract(0,i,3,1);
        A[i][0] += normal.dot((*LieGen[i])(point3)) * normal.dot((*LieGen[0])(point3));
        B[i][0] += d[0][i] * normal.dot((*LieGen[i])(point3));
      }
      for( register int j = 1; j < 6; j++)
        for( register int k = 0; k < numPoints; k++) {
          normal = normals.extract(0,i,2,1);
          point3 = points.extract(0,i,3,1);
          A[i][j] += normal.dot((*LieGen[i])(point3)) * normal.dot((*LieGen[j])(point3));
        }
    }
    
    //Now compute the vector solution (the coeficientes)
    MatrixSolveSVD(A,B,X);
    return X;

  }
*/

}; // End of nameespace GA2

namespace SE3 {
  Matrix<double> G[6];
  Matrix<double> G1(4,4), G2(4,4), G3(4,4), G4(4,4), G5(4,4), G6(4,4);
  typedef Matrix<double> (*PtrMatrix)(Matrix<double> p);

  void InitSE3() { 
    //The Lie Derivatives for SE(3) group and its transformations
    G1[0][0] = 0; G1[0][1] = 0; G1[0][2] = 0; G1[0][3] = 1; //  M1 = [ 1  0  0  a ]  //  x translation
    G1[1][0] = 0; G1[1][1] = 0; G1[1][2] = 0; G1[1][3] = 0; //       [ 0  1  0  0 ]  //
    G1[2][0] = 0; G1[2][1] = 0; G1[2][2] = 0; G1[2][3] = 0; //       [ 0  0  1  0 ]  //
    G1[3][0] = 0; G1[3][1] = 0; G1[3][2] = 0; G1[3][3] = 0; //       [ 0  0  0  1 ]  //

    G2[0][0] = 0; G2[0][1] = 0; G2[0][2] = 0; G2[0][3] = 0; //  M2 = [ 1  0  0  0 ]  //  y translation
    G2[1][0] = 0; G2[1][1] = 0; G2[1][2] = 0; G2[1][3] = 1; //       [ 0  1  0  a ]  //
    G2[2][0] = 0; G2[2][1] = 0; G2[2][2] = 0; G2[2][3] = 0; //       [ 0  0  1  0 ]  //
    G2[3][0] = 0; G2[3][1] = 0; G2[3][2] = 0; G2[3][3] = 0; //       [ 0  0  0  1 ]  //

    G3[0][0] = 0; G3[0][1] = 0; G3[0][2] = 0; G3[0][3] = 0; //  M3 = [ 1  0  0  0 ]  //  z translation
    G3[1][0] = 0; G3[1][1] = 0; G3[1][2] = 0; G3[1][3] = 0; //       [ 0  1  0  0 ]  //
    G3[2][0] = 0; G3[2][1] = 0; G3[2][2] = 0; G3[2][3] = 1; //       [ 0  0  1  a ]  //
    G3[3][0] = 0; G3[3][1] = 0; G3[3][2] = 0; G3[3][3] = 0; //       [ 0  0  0  1 ]  //

    G4[0][0] = 0; G4[0][1] = 0; G4[0][2] = 0;  G4[0][3] = 0; //  M4 = [ 1    0      0     0 ]  //  rotation about the x axis
    G4[1][0] = 0; G4[1][1] = 0; G4[1][2] = -1; G4[1][1] = 0; //       [ 0  cos a  -sin a  0 ]  //
    G4[2][0] = 0; G4[2][1] = 1; G4[2][2] = 0;  G4[2][3] = 0; //       [ 0  sin a  cos a   0 ]  //
    G4[3][0] = 0; G4[3][1] = 0; G4[3][2] = 0;  G4[3][3] = 0; //       [ 0    0      0     1 ]  //

    G5[0][0] = 0;  G5[0][1] = 0; G5[0][2] = 1; G5[0][3] = 0; //  M5 = [ cos a   0  sin a  0 ]  //  rotation about the y axis
    G5[1][0] = 0;  G5[1][1] = 0; G5[1][2] = 0; G5[1][3] = 0; //       [ 0       1    0    0 ]  //
    G5[2][0] = -1; G5[2][1] = 0; G5[2][2] = 0; G5[2][3] = 0; //       [ -sin a  0    1    0 ]  //
    G5[3][0] = 0;  G5[3][1] = 0; G5[3][2] = 0; G5[3][3] = 0; //       [ 0       0    0    1 ]  //

    G6[0][0] = 0; G6[0][1] = -1; G6[0][2] = 0; G6[0][3] = 0; //  M6 = [ cos a  -sin a  0  0 ]  //  rotation about the z axis
    G6[1][0] = 1; G6[1][1] = 0;  G6[1][2] = 0; G6[1][3] = 0; //       [ sin a  cos a   0  0 ]  //
    G6[2][0] = 0; G6[2][1] = 0;  G6[2][2] = 0; G6[2][3] = 0; //       [ 0        0     1  0 ]  //
    G6[3][0] = 0; G6[3][1] = 0;  G6[3][2] = 0; G6[3][3] = 0; //       [ 0        0     0  1 ]  //

    G[0] = G1;  G[1] = G2; G[2] = G3; G[3] = G4; G[4] = G5; G[5] = G6;
  }

  
  //The Lie algebra generators
  //L1[0][0] = 1; L2[0][0] = 0; L3[0][0] = 0; L4[0][0] = 0;  L5[0][0] = z;  L6[0][0] = -y;
  //L1[1][0] = 0; L2[1][0] = 1; L3[1][0] = 0; L4[1][0] = -z; L5[1][0] = 0;  L6[1][0] = x;   
  //L1[1][0] = 0; L2[1][0] = 0; L3[1][0] = 1; L4[1][0] = y;  L5[1][0] = -x; L6[1][0] = 0;   
  Matrix<double> L1(Matrix<double> p) {
    Matrix<double> result(3,1);
    double w = 1.0;
    if (p.getNumOfRows() >= 4 ) w = p[3][0];
    result[0][0] = 1 / w;
    result[1][0] = 0; // 0/w = 0;
    result[2][0] = 0; // 0/w = 0;
    return result;
  }
  Matrix<double> L2(Matrix<double> p) {
    Matrix<double> result(3,1);
    double w = 1.0;
    if (p.getNumOfRows() >= 4 ) w = p[3][0];
    result[0][0] = 0; // 0/w = 0;
    result[1][0] = 1 / w;
    result[2][0] = 0; // 0/w = 0;
    return result;
  }
  Matrix<double> L3(Matrix<double> p) {
    Matrix<double> result(3,1);
    double w = 1.0;
    if (p.getNumOfRows() >= 4 ) w = p[3][0];
    result[0][0] = 0; // 0/w = 0;
    result[1][0] = 0; // 0/w = 0;
    result[2][0] = 1 / w;
    return result;
  }
  Matrix<double> L4(Matrix<double> p) {
    Matrix<double> result(3,1);
    double w = 1.0;
    if (p.getNumOfRows() >= 4 ) w = p[3][0];
    result[0][0] = 0; // 0/w = 0;
    result[1][0] = -p[2][0] / w; // -Z
    result[2][0] = p[1][0] / w;  // Y
    return result;
  }
  Matrix<double> L5(Matrix<double> p) {
    Matrix<double> result(3,1);
    double w = 1.0;
    if (p.getNumOfRows() >= 4 ) w = p[3][0];
    result[0][0] = p[2][0] / w; // Z
    result[1][0] = 0; // 0/w = 0;
    result[2][0] = -p[0][0] / w; // -X
    return result;
  }
  Matrix<double> L6(Matrix<double> p) {
    Matrix<double> result(3,1);
    double w = 1.0;
    if (p.getNumOfRows() >= 4 ) w = p[3][0];
    result[0][0] = -p[1][0] / w; // -Y
    result[1][0] = p[0][0] / w; // X
    result[2][0] = 0; // 0/w = 0;
    return result;
  }

  PtrMatrix LieGen[] = {L1, L2, L3, L4, L5, L6};

  Matrix<double> Bracket(Matrix<double> A, Matrix<double> B) {
    Matrix<double> result = A*B - B*A;
    return result;
  }

  Matrix<double> GatherCoefs(Matrix<double> Ai) {
    Matrix<double> A(4,4);
    if( G[0].getNumOfCols() == 0 ) InitSE3();
    for( register int i = 0; i < 6; i++)
      A = A + (Ai[i][0] * G[i]);
    return A;
  }
  
  Matrix<double> ExtractCoefs(Matrix<double> A) {
    //This function estimates the coeficents for the rigid movement
    Matrix<double> Ai(6,1);
    Ai[0][0] = A[0][3]; //tx
    Ai[1][0] = A[1][3]; //ty
    Ai[2][0] = A[2][3]; //tz
    Ai[3][0] = A[2][1]; //Rx
    Ai[4][0] = A[0][2]; //Ry
    Ai[5][0] = A[1][0]; //Rz
    return Ai;
  }

  Matrix<double> Integrate(Matrix<double> Bi, Matrix<double> Ci) {
    //This function integrates the affine movement
    //It can be done in two ways. e^(Sum(AiGi)) = e^(Sum(BiGi))e^(Sum(CiGi)), so if we want the coeficientes Ai takes
    // log(e^(Sum(AiGi))) = Sum(AiGi) and estimate the coeficients.
    //Or Ab=(Sum(AiGi)) doing so to obtain Bb and Cb. Ab = Bb + Cb + 1/2[Bb,Cb] + 1/12[Bb-Cb,[Bb.Cb]].
    //The problem with the former is the accuracy in the log function.
    //The problem with the latter is in th accuracy of the Taylor series expasion.
    //I prefer use the latter, in experiments it's more accurate.
    
    InitSE3();
    Matrix<double> Bb(4,4), Cb(4,4);
    Bb.setZero(); Cb.setZero();
    for (register int i = 0; i < 6; i++) {
      Bb = Bb + (Bi[i][0] * G[i]);
      Cb = Cb + (Ci[i][0] * G[i]);
    }
    Matrix<double> Diferenc = Bb - Cb;
    Matrix<double> Bb2 = Bb*Bb, Cb2 = Cb*Cb, BCb = Bb*Cb, CBb = Cb*Bb;
    Matrix<double> Brackt = Bracket(Bb,Cb);
    Matrix<double> Ab = Bb + Cb + ( 0.5 * Bracket(Bb,Cb)) + (1.0/12.0 * Bracket(Diferenc, Brackt));
    Matrix<double> Ab1 = Bb + Cb + ( 0.5 * Bracket(Bb,Cb)) + (1.0/12.0 * Bracket(Diferenc, Brackt)) + 
            (1.0/24.0 * (2.0*(Bb2*CBb - BCb*Bb2 + CBb*Cb2 - Cb2*BCb) + 3.0*(Bb2*Cb2 - Cb2*Bb2) + 9.0*(CBb*BCb + BCb*CBb - CBb*CBb - BCb*BCb)));
/*    Matrix<double> Eb = exp(Bb), Ec = exp(Cb);
    Matrix<double> Ea = Eb * Ec;
    //Matrix<double> Ab = log(Ea);
    double val = (Ea - exp(Ab)).norm();
    cerr << "norm(exp(log(a)) - a): " << val << endl;*/
//    double val2 = (Ea - exp(Ab1)).norm();
//    cerr << "norm(exp(log(a)) - a): " << val2 << endl;
    /*if (val > 0.001f) {
      //The logarithm isn't accurate enough, use the Taylor Series expansion.
      cerr << "norm(exp(log(a)) - a): " << val << "...Too High" << endl;
      cerr << "Using the Taylor Series Expansion" << endl;
      Matrix<double> Diferenc = Bb - Cb;
      Matrix<double> Brackt = Bracket(Bb,Cb);
      Ab = Bb + Cb + ( 0.5 * Bracket(Bb,Cb)) + (1.0/12.0 * Bracket(Diferenc, Brackt));
    }
    */
    Matrix<double> Ai = ExtractCoefs(Ab);
    return Ai;
  }

  Matrix<double> Estimate(Matrix<double> points, Matrix<double> pointst) {
    //This function estimates the affine movement from the normals with Least Squares. But it seems to estimate the matrix transformation
    //not the matrix in the exponential
    
    //First compute the normals and distances
    int numPoints =  points.getNumOfCols(); //get the number of points
    for (register int i = 0; i < numPoints; i++) { //normalize points
      points[0][i] /= points[3][i];
      points[1][i] /= points[3][i];
      points[2][i] /= points[3][i];
      points[3][i] = 1.0f;
      pointst[0][i] /= pointst[3][i];
      pointst[1][i] /= pointst[3][i];
      pointst[2][i] /= pointst[3][i];
      pointst[3][i] = 1.0f;
    }
    Matrix<double> normals(3,numPoints), normalshat(3,numPoints), d(1,numPoints); 
    normals = pointst.extract(0,0,3,numPoints) - points.extract(0,0,3,numPoints);
    double di;
    for (register int i = 0; i < numPoints; i++) { //normalize normals
      di = sqrt((normals[0][i] * normals[0][i]) + (normals[1][i] * normals[1][i]));
      normals[0][i] /= di; normalshat[1][i] = normals[0][i];
      normals[1][i] /= di; normalshat[0][i] = -normals[1][i];
      normals[2][i] /= di; normalshat[2][i] = 0;
      d[0][i] = di;
    }
    
    //Stack the coeficents to compute the LS with SVD. AX = B
    Matrix<double> A(2*numPoints,6), X(6,1), B(2*numPoints,1);
    Matrix<double> normal(3,1), normalhat(3,1), point3(4,1);
    
    for (register int i = 0; i < numPoints; i++) {
      normal = normals.extract(0,i,3,1);
      normalhat = normalshat.extract(0,i,3,1);
      point3 = points.extract(0,i,4,1);
      for( register int j = 0; j < 6; j++) {
        A[i*2][j] = normal.dot((*LieGen[j])(point3));
        A[i*2+1][j] = normalhat.dot((*LieGen[j])(point3));
      }
      B[i*2][0] = d[0][i];
      B[i*2+1][0] = 0;
    }
    
    //Now compute the vector solution (the coeficientes)
    MeschachIntf::MatrixSolveSVD(A,B,X);
    return X;

  }
  
/*  Matrix<double> Estimate2(Matrix<double> points, Matrix<double> pointst) {
    //This function estimates the affine movement from the normals with Least Squares.
    // But it seems to estimate the matrix transformation not the matrix in the exponential
    //Does the same that estimate, but using a diferent formula. That for Drummond & Cipolla 
    
    //First compute the normals and distances
    int numPoints =  points.getNumOfCols(); //get the number of points
    for (register int i = 0; i < numPoints; i++) { //normalize points
      points[0][i] /= points[3][i];
      points[1][i] /= points[3][i];
      points[2][i] /= points[3][i];
      points[3][i] = 1.0f;
      pointst[0][i] /= pointst[3][i];
      pointst[1][i] /= pointst[3][i];
      pointst[2][i] /= pointst[3][i];
      pointst[3][i] = 1.0f;
    }
    Matrix<double> normals(3,numPoints), d(1,numPoints); 
    normals = pointst.extract(0,0,3,numPoints) - points.extract(0,0,3,numPoints);
    double di;
    for (register int i = 0; i < numPoints; i++) { //normalize normals
      di = sqrt((normals[0][i] * normals[0][i]) + (normals[1][i] * normals[1][i]));
      normals[0][i] /= di; 
      normals[1][i] /= di; 
      normals[2][i] /= di; 
      d[0][i] = di;
    }
    
    //Stack the coeficents to compute the LS with SVD. AX = B
    Matrix<double> A(6,6), X(6,1), B(6,1);
    Matrix<double> normal(3,1), point3(4,1);
    
    for (register int i = 0; i < 6; i++) {
      for( register int k = 0; k < numPoints; k++) {
        normal = normals.extract(0,i,3,1);
        point3 = points.extract(0,i,4,1);
        A[i][0] += normal.dot((*LieGen[i])(point3)) * normal.dot((*LieGen[0])(point3));
        B[i][0] += d[0][i] * normal.dot((*LieGen[i])(point3));
      }
      for( register int j = 1; j < 6; j++)
        for( register int k = 0; k < numPoints; k++) {
          normal = normals.extract(0,i,3,1);
          point3 = points.extract(0,i,4,1);
          A[i][j] += normal.dot((*LieGen[i])(point3)) * normal.dot((*LieGen[j])(point3));
        }
    }
    
    //Now compute the vector solution (the coeficientes)
    MatrixSolveSVD(A,B,X);
    return X;

  }
*/


}; //End of namespace SE3

#endif

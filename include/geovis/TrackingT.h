#ifndef TRACKINGT_H
#define TRAKINGT_H

#include "dib.h"
#include "TMatrix.h"
#include "smart.h"
#include "MeschachIntf.h"

//Matrix<double> LearnMatrix(Matrix<double> RegionRef, Matrix<double> mu0, Matrix<double> pert, int nPert, smart<TDib> *Images0);
Matrix<double> LearnMatrix(Matrix<double> RegionRef, Matrix<double> mu0, Matrix<double> pert, int nPert, smart<TDib> Image0);
//Matrix<double> &LearnMatrix(Matrix<double> RegionRef, Matrix<double> mu0, Matrix<double> pert, int nPert, smart<TDib> Image0);

Matrix<double> TrackRegion(Matrix<double> Ah, Matrix<double> RegionRef, Matrix<double> mup, Matrix<double> mu0, smart<TDib> Image_i, smart<TDib>Image0);
//Matrix<double> &TrackRegion(Matrix<double> Ah, Matrix<double> RegionRef, Matrix<double> mup, Matrix<double> mu0, smart<TDib> Image_i, smart<TDib>Image0);

double interp_I(double x, double y, smart<TDib> Image0);

Matrix<double> H2mu( Matrix<double> H, int nParams = 8);

Matrix<double> mu2H(Matrix<double> mu, int nParams = 8);
//Matrix<double> &mu2H(Matrix<double> mu);

Matrix<double> params2H(Matrix<double> mu);
//Matrix<double> &params2H(Matrix<double> mu);

Matrix<double> GenPoints(Matrix<double> &mu0, int x1, int y1, int x2, int y2, int steps);
//Matrix<double> &GenPoints(Matrix<double> &mu0, int x1, int y1, int x2, int y2, int steps);

//This is for working with Lie Algebras
Matrix<double> LearnMatrixLie(Matrix<double> RegionRef, Matrix<double> alpha0, Matrix<double> pert, int nPert, smart<TDib> Image0);
Matrix<double> LearnMatrixLieCentroid(Matrix<double> RegionRef, Matrix<double> alpha0, Matrix<double> pert, int nPert, smart<TDib> Image0);
Matrix<double> LearnMatrixLieperCent(Matrix<double> RegionRef, Matrix<double> alpha0, int nPert, smart<TDib> Image0);
Matrix<double> TrackRegionLie(Matrix<double> Ah, Matrix<double> RegionRef, Matrix<double> alphap, Matrix<double> alpha0, smart<TDib> Image_i, smart<TDib>Image0);
Matrix<double> TrackRegionLie(Matrix<double> Ah, Matrix<double> RegionRefp, Matrix<double> RegionRef, Matrix<double> alphap, Matrix<double> alpha0, smart<TDib> Image_i, smart<TDib>Image0);
Matrix<double> TrackRegionLieCentroid(Matrix<double> Ah, Matrix<double> RegionRef, Matrix<double> Region0, Matrix<double> mup, Matrix<double> mu0, smart<TDib> Image_i, smart<TDib>Image0);
Matrix<double> H2alpha( Matrix<double> H);
Matrix<double> alpha2H(Matrix<double> alpha);
Matrix<double> GenPointsLie(Matrix<double> &alpha0, int x1, int y1, int x2, int y2, int steps);

#endif

#ifndef TRACKING3D_H
#define TRAKING3D_H

#include "TMatrix.h"

//This is for working with Lie Algebras
Matrix<double> LearnA3D(Matrix<double> RegionRef, Matrix<double> alpha0, Matrix<double> pert, int nPert, Matrix<double> Camera);
Matrix<double> TrackRegionA3D(Matrix<double> Ah, Matrix<double> RegionRef, Matrix<double> mup, Matrix<double> mu0, Matrix<double> Camera);

Matrix<double> LearnJ3D(double d, double t); //this work only if the parameters are known
//Matrix<double> LearnJ3D(Matrix<double> se3, Matrix<double> ga2); //this work when the parameters are unknown
Matrix<double> TrackRegionJ3D(Matrix<double> Ah, Matrix<double> RegionRef, Matrix<double> alphap, Matrix<double> alpha0, Matrix<double> Camera);

Matrix<double> LearnMatrixLie3D(Matrix<double> RegionRef, Matrix<double> alpha0, Matrix<double> pert, int nPert, Matrix<double> Camera, Matrix<double> FixParams);
Matrix<double> TrackRegionLie3D(Matrix<double> Ah, Matrix<double> RegionRef, Matrix<double> alphap, Matrix<double> alpha0, Matrix<double> Camera);
Matrix<double> LearnMatrixLie3DPoints(Matrix<double> Dalpha2, Matrix<double> Dalpha3);
Matrix<double> TrackRegionLie3DPoints(Matrix<double> Ah, Matrix<double> RegionRef, Matrix<double> alphap, Matrix<double> alpha0);
Matrix<double> H3alpha( Matrix<double> H);
Matrix<double> alpha3H(Matrix<double> alpha);
//Matrix<double> GenPointsLie3D(Matrix<double> &alpha0, int x1, int y1, int x2, int y2, int steps);

//Does not need Lie Algebras.
Matrix<double> H3mu( Matrix<double> H);
Matrix<double> mu3H(Matrix<double> mu);

#endif

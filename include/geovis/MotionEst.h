#ifndef MOTIONEST_H
#define MOTIONEST_H

#include "G410.h"
#include "point3d.h"
#include "TMatrix.h"

// This matrix below is just for debugging purposes
extern Matrix<Tcomp> LastEDBCMatrix;

void EstimateHomography2D(Point3D *firstPoints, Point3D *lastPoints, int numPoints, Matrix<double> &H);

void RigidMotion(Point3D *firstPoints, Point3D *lastPoints, int numPoints, Matrix<double> &H);
void EstimateHomography(Point3D *firstPoints, Point3D *lastPoints, int numPoints, Matrix<double> &H);
void ApplyMotion(Point3D *firstPoints, Point3D *lastPoints, int numPoints, Matrix<double> H);
void EstimateRotTrans(clifford *points, clifford *pointsp, int numPoints, Matrix<Tcomp> &R, Matrix<Tcomp> &T);
void EstimateHomography(clifford *firstPoints, clifford *lastPoints, int numPoints, Matrix<Tcomp> &H);
void ApplyMotion(clifford *firstPoints, clifford *lastPoints, int numPoints, Matrix<Tcomp> R, Matrix<Tcomp> T);

// Builds a measurement matrix for Daniliidis-Bayro algorithm
Matrix<Tcomp> BuildMeasurementMatrix(Matrix<Tcomp> &la, Matrix<Tcomp> &lb);
//Matrix<Tcomp> &BuildMeasurementMatrix(Matrix<Tcomp> &la, Matrix<Tcomp> &lb);
// Estimates a motor using line observations with the Daniliidis-Bayro algorithm
clifford EstimateMotor(clifford *firstLines, clifford *lastLines, int numLines);
clifford EstimateMotor(clifford *firstLines, clifford *lastLines, int numLines, double threshold);
clifford EstimateMotor2(clifford *firstLines, clifford *lastLines, int numLines);

// Faugeras and Zhang's method
Matrix<Tcomp> MakeAi(Matrix<Tcomp> la, Matrix<Tcomp> lb);
//Matrix<Tcomp> &MakeAi(Matrix<Tcomp> la, Matrix<Tcomp> lb);
clifford AnalyticalEstimateRotor(clifford *firstLines, clifford *lastLines, int nLines);
clifford AnalyticalEstimatePureTrans(clifford *firstLines, clifford *lastLines, int nLines);
clifford AnalyticalEstimateMotor(clifford *firstLines, clifford *lastLines, int nLines);

#endif

#ifndef MATCHPTS_H
#define MATCHPTS_H

#include <string>

#include "TMatrix.h"
#include "point3d.h"
#include "G410.h"

#include "MeschachIntf.h"

Matrix<double> MatchPoints(Matrix<double> &IniPts, Matrix<double> &FinPts, char *method, bool displ);
Point3D* MatchPoints(Point3D *IniPts, Point3D *FinPts, int numPoints,char *method, bool displ);
clifford* MatchPoints(clifford *IniPts, clifford *FinPts, int numPoints, char *method, bool displ);

//The next functions are almost the same as the first 3, except because in this functions
//the FINAL values of 'c_tps', 'd_tps' and 'm' are accesible to user and you can specify
//if "m" matrix should be calculated or not (I hope I've expressed it clear)
//c_m_flag indicates if m should be computed (c_m_flag=1) or not (c_m_flag=0)
Matrix<double> MatchPoints(Matrix<double> &IniPts, Matrix<double> &FinPts, char *method, bool displ, Matrix<double> &affine, Matrix<double> &nonaffine, bool c_m_flag, Matrix<double> &corresp);
Point3D* MatchPoints(Point3D *IniPts, Point3D *FinPts, int numPoints,char *method, bool displ, Matrix<double> &affine, Matrix<double> &nonaffine, bool c_m_flag, Matrix<double> &corresp);
clifford* MatchPoints(clifford *IniPts, clifford *FinPts, int numPoints, char *method, bool displ, Matrix<double> &affine, Matrix<double> &nonaffine, bool c_m_flag, Matrix<double> &corresp);

//added on may 21th 2004
Matrix<clifford> MatchPoints(Matrix<clifford> &SpheresI, Matrix<clifford> &SpheresF, char *method, bool displ, Matrix<double> &affine, Matrix<double> &nonaffine, bool c_m_flag, Matrix<double> &corresp);

//Main function of RPM/ICP algorithms; fix initial parameters and calls functions which do the heavy work
void cMix(Matrix<double> &IniPts, Matrix<double> &FinPts, int frac, double T_init, double T_finalfac, bool displ, char *method, Matrix<double> &c, Matrix<double> &d, Matrix<double> &TransformedPoints, bool c_m_flag, Matrix<double> &corresp);


/***************************************************/
/*  THIS SECTION IS FOR TPS-RPM SPECIFIC FUNCTIONS */
/***************************************************/

//Estimates the fuzzy matrix of correspondences named "m"
Matrix<double> cMixCalcM(Matrix<double> &VX, Matrix<double> &Y, double T, char *method, Matrix<double> m_outliers_row, Matrix<double> m_outliers_col, int it_total, double k_sigma);
// Calculates the transformation of initial points
void cMixCalcTransformation(double lamda1, double lamda2, double sigma, Matrix<double> &X, Matrix<double> &VY, Matrix<double> &Z, Matrix<double> &c_tps, Matrix<double> &d_tps);
//Warp the points
Matrix<double> cMixWarpPts(Matrix<double> &X, Matrix<double> &Z, Matrix<double> &c_tps, Matrix<double> &d_tps, Matrix<double> &w, double sigma);

// Normalize accross rows and columns considering outliers
void cMixNormalizeM(Matrix<double> &m, Matrix<double> &m_outlier_row, Matrix<double> &m_outlier_col);

// Implementation using "thin plate spline"
void ctps_gen(Matrix<double> &X, Matrix<double> &Y, double lamda1, double lamda2, Matrix<double> &c_tps, Matrix<double> &d_tps);
Matrix<double> ctps_gen_k(Matrix<double> &x, Matrix<double> &z);
void ctps_gen_qr(Matrix<double> &A, Matrix<double> &Q1, Matrix<double> &Q2, Matrix<double> &R);
void ctps_gen_cd_regularized(double lamda1, double lamda2, Matrix<double> &Q1, Matrix<double> &Q2, Matrix<double> &R, Matrix<double> &K, Matrix<double> &Y, Matrix<double> &c_tps, Matrix<double> &d_tps);
Matrix<double> ctps_warp_pts(Matrix<double> &X, Matrix<double> &Z, Matrix<double> &c_tps, Matrix<double> &d_tps);


/***********************************************/
/*  THIS SECTION IS FOR ICP SPECIFIC FUNCTIONS */
/***********************************************/
Matrix<double> cMixCalcMICP(Matrix<double> &VX, Matrix<double> &Y, double k_sigma, double &dist_threshold);
Matrix<int> cICP_findneighbours(Matrix<double> &X, Matrix<double> &T, Matrix<double> &distances);


#endif




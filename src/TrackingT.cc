/*  %H una isometrtia
  %H0 = [  cos(rx) -sen(rx) tx			% Parametros de la homografia
  %   	 sen(rx) cos(rx)  ty 		   %	muref=[rx tx ty];
  %   	 0        0        1  ];

  % matriz de la homografia (afina) solo rx, tx, ty .. rs, lx, ly
  %H0 = [  A      t	           		% Parametros de la homografia              % D = [ lx   0
  %   	 0      1  ];                   %	muref=[rx tx ty rs lx ly];            %       0    ly ];
  % A = R(rx)R(-rs)DR(rs) -------> A = UDV' = (UV')(VDV') = (R(rx)) (R(-rs)DR(rs))
 
  % matriz de la homografia 
  %H0 = [  A      t	           		% Parametros de la homografia              % D = [ lx   0
  %   	 v      1  ];                   %	muref=[rx tx ty rs lx ly v1 v2];      %       0    ly ];
*/

#include <math.h>
#include <stdio.h>
#include "TrackingT.h"
#include "MeschachIntf.h"
#include "TLie.h"

Matrix<double> LearnMatrix(Matrix<double> RegionRef, Matrix<double> mu0, Matrix<double> pert, int nPert, smart<TDib> Image0) {
  /* vector de perturbaciones, aplica las perturbaciones pero con sentido en cada parametro
  % rx +/- 5 grados % tx +/- 2 pixeles % ty +/- 2 pixeles % rs +/- 2 grados
  % lx +/- 1 pixeles % ly +/- 1 pixeles % v1 +/- 0.0001 ? % v2 +/- 0.0001 ?
  */
    
  int nParams = pert.getNumOfRows();
  
  double fvalue;
  Matrix<double> Dmu(nParams, nPert);
  for(register int i = 0; i < nParams; i++)
    for(register int j = 0; j < nPert; j++){
      fvalue = (rand() / (double)(RAND_MAX+1.0f));
      Dmu[i][j] = (fvalue-0.5f) * pert[i][0];
    }
  
  int nPoints = RegionRef.getNumOfCols();
  Matrix<double> Di(nPoints,0);
  Matrix<double> Region0(3,nPoints);
  Matrix<double> I0(nPoints,1);
  Region0 = mu2H(mu0) * RegionRef;
  for(register int i = 0; i < nPoints; i++) {
    for(register int j = 0; j < 3; j++)
      Region0[j][i] /= Region0[2][i];
    I0[i][0] = interp_I(Region0[0][i], Region0[1][i], Image0);
  }
  
  for(register int i = 0; i < nPert; i++){
    Matrix<double> dmu((Dmu.extract(0,i,nParams,1)).T());
    Matrix<double> mu0p(mu0 + dmu);
    Matrix<double> Region0p(mu2H(mu0p) * RegionRef);
    for(register int k = 0; k < nPoints; k++)
      for(register int j = 0; j < 3; j++)
        Region0p[j][k] /= Region0p[2][k];

    Matrix<double> di(nPoints,1);
    for(register int j = 0; j < nPoints; j++){
      double I0p = interp_I(Region0p[0][j], Region0p[1][j], Image0);
      di[j][0] = I0[j][0] - I0p;
    }

    Di.insertCol(i,di);
  }

  // Calculate the SVD of Di = UDV'    
  Matrix<double> D(nPoints,nPert), V(nPert,nPert);
  std::cerr << "Calculating SVD" << std::endl;    
  Matrix<double> U(nPoints,nPoints);
  MeschachIntf::SVD(Di, U, D, V);
  Matrix<double> Ah(Dmu * V * D.dinv() * U.T());
  std::cerr << "norm(A*H - Y): " << Matrix<double> ((Ah*Di.extract(0,0,nPoints,nPert)) - Dmu).norm() << std::endl;
    
  return Ah;
}

Matrix<double> TrackRegion(Matrix<double> Ah, Matrix<double> RegionRef, Matrix<double> mup, Matrix<double> mu0, smart<TDib> Image_i, smart<TDib>Image0) {
  //compute the differences di
  Matrix<double> Region0(mu2H(mu0) * RegionRef);
  Matrix<double> Regionp(mu2H(mup) * RegionRef);
  int nPoints = Region0.getNumOfCols();
  for(register int k = 0; k < nPoints; k++)
    for(register int j = 0; j < 3; j++)
      Region0[j][k] /= Region0[2][k];
  for(register int k = 0; k < nPoints; k++)
    for(register int j = 0; j < 3; j++)
      Regionp[j][k] /= Regionp[2][k];
 
  Matrix<double> di(nPoints,1);
  for(register int i = 0; i < nPoints; i++){
    double I_mu0 = interp_I(Region0[0][i], Region0[1][i], Image0);
    double I_mup = interp_I(Regionp[0][i], Regionp[1][i], Image_i);
    di[i][0] = I_mu0 - I_mup;
  }
  Matrix<double> dmu(Ah * di);
  Matrix<double> mu0p(mu0 + dmu.T());
  Matrix<double> H(mu2H(mup) * (mu2H(mu0p)).inv() * mu2H(mu0));
  Matrix<double> new_mup(H2mu(H));
  return new_mup;
}

double interp_I(double x, double y, smart<TDib> Image0) {
//Interpolates the intensity with subpixel precision 
  TDib::TPixels pix = Image0->get_pixels();
  // bilineal interpolation
  int xi = (int) floor(x);
  int yi = (int) floor(y);
  double dx = x - (double)xi;
  double dy = y - (double)yi;
  double val00 = (double)(pix[xi][yi].red);
  double val01 = (double)(pix[xi][yi+1].red);
  double val10 = (double)(pix[xi+1][yi].red);
  double val11 = (double)(pix[xi+1][yi+1].red);
  double I = val11*dx*dy + val10*dx*(1-dy) + val01*(1-dx)*dy + val00*(1-dx)*(1-dy);
  return I;
}

Matrix<double> H2mu( Matrix<double> H, int nParams) {
  Matrix<double> Haux = H;
  double f = H[2][2];
  for (register int i = 0; i < Haux.getNumOfRows(); i++) 
    for (register int j = 0; j < Haux.getNumOfCols(); j++) 
      Haux[i][j] = Haux[i][j] / f;
  Matrix<double> A(Haux.extract(0,0,2,2));
  Matrix<double> D(2,2), V(2,2);
  Matrix<double> U(2,2);
  MeschachIntf::SVD(A, U, D, V);
  Matrix<double> R(U * V.T());
  Matrix<double> mu(1,6);
  if (nParams == 8) {
    mu = Matrix<double>(1,8);
    mu[0][6] = Haux[2][0]; //v1
    mu[0][7] = Haux[2][1]; //v2
  }
  if (R[0][0] > 1.0f) { R[0][0] = 1.0f; std::cerr << "Cos rx > 1 \n"; } 
  if (R[0][0] < -1.0f){ R[0][0] = -1.0f; std::cerr << "Cos rx < -1 \n"; }
  mu[0][0] = acos(R[0][0]); //rx
  mu[0][1] = Haux[0][2]; //tx
  mu[0][2] = Haux[1][2]; //ty 
  mu[0][3] = acos(V[0][0]); //rs
  mu[0][4] = D[0][0]; //lx
  mu[0][5] = D[1][1]; //ly 
  return mu;
  
}

Matrix<double> params2H(Matrix<double> mu){return mu2H(mu);}

Matrix<double> mu2H(Matrix<double> mu, int nParams) {
  double rx = mu[0][0]; 
  double tx = mu[0][1]; 
  double ty = mu[0][2]; 
  double rs = mu[0][3]; 
  double lx = mu[0][4]; 
  double ly = mu[0][5]; 
  double v1 = 0, v2 = 0;
  if (nParams == 8) { v1 = mu[0][6]; v2 = mu[0][7]; }
  Matrix<double> R(2,2);
  R[0][0] = cos(rx); R[0][1] = -sin(rx); 
  R[1][0] = sin(rx); R[1][1] = cos(rx);
  Matrix<double> R1(2,2);
  R1[0][0] = cos(rs); R1[0][1] = -sin(rs);
  R1[1][0] = sin(rs); R1[1][1] = cos(rs);
  Matrix<double> D(2,2);
  D[0][0] = lx; D[1][1] = ly;
  Matrix<double> t(2,1);
  t[0][0] = tx; t[1][0] = ty;
  Matrix<double> v(1,3);
  v[0][0] = v1; v[0][1] = v2; v[0][2] = 1;
  Matrix<double> H((R)*(R1.inv()*D*R1));

  H.insertCol(2, t);
  H.insertRow(2, v);
  return H;
}

Matrix<double> GenPoints(Matrix<double> &mu0, int x1, int y1, int x2, int y2, int steps) {
//  Matrix<double> R(3,4*steps-4);
  Matrix<double> R(3,steps*steps);
  //compute the distance between X1 & X2 and the col increment
  double dy = y2 - y1;
  dy /= (double)steps-1;

  //compute the distance between X1 & X3 and the row increment
  double dx = x2 - x1;
  dx /= (double)steps-1;
  
  double x = 0.0f;
  double y = 0.0f;

  //Generate the reference region
  for(register int i = 0; i < steps; i++) {
    y = 0.0f;
    for(register int j = 0; j < steps; j++) {
      int cPoint = i*steps + j;
        R.data[0][cPoint] = x;
        R.data[1][cPoint] = y;
        R.data[2][cPoint] = 1;
      y = y + dy;
    }
    x = x + dx;
  }
  y = y - dy;
  x = x - dx;
  
  //Compute the Homography moving reference region to region0
  Matrix<double> xf(3,3);
  /* xf[0][0] = 0  xf[1][0] = 0*/ xf[2][0] = 1;
  xf[0][1] = x;  /*xf[1][1] = 0*/ xf[2][1] = 1;
  /*xf[0][2] = 0*/ xf[1][2] = y;  xf[2][2] = 1;
  
  Matrix<double> xr(3,3);
  xr[0][0] = x1;  xr[1][0] = y1;  xr[2][0] = 1;
  xr[0][1] = x2;  xr[1][1] = y1;  xr[2][1] = 1;
  xr[0][2] = x1;  xr[1][2] = y2;  xr[2][2] = 1;
  
  //xr = H0 * xf;
  Matrix<double> H0( xr / xf );
  mu0 = H2mu(H0);

  return R;
}

//*******************************************************************//
//**************************  WITH LIE ALGEBRAS *********************//
//*******************************************************************//

Matrix<double> LearnMatrixLie(Matrix<double> RegionRef, Matrix<double> alpha0, Matrix<double> pert, int nPert, smart<TDib> Image0) {
  int nParams = pert.getNumOfRows();
  int nParamsLie = alpha0.getNumOfRows();
  Matrix<double> Dalpha(nParamsLie, 0);
  
  double fvalue;
  Matrix<double> Dmu(nParams, nPert);
  for(register int i = 0; i < nParams; i++)
    for(register int j = 0; j < nPert; j++){
      fvalue = (rand() / (double)(RAND_MAX+1.0f));
      Dmu[i][j] = (fvalue-0.5f) * pert[i][0];
    }
  
  int nPoints = RegionRef.getNumOfCols();
  Matrix<double> Di(nPoints,0);
  Matrix<double> Region0(3,nPoints);
  Matrix<double> I0(nPoints,1);
  Region0 = alpha2H(alpha0) * RegionRef;
  for(register int i = 0; i < nPoints; i++) {
    for(register int j = 0; j < 3; j++)
      Region0[j][i] /= Region0[2][i];
    I0[i][0] = interp_I(Region0[0][i], Region0[1][i], Image0);
  }
  
  Matrix<double> mu0 = H2mu(alpha2H(alpha0));
//std::cerr << mu2H(mu0);

  for(register int i = 0; i < nPert; i++){
    Matrix<double> dmu = (Dmu.extract(0,i,nParams,1)).T();
    Matrix<double> mu0p = dmu; mu0p[0][4] += 1; mu0p[0][5] += 1;
//    Matrix<double> mu0p = mu0 + dmu;
//std::cerr << mu0p;
//std::cerr << mu2H(mu0p);
    Matrix<double> H = mu2H(mu0p) * mu2H(mu0);
//std::cerr << H;
    Matrix<double> dalpha = GA2::Integrate(H2alpha(H), -alpha0);
//    Matrix<double> dalpha = GA2::ExtractCoefs(log(H)) - alpha0;
    Dalpha.insertCol(i,dalpha);
    Matrix<double> alpha0p = GA2::Integrate(alpha0, dalpha);
//    Matrix<double> alpha0p(alpha0 + dalpha);
    Matrix<double> Region0p(alpha2H(alpha0p) * RegionRef);
    for(register int k = 0; k < nPoints; k++)
      for(register int j = 0; j < 3; j++)
        Region0p[j][k] /= Region0p[2][k];

    Matrix<double> di(nPoints,1);
    for(register int j = 0; j < nPoints; j++){
      double I0p = interp_I(Region0p[0][j], Region0p[1][j], Image0);
      di[j][0] = I0[j][0] - I0p;
    }

    Di.insertCol(i,di);
  }

  // Calculate the SVD of Di = UDV'    
  Matrix<double> D(nPoints,nPert), V(nPert,nPert);
  std::cerr << "Calculating SVD" << std::endl;    
  Matrix<double> U(nPoints,nPoints);
  MeschachIntf::SVD(Di, U, D, V);
  Matrix<double> Ah(Dalpha * V * D.dinv() * U.T());
  std::cerr << "norm(A*H - Y): " << Matrix<double> ((Ah*Di.extract(0,0,nPoints,nPert)) - Dalpha).norm() << std::endl;
    
  return Ah;
}

Matrix<double> LearnMatrixLieCentroid(Matrix<double> RegionRef, Matrix<double> alpha0, Matrix<double> pert, int nPert, smart<TDib> Image0) {
// In this function it is no necesary to work with Lie algebras since we are going to work just with the centroid and the 
//projectivity, so the Lie parameters are the same as the mu parameters, and the integration is the same as the simple sum.
  /* vector de perturbaciones, aplica las perturbaciones pero con sentido en cada parametro
  % rx +/- 0 grados % tx +/- 0 pixeles % ty +/- 0 pixeles % rs +/- 0 grados
  % lx +/- 0 pixeles % ly +/- 0 pixeles % v1 +/- 0.0001 ? % v2 +/- 0.0001 ?
  */
    
  Matrix<double> mu0 = alpha0;
  int nParams = pert.getNumOfRows();
  double fvalue;
  Matrix<double> Dmu(nParams, nPert);
  for(register int i = 6; i < nParams; i++)
    for(register int j = 0; j < nPert; j++){
      fvalue = (rand() / (double)(RAND_MAX+1.0f));
      Dmu[i][j] = (fvalue-0.5f) * pert[i][0];
    }
  
  int nPoints = RegionRef.getNumOfCols();

  double xb = 0, yb = 0;
/*  for(register int k = 0; k < nPoints; k++) {
    xb += RegionRef[0][k];
    yb += RegionRef[1][k];
  } 
  xb /= nPoints; yb /= nPoints;

  for(register int k = 0; k < nPoints; k++) {
    RegionRef[0][k] -= xb;
    RegionRef[1][k] -= yb;
  } 
*/
  Matrix<double> Di(nPoints,0);
  Matrix<double> Region0(3,nPoints);
  Matrix<double> I0(nPoints,1);
  Region0 = mu2H(mu0) * RegionRef;
  for(register int i = 0; i < nPoints; i++) {
    for(register int j = 0; j < 3; j++)
      Region0[j][i] /= Region0[2][i];
    I0[i][0] = interp_I(Region0[0][i]+xb, Region0[1][i]+yb, Image0);
  }

  for(register int i = 0; i < nPert; i++){
    Matrix<double> dmu((Dmu.extract(0,i,nParams,1)).T());
    Matrix<double> mu0p(mu0 + dmu);
    Matrix<double> Region0p(mu2H(mu0p) * RegionRef);
    for(register int k = 0; k < nPoints; k++)
      for(register int j = 0; j < 3; j++)
        Region0p[j][k] /= Region0p[2][k];

    Matrix<double> di(nPoints,1);
    for(register int j = 0; j < nPoints; j++){
      double I0p = interp_I(Region0p[0][j]+xb, Region0p[1][j]+yb, Image0);
      di[j][0] = I0[j][0] - I0p;
    }
    Di.insertCol(i,di);
  }

  // Calculate the SVD of Di = UDV'    
  Matrix<double> D(nPoints,nPert), V(nPert,nPert);
  std::cerr << "Calculating SVD" << std::endl;    
  Matrix<double> U(nPoints,nPoints);
  MeschachIntf::SVD(Di, U, D, V);
  Matrix<double> Ah(Dmu * V * D.dinv() * U.T());
  std::cerr << "norm(A*H - Y): " << Matrix<double> ((Ah*Di.extract(0,0,nPoints,nPert)) - Dmu).norm() << std::endl;
    
  return Ah;
}

Matrix<double> LearnMatrixLieperCent(Matrix<double> RegionRef, Matrix<double> alpha0, int nPert, smart<TDib> Image0) {
  int nParamsLie = alpha0.getNumOfRows();
  Matrix<double> Dalpha(nParamsLie, nPert);
  
  double fvalue;
  for(register int i = 0; i < nParamsLie; i++)
    for(register int j = 0; j < nPert; j++){
      fvalue = (rand() / (double)(RAND_MAX+1.0f));
      Dalpha[i][j] = (fvalue-0.5f) * alpha0[i][0] * 0.05;  // The 1% of the value
    }
  
  int nPoints = RegionRef.getNumOfCols();
  Matrix<double> Di(nPoints,0);
  Matrix<double> Region0(3,nPoints);
  Matrix<double> I0(nPoints,1);
  Region0 = alpha2H(alpha0) * RegionRef;
  for(register int i = 0; i < nPoints; i++) {
    for(register int j = 0; j < 3; j++)
      Region0[j][i] /= Region0[2][i];
    I0[i][0] = interp_I(Region0[0][i], Region0[1][i], Image0);
  }
  
  for(register int i = 0; i < nPert; i++){
    Matrix<double> dalpha = Dalpha.extract(0,i,nParamsLie,1);
    Matrix<double> alpha0p(alpha0 + dalpha);
    Matrix<double> Region0p(alpha2H(alpha0p) * RegionRef);
    for(register int k = 0; k < nPoints; k++)
      for(register int j = 0; j < 3; j++)
        Region0p[j][k] /= Region0p[2][k];

    Matrix<double> di(nPoints,1);
    for(register int j = 0; j < nPoints; j++){
      double I0p = interp_I(Region0p[0][j], Region0p[1][j], Image0);
      di[j][0] = I0[j][0] - I0p;
    }

    Di.insertCol(i,di);
  }

  // Calculate the SVD of Di = UDV'    
  Matrix<double> D(nPoints,nPert), V(nPert,nPert);
  std::cerr << "Calculating SVD" << std::endl;    
  Matrix<double> U(nPoints,nPoints);
  MeschachIntf::SVD(Di, U, D, V);
  Matrix<double> Ah(Dalpha * V * D.dinv() * U.T());
  std::cerr << "norm(A*H - Y): " << Matrix<double> ((Ah*Di.extract(0,0,nPoints,nPert)) - Dalpha).norm() << std::endl;
    
  return Ah;
}

Matrix<double> TrackRegionLie(Matrix<double> Ah, Matrix<double> RegionRef, Matrix<double> alphap, Matrix<double> alpha0, smart<TDib> Image_i, smart<TDib>Image0) {
  //compute the differences di
  Matrix<double> Region0(alpha2H(alpha0) * RegionRef);
  Matrix<double> Regionp(alpha2H(alphap) * RegionRef);
  int nPoints = Region0.getNumOfCols();
  for(register int k = 0; k < nPoints; k++)
    for(register int j = 0; j < 3; j++)
      Region0[j][k] /= Region0[2][k];
  for(register int k = 0; k < nPoints; k++)
    for(register int j = 0; j < 3; j++)
      Regionp[j][k] /= Regionp[2][k];
 
  Matrix<double> di(nPoints,1);
  for(register int i = 0; i < nPoints; i++){
    double I_alpha0 = interp_I(Region0[0][i], Region0[1][i], Image0);
    double I_alphap = interp_I(Regionp[0][i], Regionp[1][i], Image_i);
    di[i][0] = I_alpha0 - I_alphap;
  }
  Matrix<double> dalpha = Ah * di;
  Matrix<double> alpha0p = GA2::Integrate(alpha0, dalpha);
//  Matrix<double> alpha0p = alpha0 + dalpha;
  Matrix<double> H = alpha2H(alphap) * (alpha2H(alpha0p)).inv() * alpha2H(alpha0);
  Matrix<double> new_alphap = H2alpha(H);
  return new_alphap;
}

Matrix<double> TrackRegionLie(Matrix<double> Ah, Matrix<double> RegionRefp, Matrix<double> RegionRef, Matrix<double> alphap, Matrix<double> alpha0, smart<TDib> Image_i, smart<TDib>Image0) {
  //compute the differences di
  Matrix<double> Region0(alpha2H(alpha0) * RegionRef);
  Matrix<double> Regionp(alpha2H(alphap) * RegionRefp);
  int nPoints = Region0.getNumOfCols();
  for(register int k = 0; k < nPoints; k++)
    for(register int j = 0; j < 3; j++)
      Region0[j][k] /= Region0[2][k];
  for(register int k = 0; k < nPoints; k++)
    for(register int j = 0; j < 3; j++)
      Regionp[j][k] /= Regionp[2][k];
 
  Matrix<double> di(nPoints,1);
  for(register int i = 0; i < nPoints; i++){
    double I_alpha0 = interp_I(Region0[0][i], Region0[1][i], Image0);
    double I_alphap = interp_I(Regionp[0][i], Regionp[1][i], Image_i);
    di[i][0] = I_alpha0 - I_alphap;
  }
  Matrix<double> dalpha = Ah * di;
  Matrix<double> alpha0p = GA2::Integrate(alpha0, dalpha);
//  Matrix<double> alpha0p = alpha0 + dalpha;
//  Matrix<double> H = alpha2H(alphap) * (alpha2H(alpha0)).inv() * alpha2H(alpha0p);
  Matrix<double> H = alpha2H(alphap) * (alpha2H(alpha0p)).inv() * alpha2H(alpha0);
  Matrix<double> new_alphap = H2alpha(H);
  return new_alphap;
}

Matrix<double> TrackRegionLieCentroid(Matrix<double> Ah, Matrix<double> RegionRef, Matrix<double> Region0, Matrix<double> mup, Matrix<double> mu0, smart<TDib> Image_i, smart<TDib>Image0) {
  //compute the differences di
  Region0 = mu2H(mu0) * Region0;
  Matrix<double> Regionp(mu2H(mup) * RegionRef);
  int nPoints = Region0.getNumOfCols();
  double xb1 = 0, yb1 = 0, xb2 = 0, yb2 = 0;

  for(register int k = 0; k < nPoints; k++)
    for(register int j = 0; j < 3; j++)
      Region0[j][k] /= Region0[2][k];
  for(register int k = 0; k < nPoints; k++)
    for(register int j = 0; j < 3; j++)
      Regionp[j][k] /= Regionp[2][k];
 
/*  for(register int k = 0; k < nPoints; k++) {
    xb1 += Regionp[0][k];
    yb1 += Regionp[1][k];
    xb2 += Region0[0][k];
    yb2 += Region0[1][k];
  } 
  xb1 /= nPoints; yb1 /= nPoints;
  xb2 /= nPoints; yb2 /= nPoints;

  for(register int k = 0; k < nPoints; k++) {
    Regionp[0][k] -= xb1;
    Regionp[1][k] -= yb1;
    Region0[0][k] -= xb2;
    Region0[1][k] -= yb2;
  } 
*/
  Matrix<double> di(nPoints,1);
  for(register int i = 0; i < nPoints; i++){
    double I_mu0 = interp_I(Region0[0][i]+xb2, Region0[1][i]+yb2, Image0);
    double I_mup = interp_I(Regionp[0][i]+xb1, Regionp[1][i]+yb1, Image_i);
    di[i][0] = I_mu0 - I_mup;
  }
  Matrix<double> dmu(Ah * di);
  Matrix<double> mu0p(mu0 + dmu.T());
  Matrix<double> H(mu2H(mup) * (mu2H(mu0p)).inv() * mu2H(mu0));
  Matrix<double> new_mup(H2mu(H));
  return new_mup;
}

Matrix<double> H2alpha( Matrix<double> H) {
  Matrix<double> Haux = log(H);
  Matrix<double> alpha = GA2::ExtractCoefs(Haux);
  return alpha;
}

Matrix<double> alpha2H(Matrix<double> alpha) {
  Matrix<double> H = GA2::GatherCoefs(alpha);
  H = exp(H);
  return H;
}

Matrix<double> GenPointsLie(Matrix<double> &alpha0, int x1, int y1, int x2, int y2, int steps) {

//  GA2::InitGA2();
  
  Matrix<double> R(3,steps*steps);
  //compute the distance between X1 & X2 and the col increment
  double dy = y2 - y1;
  dy /= (double)steps-1;

  //compute the distance between X1 & X3 and the row increment
  double dx = x2 - x1;
  dx /= (double)steps-1;
  
  double x = 0.0f;
  double y = 0.0f;

  //Generate the reference region
  for(register int i = 0; i < steps; i++) {
    y = 0.0f;
    for(register int j = 0; j < steps; j++) {
      int cPoint = i*steps + j;
        R.data[0][cPoint] = x;
        R.data[1][cPoint] = y;
        R.data[2][cPoint] = 1;
      y = y + dy;
    }
    x = x + dx;
  }
  y = y - dy;
  x = x - dx;
  
  //Compute the Homography moving reference region to region0
  Matrix<double> xf(3,3);
  /* xf[0][0] = 0  xf[1][0] = 0*/ xf[2][0] = 1;
  xf[0][1] = x;  /*xf[1][1] = 0*/ xf[2][1] = 1;
  /*xf[0][2] = 0*/ xf[1][2] = y;  xf[2][2] = 1;
  
  Matrix<double> xr(3,3);
  xr[0][0] = x1;  xr[1][0] = y1;  xr[2][0] = 1;
  xr[0][1] = x2;  xr[1][1] = y1;  xr[2][1] = 1;
  xr[0][2] = x1;  xr[1][2] = y2;  xr[2][2] = 1;
  
  //xr = H0 * xf;
  Matrix<double> H0( xr / xf );
  alpha0 = H2alpha(H0);

  return R;
}

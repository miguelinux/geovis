/*  %H una isometrtia
  %H0 = [  R     T	  % Parametros de la homografia
  %   	 0     1  ];  %	muref=[rx ry rz tx ty tz];
*/

#include <math.h>
#include <stdio.h>
#include "TrackingT.h"
#include "TLie.h"
#include "Tracking3D.h"
#include "MeschachIntf.h"

Matrix<double> LearnA3D(Matrix<double> RegionRef, Matrix<double> alpha0, Matrix<double> pert, int nPert, Matrix<double> Camera) {
  /* vector de perturbaciones, aplica las perturbaciones pero con sentido en cada parametro
  % rx +/- 5 grados ry +/- 5 grados rz +/- 5 grados
  % tx +/- 5 pixeles % ty +/- 5 pixeles % tz +/- 5 pixeles
  */
/*  int nParams = pert.getNumOfRows();
  double fvalue;
  Matrix<double> Dmu(nParams, nPert);
  for(register int i = 0; i < nParams; i++)
    for(register int j = 0; j < nPert; j++){
      fvalue = (rand() / (double)(RAND_MAX+1.0f));
      Dmu[i][j] = (fvalue-0.5f) * pert[i][0];
    }
  
  Matrix<double> mu0 = H3mu(alpha3H(alpha0));
  int nPoints = RegionRef.getNumOfCols();
  Matrix<double> Di(nParams,0);
  Matrix<double> Region0(4,nPoints);
  Region0 = mu3H(mu0) * RegionRef;
  Matrix<double> points0 = Camera * Region0;
  Matrix<double> pointsref = Camera * RegionRef;
  Matrix<double> ga0 = GA2::Estimate(pointsref,points0);
  ga0 = H2mu(alpha2H(ga0),6);

  for(register int i = 0; i < nPert; i++){
    Matrix<double> dmu = (Dmu.extract(0,i,nParams,1));
    Matrix<double> mu0p = mu0 + dmu;
    Matrix<double> Region0p = mu3H(mu0p) * RegionRef;
    Matrix<double> points0p = Camera * Region0p;
    Matrix<double> ga0p = GA2::Estimate(pointsref,points0p);
    ga0p = H2mu(alpha2H(ga0p),6);
    ga0p = ga0p - ga0;
    Di.insertCol(i,ga0p.T());
  }
*/
  int nParams = alpha0.getNumOfRows();
  int nGA2Params  = 6; //Using GA(2) parameters. 6 parameters
  Matrix<double> Dalpha(nParams, 0);
  
  double fvalue;
  Matrix<double> Dmu3(nParams, nPert);
  for(register int i = 0; i < nParams; i++)
    for(register int j = 0; j < nPert; j++){
      fvalue = (rand() / (double)(RAND_MAX+1.0f));
      Dmu3[i][j] = (fvalue-0.5f) * pert[i][0];
    }
  
//  int nPoints = RegionRef.getNumOfCols();
  Matrix<double> Dga2(nGA2Params,0);
  Matrix<double> Region0 = alpha3H(alpha0) * RegionRef;
  Matrix<double> points0 = Camera * Region0;
//  Matrix<double> pointsref = Camera * Region0;
  Matrix<double> pointsref = Camera * RegionRef;
  Matrix<double> ga0 = GA2::Estimate(pointsref,points0);
  Matrix<double> mu0 = H3mu(alpha3H(alpha0));
  std::cerr << "mu0:\n" << mu0.T();

  for(register int i = 0; i < nPert; i++){
    Matrix<double> dmu = (Dmu3.extract(0,i,nParams,1));
    Matrix<double> mu0p = mu0 + dmu;
//    std::cerr << "mu0p:\n" << mu0p.T();
    Matrix<double> H = mu3H(mu0p);
//    std::cerr << "H0p:\n" << H;
//    std::cerr << "muH0p:\n" << H3mu(H).T();
//    std::cerr << "alpha0p:\n" << H3alpha(H).T();
//    std::cerr << "Ha0p:\n" << alpha3H(H3alpha(H));
    Matrix<double> dalpha = H3alpha(H) - alpha0;
    Dalpha.insertCol(i,dalpha);
//    Matrix<double> Region0p = H * Region0;
    Matrix<double> Region0p = H * RegionRef;
    Matrix<double> points0p = Camera * Region0p;
    Matrix<double> ga0p = GA2::Estimate(pointsref,points0p);
//    Dga2.insertCol(i,ga0p);
    Dga2.insertCol(i,ga0p - ga0);
  }


  Matrix<double> D(nGA2Params,nPert), V(nPert,nPert);
  std::cerr << "Calculating SVD" << std::endl;    
  Matrix<double> U(nGA2Params,nGA2Params);
  MeschachIntf::SVD(Dga2, U, D, V);
  Matrix<double> Ah(Dalpha * V * D.dinv() * U.T());
  std::cerr << "norm(A*H - Y): " << Matrix<double> ((Ah*Dga2.extract(0,0,nGA2Params,nPert)) - Dalpha).norm() << std::endl;
    
  return Ah;
}

Matrix<double> TrackRegionA3D(Matrix<double> Ah, Matrix<double> RegionRef, Matrix<double> mup, Matrix<double> mu0, Matrix<double> Camera){
  //compute the differences di
  Matrix<double> Region0(mu3H(mu0) * RegionRef);
  Matrix<double> Regionp(mu3H(mup) * RegionRef);
  int nPoints = Region0.getNumOfCols();
  for(register int k = 0; k < nPoints; k++)
    for(register int j = 0; j < 4; j++) {
      Region0[j][k] /= Region0[3][k];
      Regionp[j][k] /= Regionp[3][k];
    }
 
  Matrix<double> pointsref = Camera * RegionRef;
  Matrix<double> points0 = Camera * Region0;
  Matrix<double> pointsp = Camera * Regionp;
  Matrix<double> ga0 = GA2::Estimate(pointsref,points0);
  Matrix<double> gap = GA2::Estimate(pointsref,pointsp);
  ga0 = H2mu(alpha2H(ga0),6);
  gap = H2mu(alpha2H(gap),6);
  Matrix<double> dga2 = ga0 - gap;
  Matrix<double> dmu = Ah * dga2;
  Matrix<double> mu0p = mu0 + dmu;
  Matrix<double> H = mu3H(mup) * (mu3H(mu0p)).inv() * mu3H(mu0);
  Matrix<double> new_mup = H3mu(H);
  return new_mup;
}

Matrix<double> LearnJ3D(double d, double t) { //this work only if the parameters are known
/*  J = [           1/d,             0,    0,  0, 1, 0]       inv(J) = [ 0,  0, 0,  0,          0, -2*d/tan(t)]
		[             0,           1/d,    0, -1, 0, 0]                [ 0,  0, 0,  0, 2*d/tan(t),           0]
		[  1/2*tan(t)/d,             0,    0,  0, 0, 1]                [ 0,  0, 0, -d,         -d,           0]
		[             0, -1/2*tan(t)/d, -1/d,  0, 0, 0]                [ 0, -1, 0,  0,   2/tan(t),           0]
		[             0,  1/2*tan(t)/d,    0,  0, 0, 0]                [ 1,  0, 0,  0,          0,    2/tan(t)]
		[ -1/2*tan(t)/d,             0,    0,  0, 0, 0]                [ 0,  0, 1,  0,          0,           1]
*/

  Matrix<double> J(6,6);
  J[0][0] = 0; J[0][1] = 0;  J[0][2] = 0; J[0][3] = 0;  J[0][4] = 0;          J[0][5] = -2*d/tan(t);
  J[1][0] = 0; J[1][1] = 0;  J[1][2] = 0; J[1][3] = 0;  J[1][4] = 2*d/tan(t); J[1][5] = 0;
  J[2][0] = 0; J[2][1] = 0;  J[2][2] = 0; J[2][3] = -d; J[2][4] = -d;         J[2][5] = 0;
  J[3][0] = 0; J[3][1] = -1; J[3][2] = 0; J[3][3] = 0;  J[3][4] = 2/tan(t);   J[3][5] = 0;
  J[4][0] = 1; J[4][1] = 0;  J[4][2] = 0; J[4][3] = 0;  J[4][4] = 0;          J[4][5] = 2/tan(t);
  J[5][0] = 0; J[5][1] = 0;  J[5][2] = 1; J[5][3] = 0;  J[5][4] = 0;          J[5][5] = 1;

  return J;
}

/*Matrix<double> LearnJ3D(Matrix<double> se3, Matrix<double> ga2) { //this work when the parameters are unknown

  Matrix<double> J(6,6);
  J[0][0] = 0; J[0][1] = 0;  J[0][2] = 0; J[0][3] = 0;  J[0][4] = 0;          J[0][5] = -2*d/tan(t);
  J[1][0] = 0; J[1][1] = 0;  J[1][2] = 0; J[1][3] = 0;  J[1][4] = 2*d/tan(t); J[1][5] = 0;
  J[2][0] = 0; J[2][1] = 0;  J[2][2] = 0; J[2][3] = -d; J[2][4] = -d;         J[2][5] = 0;
  J[3][0] = 0; J[3][1] = -1; J[3][2] = 0; J[3][3] = 0;  J[3][4] = 2/tan(t);   J[3][5] = 0;
  J[4][0] = 1; J[4][1] = 0;  J[4][2] = 0; J[4][3] = 0;  J[4][4] = 0;          J[4][5] = 2/tan(t);
  J[5][0] = 0; J[5][1] = 0;  J[5][2] = 1; J[5][3] = 0;  J[5][4] = 0;          J[5][5] = 1;

  return J;
}
*/
Matrix<double> TrackRegionJ3D(Matrix<double> Ah, Matrix<double> RegionRef, Matrix<double> alphap, Matrix<double> alpha0, Matrix<double> Camera){
  //compute the differences di
  Matrix<double> Region0(alpha3H(alpha0) * RegionRef);
  Matrix<double> Regionp(alpha3H(alphap) * RegionRef);
  int nPoints = Region0.getNumOfCols();
  for(register int k = 0; k < nPoints; k++)
    for(register int j = 0; j < 4; j++) {
      Region0[j][k] /= Region0[2][k];
      Regionp[j][k] /= Regionp[2][k];
    }
 
  Matrix<double> pointsref = Camera * RegionRef;
  Matrix<double> points0 = Camera * Region0;
  Matrix<double> pointsp = Camera * Regionp;
  Matrix<double> ga0 = GA2::Estimate(pointsref,points0);
  Matrix<double> gap = GA2::Estimate(pointsref,pointsp);
  Matrix<double> dga2 = ga0 - gap;
  Matrix<double> dalpha = Ah * dga2;
  Matrix<double> alpha0p = alpha0 + dalpha;
  Matrix<double> H = alpha3H(alphap) * (alpha3H(alpha0p)).inv() * alpha3H(alpha0);
  Matrix<double> new_alphap = H3alpha(H);
  return new_alphap;
}

//*******************************************************************//
//**************************  WITH LIE ALGEBRAS *********************//
//*******************************************************************//

Matrix<double> LearnMatrixLie3D(Matrix<double> RegionRef, Matrix<double> alpha0, Matrix<double> pert, int nPert, Matrix<double> Camera, Matrix<double> FixParams) {
  int nParams = alpha0.getNumOfRows();
  int nGA2Params  = 6; //Using GA(2) parameters. 6 parameters
  Matrix<double> Dalpha(nParams, 0);
  
  double fvalue;
  Matrix<double> Dmu3(nParams, nPert);
  for(register int i = 0; i < nParams; i++)
    for(register int j = 0; j < nPert; j++){
      fvalue = (rand() / (double)(RAND_MAX+1.0f));
      Dmu3[i][j] = (fvalue-0.5f) * pert[i][0];
    }
  
  Matrix<double> Dga2(nGA2Params,0);
  Matrix<double> Region0 = alpha3H(alpha0) * RegionRef;
//    std::cerr << Region0;
  Matrix<double> points0 = Camera * Region0;
//    std::cerr << points0;
  int nPoints = Region0.getNumOfCols();
  for(register int i = 0; i < nPoints; i++) {
    double scale = points0[2][i];
    points0[0][i] = (points0[0][i]/scale)/FixParams[0][0] - FixParams[1][0];
    points0[1][i] = (points0[1][i]/scale)/FixParams[0][0] - FixParams[2][0];
    points0[2][i] = 1;
  }
//    std::cerr << points0;
  Matrix<double> malpha0 = H3alpha(alpha3H(alpha0).inv());
  Matrix<double> mu0 = H3mu(alpha3H(alpha0));
  std::cerr << "mu0:\n" << mu0.T();

  for(register int i = 0; i < nPert; i++){
    Matrix<double> dmu = (Dmu3.extract(0,i,nParams,1));
//    Matrix<double> mu0p = mu0 + dmu;
//    Matrix<double> H = mu3H(mu0p);
    Matrix<double> H = mu3H(dmu) * mu3H(mu0) ;
//    std::cerr << mu0p.T();
//    std::cerr << dmu.T();
//    std::cerr << H;
//    Matrix<double> dalpha = H3alpha(H) - alpha0;
    Matrix<double> dalpha = SE3::Integrate(H3alpha(H), malpha0);
//    std::cerr << dalpha.T();
    Dalpha.insertCol(i,dalpha);
    Matrix<double> Region0p = H * RegionRef;
    Matrix<double> points0p = Camera * Region0p;
    for(register int j = 0; j < nPoints; j++) {
      double scale = points0p[2][j];
      points0p[0][j] = (points0p[0][j]/scale)/FixParams[0][0] - FixParams[1][0];
      points0p[1][j] = (points0p[1][j]/scale)/FixParams[0][0] - FixParams[2][0];
      points0p[2][j] = 1;
    }
//    std::cerr << points0p;
    Matrix<double> ga0p = GA2::Estimate(points0,points0p);
//std::cerr << ga0p.T();
    Dga2.insertCol(i,ga0p);
  }

/*  int nParams = alpha0.getNumOfRows();
  int nGA2Params  = 6; //Using GA(2) parameters. 6 parameters
  Matrix<double> Dalpha(nParams, 0);
  
  double fvalue;
  Matrix<double> Dmu3(nParams, nPert);
  for(register int i = 0; i < nParams; i++)
    for(register int j = 0; j < nPert; j++){
      fvalue = (rand() / (double)(RAND_MAX+1.0f));
      Dmu3[i][j] = (fvalue-0.5f) * pert[i][0];
    }
  
//  int nPoints = RegionRef.getNumOfCols();
  Matrix<double> Dga2(nGA2Params,0);
  Matrix<double> Region0 = alpha3H(alpha0) * RegionRef;
  Matrix<double> points0 = Camera * Region0;
//  Matrix<double> pointsref = Camera * Region0;
  Matrix<double> pointsref = Camera * RegionRef;
  Matrix<double> ga0 = GA2::Estimate(pointsref,points0);
  Matrix<double> mu0 = H3mu(alpha3H(alpha0));
  std::cerr << "mu0:\n" << mu0.T();

  for(register int i = 0; i < nPert; i++){
    Matrix<double> dmu = (Dmu3.extract(0,i,nParams,1));
    Matrix<double> mu0p = mu0 + dmu;
//    std::cerr << "mu0p:\n" << mu0p.T();
    Matrix<double> H = mu3H(mu0p);
//    std::cerr << "H0p:\n" << H;
//    std::cerr << "muH0p:\n" << H3mu(H).T();
//    std::cerr << "alpha0p:\n" << H3alpha(H).T();
//    std::cerr << "Ha0p:\n" << alpha3H(H3alpha(H));
    Matrix<double> dalpha = H3alpha(H) - alpha0;
    Dalpha.insertCol(i,dalpha);
//    Matrix<double> Region0p = H * Region0;
    Matrix<double> Region0p = H * RegionRef;
    Matrix<double> points0p = Camera * Region0p;
    Matrix<double> ga0p = GA2::Estimate(pointsref,points0p);
//    Dga2.insertCol(i,ga0p);
    Dga2.insertCol(i,ga0p - ga0);
  }
*/
//  std::cerr << "Dalpha:\n" << Dalpha.T();
//  std::cerr << "Dga:\n" << Dga2.T();
  // Calculate the SVD of Di = UDV'    
//  std::cerr << "Dga2:\n" << Dga2;
//  std::cerr << "Dalpha:\n" << Dalpha;
  Matrix<double> D(nGA2Params,nPert), V(nPert,nPert);
  std::cerr << "Calculating SVD" << std::endl;    
  Matrix<double> U(nGA2Params,nGA2Params);
  MeschachIntf::SVD(Dga2, U, D, V);
  Matrix<double> Ah(Dalpha * V * D.dinv() * U.T());
  std::cerr << "norm(A*H - Y): " << Matrix<double> ((Ah*Dga2.extract(0,0,nGA2Params,nPert)) - Dalpha).norm() << std::endl;
    
  return Ah;
}

/*Matrix<double> LearnMatrixLie3D(Matrix<double> RegionRef, Matrix<double> alpha0, Matrix<double> pert, int nPert, Matrix<double> Camera, Matrix<double> FixParams) {
  int nParams = alpha0.getNumOfRows();
  int nGA2Params  = 6; //Using GA(2) parameters. 6 parameters
  Matrix<double> Dalpha(nParams, 0);
  
  double fvalue;
  Matrix<double> Dmu3(nParams, nPert);
  for(register int i = 0; i < nParams; i++)
    for(register int j = 0; j < nPert; j++){
      fvalue = (rand() / (double)(RAND_MAX+1.0f));
      Dmu3[i][j] = (fvalue-0.5f) * pert[i][0];
    }
  
  Matrix<double> Dga2(nGA2Params,0);
  Matrix<double> Region0 = alpha3H(alpha0) * RegionRef;
  Matrix<double> points0 = Camera * Region0;
  int nPoints = Region0.getNumOfCols();
  for(register int i = 0; i < nPoints; i++) {
    double scale = points0[2][i];
    points0[0][i] = (points0[0][i]/scale)/FixParams[0][0] - FixParams[1][0];
    points0[1][i] = (points0[1][i]/scale)/FixParams[0][0] - FixParams[2][0];
    points0[2][i] = 1;
  }
  Matrix<double> mu0 = H3mu(alpha3H(alpha0));
  std::cerr << "mu0:\n" << mu0.T();

  for(register int i = 0; i < nPert; i++){
    Matrix<double> dmu = (Dmu3.extract(0,i,nParams,1));
    Matrix<double> mu0p = mu0 + dmu;
    Matrix<double> H = mu3H(mu0p);
    std::cerr << mu0p;
    std::cerr << H;
    Matrix<double> dalpha = H3alpha(H) - alpha0;
    Dalpha.insertCol(i,dalpha);
    Matrix<double> Region0p = H * RegionRef;
    Matrix<double> points0p = Camera * Region0p;
    for(register int j = 0; j < nPoints; j++) {
      double scale = points0p[2][j];
      points0p[0][j] /= scale;
      points0p[1][j] /= scale;
      points0p[2][j] = 1;
    }
    Matrix<double> ga0p = GA2::Estimate(points0,points0p);
    Dga2.insertCol(i,ga0p);
  }

//  std::cerr << "Dalpha:\n" << Dalpha.T();
//  std::cerr << "Dga:\n" << Dga2.T();
  // Calculate the SVD of Di = UDV'    
  std::cerr << "Dga2:\n" << Dga2;
  std::cerr << "Dalpha:\n" << Dalpha;
  Matrix<double> D(nGA2Params,nPert), V(nPert,nPert);
  std::cerr << "Calculating SVD" << std::endl;    
  Matrix<double> U(nGA2Params,nGA2Params);
  MeschachIntf::SVD(Dga2, U, D, V);
  Matrix<double> Ah(Dalpha * V * D.dinv() * U.T());
  std::cerr << "norm(A*H - Y): " << Matrix<double> ((Ah*Dga2.extract(0,0,nGA2Params,nPert)) - Dalpha).norm() << std::endl;
    
  return Ah;
}
*/
Matrix<double> TrackRegionLie3D(Matrix<double> Ah, Matrix<double> RegionRef, Matrix<double> alphap, Matrix<double> alpha0, Matrix<double> Camera) {
  //compute the differences di
  Matrix<double> Region0(alpha3H(alpha0) * RegionRef);
  Matrix<double> Regionp(alpha3H(alphap) * RegionRef);
  int nPoints = Region0.getNumOfCols();
  for(register int k = 0; k < nPoints; k++)
    for(register int j = 0; j < 4; j++) {
      Region0[j][k] /= Region0[2][k];
      Regionp[j][k] /= Regionp[2][k];
    }
 
  Matrix<double> pointsref = Camera * RegionRef;
  Matrix<double> points0 = Camera * Region0;
  Matrix<double> pointsp = Camera * Regionp;
  Matrix<double> ga0 = GA2::Estimate(pointsref,points0);
  Matrix<double> gap = GA2::Estimate(pointsref,pointsp);
  Matrix<double> dga2 = ga0 - gap;
  Matrix<double> dalpha = Ah * dga2;
  Matrix<double> alpha0p = alpha0 + dalpha;
  Matrix<double> H = alpha3H(alphap) * (alpha3H(alpha0p)).inv() * alpha3H(alpha0);
  Matrix<double> new_alphap = H3alpha(H);
  return new_alphap;
}

Matrix<double> H3alpha( Matrix<double> H) {
  Matrix<double> Haux = log(H);
  Matrix<double> alpha = SE3::ExtractCoefs(Haux);
  return alpha;
}

Matrix<double> alpha3H(Matrix<double> alpha) {
  Matrix<double> H = SE3::GatherCoefs(alpha);
  H = exp(H);
  return H;
}

Matrix<double> H3mu( Matrix<double> H) { //It does not return the same angles of rotation as if u know them
  H = H / H[3][3];
  //Obtaining the angles of rotations.
/*  RX = [   1,   0,   0]   RY = [  cy,   0,  sy]   RZ = [  cz, -sz,   0]
         [   0,  cx, -sx]        [   0,   1,   0]        [  sz,  cz,   0]
         [   0,  sx,  cx]        [ -sy,   0,  cy]        [   0,   0,   1]
  
  RX*RY*RZ = [           cy*cz,          -cy*sz,     sy]       RZ*RY*RX =  [   cy*cz, -cx*sz+sx*sy*cz,  sx*sz+cx*sy*cz]
             [  sx*sy*cz+cx*sz, -sx*sy*sz+cx*cz, -sx*cy]                   [   cy*sz,  cx*cz+sx*sy*sz, -sx*cz+cx*sy*sz]
             [ -cx*sy*cz+sx*sz,  cx*sy*sz+sx*cz,  cx*cy]                   [     -sy,           sx*cy,           cx*cy]
             
       ry = asin(R(1,3));   o   ry = pi - asin(R(1,3));          ry = asin(-R(3,1));   o   ry = pi - asin(-R(3,1));
       rx = atan(-R(2,3)/R(3,3))   if R(3,3)*cos(ry) > 0;        rx = atan(R(3,2)/R(3,3))   if R(3,3)*cos(ry) > 0;   
        rx = atan(-R(2,3)/R(3,3)) + pi   if R(3,3)*cos(ry) < 0;   rx = atan(R(3,2)/R(3,3)) + pi   if R(3,3)*cos(ry) < 0;
       rz = atan(-R(1,2)/R(1,1))   if R(1,1)*cos(ry) > 0;        rz = atan(R(2,1)/R(1,1))   if R(1,1)*cos(ry) > 0;        
        rz = atan(-R(1,2)/R(1,1)) + pi   if R(1,1)*cos(ry) < 0;   rz = atan(R(2,1)/R(1,1)) + pi   if R(1,1)*cos(ry) < 0;
  
  if ry = +/- pi/2   cos ry = 0!!!!! then
  RX*RY*RZ = [               0,              0,   +/-1]       RZ*RY*RX =  [       0, -cx*sz+/-sx*cz,  sx*sz+/-cx*cz]
             [  +/-sx*cz+cx*sz, -/+sx*sz+cx*cz,      0]                   [       0,  cx*cz+/-sx*sz, -sx*cz+/-cx*sz]
             [  -/+cx*cz+sx*sz, +/-cx*sz+sx*cz,      0]                   [   -/+ 1,              0,              0]
           = [                   0,              0,   +/-1]            =  [       0, +/-[sx*cz-/+cx*sz],  +/-[cx*cz+/-sx*sz]]
             [  +/-[sx*cz+/-cx*sz], -/+sx*sz+cx*cz,      0]               [       0,      cx*cz+/-sx*sz,    -[sx*cz-/+cx*sz]]
             [  -/+[cx*cz-/+sx*sz], +/-cx*sz+sx*cz,      0]               [   -/+ 1,              0,                   0]
           = [            0,        0,   +/-1]                         =  [       0, +/-s(x-/+z),  +/-c(x-/+z)]
             [  +/-s(x+/-z), c(x+/-z),      0]                            [       0,    c(x-/+z),    -s(x-/+z)]
             [  -/+c(x+/-z), s(x+/-z),      0]                            [   -/+ 1,           0,            0]
*/
//  USING RX*RY*RZ
  double pi = 3.14159265358979, rx,ry,rz;
  Matrix<double> mu(6,1);
  //First compute ry
  if (H[0][2] > 1 - ROUNDOFF_ERROR) { //sin(ry) = 1
    ry = pi/2;
    rx = atan2(H[2][1], H[1][1]);  //atan2 compute the quadrant
    rz = 0;
  }
  else if (H[0][2] < -1 + ROUNDOFF_ERROR) {  //sin(ry) = - 1
    ry = -pi/2;
    rx = atan2(H[2][1], H[1][1]);  //atan2 compute the quadrant
    rz = 0;
  }
  else{
    ry = asin(H[0][2]);
    rx = atan2(-H[1][2], H[2][2]);  //atan2 compute the quadrant
    rz = atan2(-H[0][1], H[0][0]);
  }  
/* //  USING RZ*RY*RX
  double pi = 3.14159265358979, rx,ry,rz;
  Matrix<double> mu(6,1);
  //First compute ry
  if (H[2][0] > 1 - ROUNDOFF_ERROR) { //sin(ry) = 1
    ry = -pi/2;
    rx = atan2(H[0][1], H[0][2]);  //atan2 compute the quadrant
    rz = 0;
  }
  else if (H[2][0] < -1 + ROUNDOFF_ERROR) {  //sin(ry) = - 1
    ry = pi/2;
    rx = atan2(H[0][1], H[0][2]);  //atan2 compute the quadrant
    rz = 0;
  }
  else{
    ry = asin(-H[2][0]);
    rx = atan2(H[3][1], H[2][2]);  //atan2 compute the quadrant
    rz = atan2(H[1][0], H[0][0]);
  }*/
  mu[0][0] = rx; // rx
  mu[1][0] = ry; // ry
  mu[2][0] = rz; // rz
  
  //Next compute rx
  //Finally compute rz
  //The Translations;
  mu[3][0] = H[0][3]; // tx
  mu[4][0] = H[1][3]; // ty
  mu[5][0] = H[2][3]; // tz
  
  return mu;
}

Matrix<double> mu3H(Matrix<double> mu) {
  double rx = mu[0][0];
  double ry = mu[1][0];
  double rz = mu[2][0];
  double tx = mu[3][0];
  double ty = mu[4][0];
  double tz = mu[5][0];
  
//  USING RX*RY*RZ
  Matrix<double> H = Matrix<double>::Id(3,3), R = Matrix<double>::Id(3,3);
  R[1][1] = cos(rx); R[1][2] = -sin(rx); R[2][1] = sin(rx); R[2][2] = cos(rx); 
  H = H * R;
  R = Matrix<double>::Id(3,3);
  R[0][0] = cos(ry); R[0][2] = sin(ry); R[2][0] = -sin(ry); R[2][2] = cos(ry); 
  H = H * R;
  R = Matrix<double>::Id(3,3);
  R[0][0] = cos(rz); R[0][1] = -sin(rz); R[1][0] = sin(rz); R[1][1] = cos(rz); 
  H = H * R;
/* //  USING RZ*RY*RX
  Matrix<double> H = Matrix<double>::Id(3,3), R = Matrix<double>::Id(3,3);
  R[0][0] = cos(rz); R[0][1] = -sin(rz); R[1][0] = sin(rz); R[1][1] = cos(rz); 
  H = H * R;
  R = Matrix<double>::Id(3,3);
  R[0][0] = cos(ry); R[0][2] = sin(ry); R[2][0] = -sin(ry); R[2][2] = cos(ry); 
  H = H * R;
  R = Matrix<double>::Id(3,3);
  R[1][1] = cos(rx); R[1][2] = -sin(rx); R[2][1] = sin(rx); R[2][2] = cos(rx); 
  H = H * R;*/

  Matrix<double> t = Matrix<double>(3,1);
  t[0][0] = tx; t[1][0] = ty; t[2][0] = tz;
  H.insertCol(3,t);
  
  Matrix<double> a = Matrix<double>(1,4);
  a[0][0] = 0; a[0][1] = 0; a[0][2] = 0; a[0][3] = 1;
  H.insertRow(3,a);
  
  return H;
}

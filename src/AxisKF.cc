#include "AxisKF.h"

AxisKF::AxisKF(Tcomp covP, Tcomp covMeasurements) {
  NormalizeMeasurements = false;
  Pi = Matrix<Tcomp>::Id(6,6);
  Ci = covMeasurements * Matrix<Tcomp>::Id(6,6);
  Qi = covP * Matrix<Tcomp>::Id(6,6);
  
  // Initialize estimation
  laPrevEst = Matrix<Tcomp>::Id(6,1);
  laEst = Matrix<Tcomp>::Id(6,1);
  //laEst[1][0] = 1;
}

void AxisKF::SetInitialEstimation(clifford InitEst) {
  // Initialize estimation
  laPrevEst = Matrix<Tcomp>::Id(6,1);
  Matrix<Tcomp> InitM(6,1);
  LineToMatrix6(InitM, InitEst);
  laEst = InitM;  
}

// Calculates the rotation axis using points
clifford AxisKF::calcAxisPoints( clifford pa, clifford pap, clifford pb, clifford pbp ) {
  pa.normalizeE(); pap.normalizeE();
  pb.normalizeE(); pbp.normalizeE();

  clifford v1(dim_of_algebra);
  v1.v[1] = pap.v[1] - pa.v[1];
  v1.v[2] = pap.v[2] - pa.v[2];
  v1.v[3] = pap.v[3] - pa.v[3];
  clifford pam = pa + (0.5 * v1);
  
  clifford v2(dim_of_algebra);
  v2.v[1] = pbp.v[1] - pb.v[1];
  v2.v[2] = pbp.v[2] - pb.v[2];
  v2.v[3] = pbp.v[3] - pb.v[3];
  clifford pbm = pb + (0.5 * v2);
  
  clifford n = e123 * (v1 ^ v2);
  clifford n1 = e123 * (n ^ v1);
  clifford n2 = e123 * (n ^ v2);

  clifford phi1 = n1 ^ n ^ pam;// cannot use pa nor pb, MUST be pam and pbm
  clifford phi2 = n2 ^ n ^ pbm;
  clifford newAxis = meet(phi1, phi2);

  return newAxis;
}

// Calculates the rotation axis using lines
// It is assumed that |la| = |lap| and |lb| = |lbp|
clifford AxisKF::calcAxisLines( clifford la, clifford lap, clifford lb, clifford lbp ) {
  clifford pa(dim_of_algebra), pap(dim_of_algebra);
  clifford pb(dim_of_algebra), pbp(dim_of_algebra);
  ddistLineLineNPoints(la, lb, pa, pb);
  ddistLineLineNPoints(lap, lbp, pap, pbp);
  return calcAxisPoints(pa,pap, pb,pbp);
  /*
  pa.normalizeE(); pap.normalizeE();
  pb.normalizeE(); pbp.normalizeE();

  clifford v1(dim_of_algebra);
  v1.v[1] = pap.v[1] - pa.v[1];
  v1.v[2] = pap.v[2] - pa.v[2];
  v1.v[3] = pap.v[3] - pa.v[3];
  clifford pam = pa + (0.5 * v1);
  
  clifford v2(dim_of_algebra);
  v2.v[1] = pbp.v[1] - pb.v[1];
  v2.v[2] = pbp.v[2] - pb.v[2];
  v2.v[3] = pbp.v[3] - pb.v[3];
  clifford pbm = pb + (0.5 * v2);
  
  clifford n = e123 * (v1 ^ v2);
  clifford n1 = e123 * (n ^ v1);
  clifford n2 = e123 * (n ^ v2);

  clifford phi1 = n1 ^ n ^ pam;// cannot use pa nor pb, MUST be pam and pbm
  clifford phi2 = n2 ^ n ^ pbm;
  clifford newAxis = meet(phi1, phi2);

  return newAxis; */
}

// Calculates the rotation axis
// It is assumed that plane's normals are oriented and retain orientation after rotation
clifford AxisKF::calcAxisPlanes( clifford phi1, clifford phi1p, clifford phi2, clifford phi2p ) {
  clifford dir1 = e123*pdotEB( phi1 ), dir1p = e123*pdotEB( phi1p );
  clifford dir2 = e123*pdotEB( phi2 ), dir2p = e123*pdotEB( phi2p );
  clifford dirn1 = dir1 + dir1p;
  clifford dirn2 = dir2 + dir2p;
  
  clifford l1 = meet(phi1, phi1p);
  clifford l2 = meet(phi2, phi2p);
  
  clifford pl1 = l1 ^ dirn1;
  clifford pl2 = l2 ^ dirn2;

  return meet( pl1, pl2 );
}

Matrix<Tcomp> AxisKF::OrthogonalizeLine(Matrix<Tcomp> line) {
  clifford x = LineToClifford6( line );
  // Get the direction
  clifford dir = pdotEB(x);
  // Check for lines at infinity
  if (isZero(dir)) {
    Matrix<Tcomp> temp = line; return temp;
  }

  // Find a point in the line
  clifford p0 = dot(dir, x);
  // Normalize
  dir.norm();
  p0.normalizeE();
  
  Tcomp distance = 100;
  clifford q0(dim_of_algebra), q1(dim_of_algebra);
  q0[1] = p0[1] + dir[1] * distance;
  q0[2] = p0[2] + dir[2] * distance;
  q0[3] = p0[3] + dir[3] * distance;
  q0.setE();
  
  q1[1] = p0[1] - dir[1] * distance;
  q1[2] = p0[2] - dir[2] * distance;
  q1[3] = p0[3] - dir[3] * distance;
  q1.setE();
 
  Matrix<Tcomp> result(6,1);
  LineToMatrix6( result, q1 ^ q0 );
  return result;
}

// Update estimation
clifford AxisKF::NextEstimation(Matrix<Tcomp> lamM) { 
  if (NormalizeMeasurements) {
    Tcomp m = sqrt(lamM[0][0]*lamM[0][0] + lamM[1][0]*lamM[1][0] + lamM[2][0]*lamM[2][0] + lamM[3][0]*lamM[3][0] + lamM[4][0]*lamM[4][0] + lamM[5][0]*lamM[5][0]);
    lamM = lamM / m;
  }

  laPrevEst = laEst;
  Pi = Pi + Qi;
  Matrix<Tcomp> Ki = Pi / (Pi + Ci);
  laEst = laPrevEst + Ki*(lamM - laPrevEst);  
  Pi = Pi - Ki*Pi;
  
  if (NormalizeMeasurements) {
    Tcomp m = sqrt(laEst[0][0]*laEst[0][0] + laEst[1][0]*laEst[1][0] + laEst[2][0]*laEst[2][0] + laEst[3][0]*laEst[3][0] + laEst[4][0]*laEst[4][0] + laEst[5][0]*laEst[5][0]);
    laEst = laEst / m;
  }
  
  return LineToClifford6( OrthogonalizeLine(laEst) );
}

clifford AxisKF::NextEstimationPoints(clifford la, clifford lap, clifford lb, clifford lbp) {
  // Calculate measurement
  clifford lam = calcAxisPoints(la, lap, lb, lbp);
  //if (NormalizeMeasurements) lam.norm();
  Matrix<Tcomp> lamM(6,1);  
  LineToMatrix6(lamM, lam);
  
  return NextEstimation(lamM);
}

clifford AxisKF::NextEstimationLines(clifford la, clifford lap, clifford lb, clifford lbp) {
  // Calculate measurement
  clifford lam = calcAxisLines(la, lap, lb, lbp);
  //if (NormalizeMeasurements) lam.norm();
  Matrix<Tcomp> lamM(6,1);
  LineToMatrix6(lamM, lam);

  return NextEstimation(lamM);  
}

clifford AxisKF::NextEstimationPlanes(clifford la, clifford lap, clifford lb, clifford lbp) {
  // Calculate measurement
  clifford lam = calcAxisPlanes(la, lap, lb, lbp);
  //if (NormalizeMeasurements) lam.norm();
  Matrix<Tcomp> lamM(6,1);
  LineToMatrix6(lamM, lam);
  
  return NextEstimation(lamM);  
}



#include "PointSetKF.h"

void PointSetKF::Reset() {
  register int i;
  
  for (i = 0; i < TotalPoints; i++) {
	Pi[i] = Matrix<Tcomp>::Id(3,3);
	PrevEst[i] = Matrix<Tcomp>::Id(3,1);
	Est[i] = Matrix<Tcomp>::Id(3,1);
	Est[i][1][0] = 1;
  }
}

PointSetKF::PointSetKF(Tcomp covP, Tcomp covMeasurements, int n) {
  TotalPoints = n;

  Pi = new Matrix<Tcomp>[ TotalPoints ];
  Ci = covMeasurements * Matrix<Tcomp>::Id(3,3);
  Qi = covP * Matrix<Tcomp>::Id(3,3);

  // Initialize estimation
  PrevEst = new Matrix<Tcomp>[ TotalPoints ];
  Est = new Matrix<Tcomp>[ TotalPoints ];

  Reset();
}

PointSetKF::PointSetKF(Tcomp covP, Matrix<Tcomp> CovMeasurements, int n ) {
  TotalPoints = n;

  Pi = new Matrix<Tcomp>[ TotalPoints ];
  Ci = CovMeasurements;
  Qi = covP * Matrix<Tcomp>::Id(3,3);
  
  // Initialize estimation
  PrevEst = new Matrix<Tcomp>[ TotalPoints ];
  Est = new Matrix<Tcomp>[ TotalPoints ];

  Reset();
}

PointSetKF::~PointSetKF() {
  delete[] Pi;
  delete[] Est;
  delete[] PrevEst;
}

/*
void PointSetKF::SetInitialEstimation(clifford InitEst) {
  // Initialize estimation
  laPrevEst = Matrix<Tcomp>::Id(6,1);
  Matrix<Tcomp> InitM(6,1);
  LineToMatrix6(InitM, InitEst);
  laEst = InitM;  
} */

// Update estimation (protected method)
clifford PointSetKF::NextEstimation(clifford p, int i) { 
  clifford x = p; x.normalizeE();
  Matrix<Tcomp> pM(3,1);
  pM[0][0] = x.v[1];
  pM[1][0] = x.v[2];
  pM[2][0] = x.v[3];

  PrevEst[i] = Est[i];
  Pi[i] = Pi[i] + Qi;
  Matrix<Tcomp> Ki = Pi[i] / (Pi[i] + Ci);
  Est[i] = PrevEst[i] + Ki*(pM - PrevEst[i]);  
  Pi[i] = Pi[i] - Ki*Pi[i];

  x.v[1] = Est[i][0][0];
  x.v[2] = Est[i][1][0];
  x.v[3] = Est[i][2][0];
  return x;
}

void PointSetKF::NextEstimation(clifford *Points, clifford *Dest) {
  for (register int i = 0; i < TotalPoints; i++)
    Dest[i] = NextEstimation(Points[i], i);
}


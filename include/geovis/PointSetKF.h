#ifndef POINTSETKF_H
#define POINTSETKF_H

#include "TMatrix.h"
#include "G410.h"

class PointSetKF {
  private:
    Matrix<Tcomp> *PrevEst, *Est, *Pi, Qi, Ci;
	int TotalPoints;
  
  protected:
	clifford NextEstimation(clifford p, int i);

  public:
    // The second argument should be much larger than the first to get good results
    PointSetKF(Tcomp covP, Tcomp covMeasurements, int n);
	PointSetKF(Tcomp covP, Matrix<Tcomp> CovMeasurements, int n);
	~PointSetKF();

	// Resets the filter to its initial conditions;
	void Reset();

    // Sets the initial estimation.
    //void SetInitialEstimation(clifford InitEst);    

	// Points is an array of input data. Returns the estimated points in Dest
	void NextEstimation(clifford *Points, clifford *Dest);  
};

#endif

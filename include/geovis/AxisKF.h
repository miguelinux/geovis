#ifndef AXISKF_H
#define AXISKF_H

#include "TMatrix.h"
#include "G410.h"

class AxisKF {
  private:
    Matrix<Tcomp> laPrevEst, laEst, Pi, Qi, Ci;
  
  protected:  
    clifford AxisKF::NextEstimation(Matrix<Tcomp> lamM);
  
  public:
    // For some strange unknown reason, normalization does not seem to work
    bool NormalizeMeasurements;
  
    // The second argument should be much larger than the first to get good results
    AxisKF(Tcomp covP, Tcomp covMeasurements);
    // Sets the initial estimation.
    void SetInitialEstimation(clifford InitEst);
    
    // Calculates the axis using points
    clifford calcAxisPoints( clifford pa, clifford pap, clifford pb, clifford pbp );
    
    // Calculates the rotation axis given:
    // lap = M la ~M,
    // lbp = M lb ~M
    // And la & lb are different lines
    clifford calcAxisLines( clifford la, clifford lap, clifford lb, clifford lbp );

	// Calculates the rotation axis given:
	// It is assumed that plane's normals are oriented and retain orientation after rotation    
    clifford calcAxisPlanes( clifford phi1, clifford phi1p, clifford phi2, clifford phi2p );
    
    Matrix<Tcomp> OrthogonalizeLine(Matrix<Tcomp> line);

    clifford NextEstimationPoints(clifford la, clifford lap, clifford lb, clifford lbp);
    clifford NextEstimationLines(clifford la, clifford lap, clifford lb, clifford lbp);
    clifford NextEstimationPlanes(clifford la, clifford lap, clifford lb, clifford lbp);
  
};

#endif

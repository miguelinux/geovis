#ifndef MATCH_H
#define MATCH_H

#include <math.h>

#include "smart.h"
#include "dib.h"
#include "Corner.h"
#include "TMatrix.h"
#include "G410.h"

#define UNGRADO M_PI/180
#define UNRADIAN 180/M_PI
#define DOS_PI 2*M_PI

namespace Match
{

// #define MAX_CORNER_MATCHES 500
#define    MAX_CORNER_MATCHES 200
// #define MAX_LINE_MATCHES 500
#define    MAX_LINE_MATCHES 200

  typedef struct CornerPair
  {
    Corner First, Current;
  };

  struct LineParams
  {
    // (mx,my): The midpoint of the line
    // (dx,dy): The direction vector
    // px,py: The closest point to the origin on this lins
    // Size: The length of the line segment    
    double mx, my, dx, dy, px, py, Size;
    // The parameters for the equation of the line
    double a, b, c;
    int nPoints;
    clifford Line;
    // The endpoints
    Corner c1, c2;
    // angulo y distancia de Hesse
    double theta, rTheta, rho;
  };

  struct LinePair
  {
    LineParams First, Current;
  };

  extern int nCornerMatches, nLineMatches;
  extern CornerPair CornerMatches[MAX_CORNER_MATCHES];
  extern LinePair LineMatches[MAX_LINE_MATCHES];
  // El usuario define estas variables de error en sus programas
  extern float errorRho, errorTheta;

#define INFINITE_PROXIMITY -100000.0

  double CalcProximity (smart < TDib > img1, Corner c1, smart < TDib > img2,
			Corner c2, int W, double sigma);
  double CalcEpipolarProximity (smart < TDib > img1, Corner c1,
				smart < TDib > img2, Corner c2, int W,
				double sigma);

  // INPUT:
  // img1, img2: the images
  // corners1, corners2: guess....
  // nc1, nc2: the number of corners for each image
  // sigma: the range where the corners will be matched
  // OUTPUT:
  // The nc1*nc2 proximity matrix
  /* Matrix<double> &MakeProximityMatrix(smart<TDib> img1, Corner *corners1, int nc1,
     smart<TDib> img2, Corner *corners2, int nc2, double sigma); */

  // INPUT:
  // corners1, corners2: guess....
  // nc1, nc2: the number of corners for each image
  // sigma: the range where the corners will be matched
  // Does NOT take into account any images, uses only the Euclidean distance for the match
  // OUTPUT:
  // The nc1*nc2 proximity matrix                                                                   
    Matrix < double >&MakeProximityMatrix (Corner * corners1, int nc1,
					   Corner * corners2, int nc2,
					   double sigma, double SearchWindow);

  int MatchCornersWMatrix (smart < TDib > img1, Corner * corners1, int nc1,
			   smart < TDib > img2, Corner * corners2, int nc2,
			   double sigma, double threshold,
			   double SearchWindow);

  // INPUT:
  // img1, img2: the images to match
  // corners1, corners: the array of corners in each image
  // nc1, nc2: the number of corners for each image
  // sigma: the distance used for correlation calculation.
  // OUTPUT:
  // MatchPair: an array of paired corners. This array is overwritten, no new memory is allocated.
  // Also returns the number of matches.
  /*
     int Match(smart<TDib> img1, Corner *corners1, int nc1,
     smart<TDib> img2, Corner *corners2, int nc2, double sigma,
     MatchPair *matches, int MaxMatches);
   */

  // INPUT:
  // corners1, corners: the array of corners in each image
  // nc1, nc2: the number of corners for each image
  // sigma: the distance used for correlation calculation.
  // Does NOT take into account any images, only uses Euclidean distance for the match
  // OUTPUT:
  // The array CornerMatches is filled with corresponding corners, the number of correspondences is left in nCornerMatches
  // Also returns the number of matches.                    
  int EpipolarMatch (smart < TDib > img1, Corner * corners1, int nc1,
		     smart < TDib > img2, Corner * corners2, int nc2,
		     int W, double sigma, double threshold);

  // ************** IMAGE LINE MATCHING FUNCTIONS ************** //
  // Global vars
  /*
     extern LineParams PrevLines[MAX_LINE_PARAMS];
     extern int nPrevLines;
     extern MatchPair PrevMatches[MAX_MATCHES];
     extern int nPrevLines, nPrevMatches;  
   */
  LineParams GetLineParameters (Corner c1, Corner c2);
  void GetLineParameters (Corner c1, Corner c2, LineParams & Result);

  // *************** Laser-specific functions *************** //
  double CalcProximity (LineParams li, LineParams lj, double sigma);
  Matrix < double > &MakeProximityMatrix (LineParams * La, int nLa,
					   LineParams * Lb, int nLb,
					   double sigma);
  Matrix < double > &MakeProximityMatrix (LineParams * Lb, int nLb,
					   double sigma);
  // Returns the number of lines that could be matched
  int MatchLinesWMatrix (LineParams * La, int nLa, LineParams * Lb, int nLb,
			 double sigma);
  // Returns the number of lines that could be tracked. DOES NOT modify the value of nLineMatches
  int TrackLinesWMatrix (LineParams * Lb, int nLb, double sigma);
  // Same as MatchLinesWMatrix, but returns the correspondences in the array Matches[nLa]. If La[i] <-> Lb[j], then:
  // Matches[i] = j; If there's no correspondence for La[i] then Matches[i] = -1;
  int MatchLinesWMatrixIdx (LineParams * La, int nLa, LineParams * Lb,
			    int nLb, double sigma, int *Matches);

  // Miguel
  // Calcula el Matching de lineas usando el espachio de Hough
  // las lineas con diferencia de "distancia"
  int MatchLinesWMatrixIdx2 (LineParams * La, int nLa, LineParams * Lb,
			     int nLb, int *Matches, float distancia = 50.0f);

  // *************** Image-specific functions *************** //
  double CalcProximity2D (smart < TDib > img1, LineParams li,
			  smart < TDib > img2, LineParams lj, double sigma,
			  int Window);
    Matrix < double >&MakeProximityMatrix (smart < TDib > img1,
					   LineParams * La, int nLa,
					   smart < TDib > img2,
					   LineParams * Lb, int nLb,
					   double sigma, int Window);
  int MatchLinesWMatrix (smart < TDib > img1, LineParams * La, int nLa,
			 smart < TDib > img2, LineParams * Lb, int nLb,
			 double sigma, int Window);
  /*int TrackLinesWMatrix(smart<TDib> img2, LineParams *Lb, int nLb, 
     MatchPair *matches, int MaxMatches, double sigma); */

  double CalcEpipolarProximity (smart < TDib > img1, LineParams L1,
				smart < TDib > img2, LineParams L2, int W,
				double sigma, double steps);
  int EpipolarLineMatch (smart < TDib > img1, LineParams * La, int nLa,
			 smart < TDib > img2, LineParams * Lb, int nLb, int W,
			 double sigma, double threshold, double steps);

  /******************************************************************/
  // Diferencia del angulo tetha, en grados. Ejem  diffTheta(0.01, 3.13) =-0.02
  double diffTheta(double t1, double t2, float grados = 2.5f);

};

std::ostream& operator<<(std::ostream& out, Match::LineParams lp);

#endif


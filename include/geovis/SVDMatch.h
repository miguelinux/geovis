#ifndef _SVDMATCH
#define _SVDMATCH

#include <math.h>

#include "smart.h"
#include "dib.h"
//#include "filters.h"
#include "Corner.h"
#include "TMatrix.h"
#include "G410.h"

namespace SVDMatch {
  
  struct MatchPair {
    int Corner1, Corner2; // The indices of the corners that match
  };
  
  #define INFINITE_PROXIMITY -100000.0

  // Tracking variables  
  #define MAX_CORNER_TRACK 500	
  extern int nTrackMatches;
  extern MatchPair TrackMatches[MAX_CORNER_TRACK];

  extern Corner TrackCorners[MAX_CORNER_TRACK]; // Not really needed here but for debugging purposes
  
  double CalcProximity(smart<TDib> img1, Corner c1, smart<TDib> img2, Corner c2, int W, double sigma);
  double CalcEpipolarProximity(smart<TDib> img1, Corner c1, smart<TDib> img2, Corner c2, int W, double sigma);
  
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
  Matrix<double> &MakeProximityMatrix(Corner *corners1, int nc1,
  								    Corner *corners2, int nc2, double sigma, double SearchWindow = 320.0);
  
  int MatchCornersWMatrix(smart<TDib> img1, Corner *corners1, int nc1, 
  						smart<TDib> img2, Corner *corners2, int nc2,
       	   		    MatchPair *matches, int MaxMatches, double sigma, double threshold, double SearchWindow = 320.0);

  int TrackCornersWMatrix(smart<TDib> img2, Corner *corners2, int nc2,
       	   		    MatchPair *matches, int MaxMatches, double sigma, double threshold, double SearchWindow = 320.0);
       	   		        	   		    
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
  // MatchPair: an array of paired corners. This array is overwritten, no new memory is allocated.
  // Also returns the number of matches.		  
  int Match(Corner *corners1, int nc1,
  		  Corner *corners2, int nc2, double sigma,
  		  MatchPair *matches, int MaxMatches);
  
  int EpipolarMatch(smart<TDib> img1, Corner *corners1, int nc1, 
    				smart<TDib> img2, Corner *corners2, int nc2,
        		    MatchPair *matches, int MaxMatches, int W, double sigma, double threshold);
   
  // Makes a match and starts tracking...
  int LocalMatch(smart<TDib> img1, Corner *corners1, int nc1, 
    			 smart<TDib> img2, Corner *corners2, int nc2,
         	    MatchPair *matches, int MaxMatches, int W, double sigma, double threshold);
         	    
  // Tracks against the previous image and corners
  int LocalTrack(smart<TDib> img2, Corner *corners2, int nc2,
         	    MatchPair *matches, int MaxMatches, int W, double sigma, double threshold);
         	    
  // ************** IMAGE LINE MATCHING FUNCTIONS ************** //
  struct LineParams {
    // (mx,my): The midpoint of the line
    // (dx,dy): The direction vector
    // px,py: The closest point to the origin on this lins
    // Size: The length of the line segment    
    double mx,my, dx,dy, px,py, Size;
    // The parameters for the equation of the line
    double a,b,c;
    int nPoints;
    clifford Line;
    // The endpoints
    Corner c1, c2;
  };
  
  // Global vars
  #define MAX_LINE_PARAMS 500
  #define MAX_MATCHES 500  
  extern LineParams PrevLines[MAX_LINE_PARAMS];
  extern int nPrevLines;
  extern MatchPair PrevMatches[MAX_MATCHES];
  extern int nPrevLines, nPrevMatches;  
  
  LineParams GetLineParameters(Corner c1, Corner c2);
  void GetLineParameters(Corner c1, Corner c2, LineParams &Result);
  double CalcProximity(LineParams li, LineParams lj, double sigma);
  double CalcProximity2D(smart<TDib> img1, LineParams li, smart<TDib> img2, LineParams lj, double sigma, int Window);
  Matrix<double> &MakeProximityMatrix(smart<TDib> img1, LineParams *La, int nLa,
  								    smart<TDib> img2, LineParams *Lb, int nLb, double sigma, int Window);
  int MatchLinesWMatrix(smart<TDib> img1, LineParams *La, int nLa, 
  					  smart<TDib> img2, LineParams *Lb, int nLb, 
	   	   		  MatchPair *matches, int MaxMatches, double sigma, int Window = 5);
  /*int TrackLinesWMatrix(smart<TDib> img2, LineParams *Lb, int nLb, 
					    MatchPair *matches, int MaxMatches, double sigma);*/

  double CalcEpipolarProximity(smart<TDib> img1, LineParams L1, smart<TDib> img2, LineParams L2, int W, double sigma, double steps);
  int EpipolarLineMatch(smart<TDib> img1, LineParams *La, int nLa, 
    					smart<TDib> img2, LineParams *Lb, int nLb,
        		    	MatchPair *matches, int MaxMatches, int W, double sigma, double threshold, double steps);
};

#endif

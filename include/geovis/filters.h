#ifndef __Filter
#define __Filter

#include "LaserLines.h"

#include "smart.h"
#include "dib.h"
#include <string.h>

//#include "SVDMatch.h"
#include "Corner.h"

#define MAX_LINES 10000
#define MAX_LINES_SELECTED 2

namespace Tina {
  extern "C" {
    #include <tina/sys.h>
    #include <tina/math.h>
    #include <tina/image.h>
    #include <tina/improc.h>
    #include <tina/sysfuncs.h>
    #include <tina/imagefuncs.h>
    #include <tina/improcfuncs.h>
    #include <tina/improcfuncs.h>
    #include <tina/edge.h>
    #include <tina/geom.h>
    #include <tina/geomfuncs.h>
  }
};

namespace Filter {
  struct Line2DStruct {
    float x1,y1, x2,y2;
  };
  
  #undef  MAX_CORNERS
  #define MAX_CORNERS 15000

  smart<TDib> Average(const smart<TDib> source);
  smart<TDib> Laplace(const smart<TDib> source);
  smart<TDib> Median(const smart<TDib> source);
  smart<TDib> Intensity(const smart<TDib> source);
  smart<TDib> Norm(const smart<TDib> source);
  smart<TDib> Sobel(const smart<TDib> source,int tolerance,ColorRGB bg);
  smart<TDib> SobelGray(const smart<TDib> source,int tolerance);
  smart<TDib> Susan(const smart<TDib> source);
  smart<TDib> SusanGray(const smart<TDib> source, int threshold);
  smart<TDib> Sangwine(const smart<TDib> source);
  smart<TDib> SangwineSobel(const smart<TDib> source);
  smart<TDib> Invert(const smart<TDib> source);
  smart<TDib> HighPass(const smart<TDib> source);
  smart<TDib> Ecualizate(const smart<TDib> source);
  smart<TDib> convolve_kitchen_rosenfeld_Beadut( const smart<TDib> input, smart<TDib> output_extra, int masksize,
								   int **maskx, int **masky, int **maskxy, 
								   int **maskxx, int **maskyy);
  void generate_derivative_kernels(double sigma, int masksize, int **image_gx, int **image_gy,
  			int **image_gxy, int **image_gxx, int **image_gyy, int **image_gxxyy);
  smart<TDib> binary_image( smart<TDib> input, unsigned char rthresh, unsigned char gthresh, unsigned char bthresh );
  smart<TDib> convolve( smart<TDib> input, int masksize, int  **mask );
  
  /*smart<TDib> FindLines(const smart<TDib> source, int threshold);
  smart<TDib> FindLines(const smart<TDib> source, int threshold, int x1, int y1, int x2, int y2);
  smart<TDib> SaveLines(const smart<TDib> source, int threshold, string filename);*/

  Line2DStruct *getLines();
  int getNumLines();
  int getNumSelectedLines();
  // Returns the subpixel position of the corner at pixel (px,py)
  void getCorner(int px, int py, float *x, float *y);
  void getLine(int n, int *x1, int *y1, int *x2, int *y2);
  void getLine(int n, float *x1, float *y1, float *x2, float *y2);
  void ClearLines();
  void ClearSelectedLines();
  void DrawLines(smart<TDib> dest);
  void DrawCorners(smart<TDib> dest);
  void FindLinesYX(smart<TDib> dest);
  void FindLinesXY(smart<TDib> dest);
  smart<TDib> FindAllLines(smart<TDib> src, int threshold);
  //smart<TDib> FindAllLines(smart<TDib> src, int threshold, int x1, int y1, int x2, int y2);
  void AddSelectedLine(int x1, int y1, int x2, int y2);
  
  // Corner-handling routines
  void clearCorners();
  int getNumCorners();
  Corner *getCorners();
  void getCorner(int n, Corner &c);
  bool addCorner(Corner c);
  
  // Tina-related functions
  // Draw the edges over a TDib.
  void DrawEdges(smart<TDib> dest, Tina::Imrect * edgerect, bool AddEdgesToo);
  // Collects all the corners of edgerect into the global Corners array
  void CollectCorners(Tina::Imrect *edgerect, int margin );
  // Runs the canny filter
  smart<TDib> Canny(smart<TDib> src, bool AddEdgesToo );
  //void FindCorners(smart<TDib> src);
  smart<TDib> FindCorners(smart<TDib> src, int margin = 0);
  //smart<TDib> FindCorners(smart<TDib> src, int margin );
  // Finds all the lines using the canny filter from tina
  smart<TDib> FindAllLinesWCanny(smart<TDib> src);
  // Match two images, returns the number of matches and fills up the "matches" array
  //int MatchImages(smart<TDib> img1, smart<TDib> img2, SVDMatch::MatchPair *matches, int MaxMatches);
  // Same as above, but returns the corners too.
  //int MatchImages(smart<TDib> img1, smart<TDib> img2, SVDMatch::MatchPair *matches, int MaxMatches, Corner *corners1, Corner *corners2);
  // Extracts chains of line segments from img
  std::vector<LaserLines::Line> ExtractChains(smart<TDib> img, float LineBreakThreshold , unsigned int MinLineSize );
  // Extracts chains of line segments from img, additionally, it uses an array of corners to extract the chains
  std::vector<LaserLines::Line> ExtractChains(smart<TDib> img, Corner *corners, int nc, 
  				float LineBreakThreshold , int FuseThreshold , unsigned int MinLineSize );
  // Extracts chains of line segments from img, it calculates the corners using FindCorners and calls the previous function to produce the lines
  std::vector<LaserLines::Line> ExtractChainsNCorners(smart<TDib> img, float LineBreakThreshold = 1.0f, int FuseThreshold = 9, unsigned int MinLineSize = 20);
  //std::vector<LaserLines::Line> ExtractChainsNCorners(smart<TDib> img, float LineBreakThreshold , int FuseThreshold , unsigned int MinLineSize );
  // Cuts lines that are close to the borders of the image and eliminates all lines that are too close to being horizontal.
  void FilterLinesForEpipolarMatch( std::vector<LaserLines::Line> &Lines, double xmargin = 20, double ymargin = 30 ); 
  //void FilterLinesForEpipolarMatch( std::vector<LaserLines::Line> &Lines, double xmargin , double ymargin  ); 

}

#endif


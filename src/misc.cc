#include "misc.h"
#include <iostream>
#include <math.h>

// Short range data for Mega-D
//				 10   20   30   40   50   60   70   80   90  100  110  120  130  140 cms
int srXOffs[] = { -80, -40, -20, -27, -23, -12, -13, -10, -11, -8,  -8,  -8,  -7,  -7 };
int srNDisp[] = {  64,  64,  64,  16,  16,  16,  16,  16,  16, 16,  16,  16,  16,  16 };

// Long range data  5   6   7   8   9  10  11  12  13  14  15  16  17  18  19  20 bricks
//				100 120 140 160 180 200 220 240 260 280 300 320 340 360 380 400 cms
int lrXOffs[] = {   3,  3,  7,  7,  8,  8, 10, 11, 12, 13, 14, 15, 15, 16, 16, 16 };
// All NDisp's are 16's

// Returns the interpolated value that corresponds to x between the interval [x1, x2]
// The value at x1 is val1 and the value at x2 is val2.
// The formula used is:
// result = val1 * ((x2 - x) / (x2 - x1)) + val2 * ((x - x1) / (x2 - x1))  
float interpolate(float x, float x1, float val1, float x2, float val2) {
  return ( val1 * ((x2 - x) / (x2 - x1)) + val2 * ((x - x1) / (x2 - x1)) );
}

// This function maps the data in data[] to the range [0.0,..,1.0] and returns the
// corresponding value for an arbitrary position within this range.
// 0 <= x <= 1 is the index into the array data of length 'size'
float interpolate(float x, int *data, int size) {
  int iidx1, iidx2;
  float i, idx1, idx2, val1, val2;
  if (x > 1.0 || x < 0.0) std::cerr << "x out of range: " <<  x << "\n";
  i = x * (size - 1); // Map range [0,1] into [0, data.length - 1]
  idx1 = floor(i);
  idx2 = ceil(i);
  iidx1 = (int )rint(idx1);
  iidx2 = (int )rint(idx2);
    
  if (idx1 == idx2) return data[iidx1];
    
  val1 = data[ iidx1 ];        
  val2 = data[ iidx2 ];       

  // Interpolate and return the value.
  return interpolate(i, idx1,val1, idx2,val2);
}

void setSVSParamsForDistance(svsSP *sp, int milimeters) {
  /* For greater lightness: */  
  //sp->decimation = 2;
  //sp->binning = 2; 
  sp->corrxsize = 11;
  sp->corrysize = 11;
  
  // The threshold may be adjusted at discretion
  sp->thresh = 10;
  float idx;
  
  if (milimeters <= 1000) {
    idx = (float )(milimeters)/(1000 - 100);
    sp->ndisp = (int )( interpolate( idx, srNDisp, 14 ) );
    sp->offx = (int )( interpolate( idx, srXOffs, 14 ) );
  } else {
    idx = (float )(milimeters)/(4000 - 1000);
    sp->offx = (int )( interpolate( idx, lrXOffs, 16 ) );
    sp->ndisp = 16;
  }
}


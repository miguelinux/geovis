#ifndef __Susan
#define __Susan

#include "smart.h"
#include "dib.h"
#include "matrix.h"

namespace Susan {

enum location_type { flat,corner,edge };

extern int threshold_t;
extern int threshold_edges_g;
extern int threshold_corners_g;

typedef ::basic_matrix<unsigned short int> matrix;

struct Mask {
  int size;
  struct Pair {
    int y,x;
  } *pair;
  
  int x(int i) const {
    return pair[i].x;
  }
  int y(int i) const {
    return pair[i].y;
  }
};

extern const Mask circular_mask;
extern const Mask square_mask;

int usan_by_pixel(const smart<matrix> source,int x,int y);
smart<matrix> usan_matrix(const smart<matrix> source);

smart<matrix> edge_response_matrix(const smart<matrix> source);
smart<matrix> corner_response_matrix(const smart<matrix> source);
smart<matrix> corner_response_matrix(const smart<matrix> source, int x1, int y1, int x2, int y2);

int centroid_distance(
  const smart<matrix> source,int x,int y);

bool is_susan(const smart<matrix> source,int x0,int y0,int tolerance);
smart<matrix> susan_matrix(const smart<matrix> source,int tolerance);

smart<TDib> toDib(const smart<matrix> source);
smart<matrix> toMatrix(const smart<TDib> source);

void splitRGB(const smart<TDib> source,
  bool wRed,bool wGreen,bool wBlue,
  smart<matrix> &mBlue,smart<matrix> &mGreen,smart<matrix> &mRed);

}//namespace Susan

#endif

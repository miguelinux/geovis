#include "susan.h"
#include "dib.h"

namespace Susan {

smart<TDib> toDib(const smart<matrix> source) {
  if( source.is_null() || source->empty() )
    return 0;
  int w= source->cols();
  int h= source->rows();

  smart<TDib> result= new TDib(w,h);
  TDib::TPixels Pixels= result->get_pixels();

  for(int i=0;i<h;i++)
    for(int j=0;j<w;j++) {
      int level= (*source)[i][j];
      Pixels[i][j]= ColorRGB(level,level,level);
    }
  return result;
}

smart<matrix> toMatrix(const smart<TDib> source) {
  if( source.is_null() )
    return 0;

  int w= source->get_width();
  int h= source->get_height();
  TDib::TPixels Pixels= source->get_pixels();
  smart<matrix> result;
  result= new matrix(w,h);
  for(int i=0;i<h;i++)
    for(int j=0;j<w;j++)
      (*result)[i][j]= Pixels[i][j].intensity();
  return result;
}

void splitRGB(const smart<TDib> source,
  bool wRed,bool wGreen,bool wBlue,
  smart<matrix> &mRed,smart<matrix> &mGreen,smart<matrix> &mBlue) {
  if( source.is_null() )
    return;

  int w= source->get_width();
  int h= source->get_height();

  if(wRed)
    mRed= new matrix(w,h);
  if(wGreen)
    mGreen= new matrix(w,h);
  if(wBlue)
    mBlue= new matrix(w,h);

  TDib::TPixels Pixels= source->get_pixels();

  if( wRed && wGreen && wBlue)
    for(int i=0;i<h;i++)
      for(int j=0;j<w;j++) {
        (*mRed)[i][j]= Pixels[i][j].red;
        (*mGreen)[i][j]= Pixels[i][j].green;
        (*mBlue)[i][j]= Pixels[i][j].blue;
      }
  else
  if( wRed && wGreen && !wBlue)
    for(int i=0;i<h;i++)
      for(int j=0;j<w;j++) {
        (*mRed)[i][j]= Pixels[i][j].red;
        (*mGreen)[i][j]= Pixels[i][j].green;
      }
  else
  if( wRed && !wGreen && wBlue)
    for(int i=0;i<h;i++)
      for(int j=0;j<w;j++) {
        (*mRed)[i][j]= Pixels[i][j].red;
        (*mBlue)[i][j]= Pixels[i][j].blue;
      }
  else
  if( wRed && !wGreen && !wBlue)
    for(int i=0;i<h;i++)
      for(int j=0;j<w;j++) {
        (*mRed)[i][j]= Pixels[i][j].red;
      }
  else
  if( !wRed && wGreen && wBlue)
    for(int i=0;i<h;i++)
      for(int j=0;j<w;j++) {
        (*mGreen)[i][j]= Pixels[i][j].green;
        (*mBlue)[i][j]= Pixels[i][j].blue;
      }
  else
  if( !wRed && wGreen && !wBlue)
    for(int i=0;i<h;i++)
      for(int j=0;j<w;j++) {
        (*mGreen)[i][j]= Pixels[i][j].green;
      }
  else
  if( !wRed && !wGreen && wBlue)
    for(int i=0;i<h;i++)
      for(int j=0;j<w;j++) {
        (*mBlue)[i][j]= Pixels[i][j].blue;
      }
}

int threshold_t=27;
int threshold_edges_g=27;
int threshold_corners_g=18;

Mask::Pair circular_mask_pairs[]= {
                    {-3,-1},{-3,0},{-3,1},
            {-2,-2},{-2,-1},{-2,0},{-2,1},{-2,2},
    {-1,-3},{-1,-2},{-1,-1},{-1,0},{-1,1},{-1,2},{-1,3},
    { 0,-3},{ 0,-2},{ 0,-1},{ 0,0},{ 0,1},{ 0,2},{ 0,3},
    { 1,-3},{ 1,-2},{ 1,-1},{ 1,0},{ 1,1},{ 1,2},{ 1,3},
            { 2,-2},{ 2,-1},{ 2,0},{ 2,1},{ 2,2},
                    { 3,-1},{ 3,0},{ 3,1}
};
	

const Mask circular_mask= {
  37,circular_mask_pairs
};

Mask::Pair square_mask_pairs[]= {
    {-2,-2},{-2,-1},{-2,0},{-2,1},{-2,2},
    {-1,-2},{-1,-1},{-1,0},{-1,1},{-1,2},
    { 0,-2},{ 0,-1},{ 0,0},{ 0,1},{ 0,2},
    { 1,-2},{ 1,-1},{ 1,0},{ 1,1},{ 1,2},
    { 2,-2},{ 2,-1},{ 2,0},{ 2,1},{ 2,2}
};

const Mask square_mask= {
  25,square_mask_pairs
};

bool c(int compare,int reference) {
  return abs(compare - reference) < threshold_t;
}

int usan_by_pixel(const smart<matrix> source,int x0,int y0) {
  if(x0==256 && y0==50)
    x0=256, y0=50;
  if( y0<0 || y0 >= source->rows() || x0<0 || x0 >= source->cols() )
    return circular_mask.size;
  int usan=0;
  int reference= (*source)[y0][x0];
  for(int i=0;i<circular_mask.size;i++) {
    int y= y0 + circular_mask.y(i);
    int x= x0 + circular_mask.x(i);
    if( x>=0 && y>=0 && x<source->cols() && y<source->rows() ) {
      int compare= (*source)[y][x];
      if( c(compare,reference) )
        usan++;
    }
  }
  return usan;
}

smart<matrix> usan_matrix(const smart<matrix> source) {
  int cols_n= source->cols();
  int rows_n= source->rows();
  smart<matrix> result= new matrix(cols_n,rows_n);
  for(int y=0; y<rows_n;y++)
    for(int x=0; x<cols_n;x++)
      (*result)[y][x]= usan_by_pixel(source,x,y);
  return result;
}

smart<matrix> edge_response_matrix(const smart<matrix> source) {
  smart<matrix> usans= usan_matrix(source);
  int cols_n= usans->cols();
  int rows_n= usans->rows();
  smart<matrix> result= new matrix(cols_n,rows_n);
  for(int y=0; y<rows_n;y++)
    for(int x=0; x<cols_n;x++) {
      int d= threshold_edges_g - (*usans)[y][x];
      (*result)[y][x]= d>0 ? d : 0;
    }
  return result;
}

smart<matrix> corner_response_matrix(const smart<matrix> source) {
  smart<matrix> usans= usan_matrix(source);
  int cols_n= usans->cols();
  int rows_n= usans->rows();
  smart<matrix> result= new matrix(cols_n,rows_n);
  for(int y=0; y<rows_n;y++)
    for(int x=0; x<cols_n;x++) {
      int response;
      int d= threshold_corners_g - (*usans)[y][x];
      response= d>0 ? d : 0;

      if(response != 0)
        /*if( centroid_distance(source,x,y) < 1.5)
          response= 0;*/
        if (centroid_distance(source,x,y) < 2) 
          response = 0;

      (*result)[y][x]= response;
    }
  return result;
}

smart<matrix> corner_response_matrix(const smart<matrix> source, int x1, int y1, int x2, int y2) {
  smart<matrix> usans = usan_matrix(source);
  int cols_n= usans->cols();
  int rows_n= usans->rows();
  smart<matrix> result= new matrix(cols_n,rows_n);
  for(int y = y1; y <= y2; y++)
    for(int x = x1; x < x2; x++) {
      int response;
      int d= threshold_corners_g - (*usans)[y][x];
      response= d>0 ? d : 0;

      if(response != 0)
        /*if( centroid_distance(source,x,y) < 1.5)
          response= 0;*/
        if (centroid_distance(source,x,y) < 2) 
          response = 0;

      (*result)[y][x]= response;
    }
  return result;
}

// Returns the square of the real centroid distance as an integer
int centroid_distance(
  const smart<matrix> source,int x0,int y0) {
  if( y0<0 || y0 >= source->rows() || x0<0 || x0 >= source->cols() )
    return false;
  int reference= (*source)[y0][x0];
  float sx=0,sy=0,s=0;
  for(int i=0;i<circular_mask.size;i++) {
    int y= y0 + circular_mask.y(i);
    int x= x0 + circular_mask.x(i);
    if( x>=0 && y>=0 && x<source->cols() && y<source->rows() ) {
      int compare= (*source)[y][x];
      if( c(compare,reference) ) {
        s++;
        sy+= circular_mask.y(i);
        sx+= circular_mask.x(i);
      }
    }
  }
  sx /= s;
  sy /= s;
  //float result= (float)( sqrt(sx*sx + sy*sy) );
  //return result;
  return (int )(sx*sx + sy*sy);
}

bool is_susan(const smart<matrix> source,int x0,int y0,int tolerance) {
  const Mask &mask= square_mask;
  if( y0<0 || y0 >= source->rows() || x0<0 || x0 >= source->cols() )
    return false;
  int count=0;
  int usan= (*source)[y0][x0];
  for(int i=0;i<mask.size;i++) {
    int y= y0 + mask.y(i);
    int x= x0 + mask.x(i);
    if( x>=0 && y>=0 && x<source->cols() && y<source->rows() )
      if( usan >= (*source)[y][x] )
        count++;
  }
  return count >= tolerance;
}

smart<matrix> susan_matrix(const smart<matrix> source,int tolerance) {
  int cols_n= source->cols();
  int rows_n= source->rows();
  smart<matrix> result= new matrix(cols_n,rows_n);
  for(int y=0; y<rows_n;y++)
    for(int x=0; x<cols_n;x++)
      (*result)[y][x]= is_susan(source,x,y,tolerance) ? (*source)[y][x] : 0;
  return result;
}

}//namespace Susan


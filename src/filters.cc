#include <math.h>
#include <vector>
#include <string.h>
#include <stdio.h>
#include "filters.h"
#include "susan.h"
#include "G410.h"

#include "mike.h"

namespace Filter {

int Num2DLines, NumSelectedLines;
// Number of lines, 2 points in each line, 2 scalars for each point.
//int Lines2D[MAX_LINES][2][2];
Line2DStruct Lines2D[MAX_LINES];
int LinesSelected[MAX_LINES_SELECTED][2][2];  

int NumCorners;
Corner Corners[MAX_CORNERS];

smart<TDib> Average(const smart<TDib> source) {
  int width= source->get_width();
  int height= source->get_height();
  smart<TDib> result= new TDib(width,height);
  TDib::TPixels pix= source->get_pixels();
  TDib::TPixels pix2= result->get_pixels();
  
  for (register int y= 1; y<height-1; y++)
    for (register int x=1; x<width-1; x++) {
      int value;
      value=
        pix[y-1][x-1].red + pix[y-1][x].red + pix[y-1][x+1].red +
        pix[y  ][x-1].red + pix[y  ][x].red + pix[y  ][x+1].red +
        pix[y+1][x-1].red + pix[y+1][x].red + pix[y+1][x+1].red;
      pix2[y][x].red= value/9;

      value=
        pix[y-1][x-1].green + pix[y-1][x].green + pix[y-1][x+1].green +
        pix[y  ][x-1].green + pix[y  ][x].green + pix[y  ][x+1].green +
        pix[y+1][x-1].green + pix[y+1][x].green + pix[y+1][x+1].green;
      pix2[y][x].green= value/9;

      value=
        pix[y-1][x-1].blue + pix[y-1][x].blue + pix[y-1][x+1].blue +
        pix[y  ][x-1].blue + pix[y  ][x].blue + pix[y  ][x+1].blue +
        pix[y+1][x-1].blue + pix[y+1][x].blue + pix[y+1][x+1].blue;
      pix2[y][x].blue= value/9;

    }
  return result;
}


void int9_sort(int sort[9]) {
  const int N= 9;
  int min;
  for(register int i=0; i<N;i++) {
    min= i;
    for(register int j= i+1; j<N; j++)
      if( sort[j] < sort[min] )
        min= j;
    int temp;
    temp= sort[min];
    sort[min]= sort[i];
    sort[i]= temp;
  }
}

smart<TDib> Median(const smart<TDib> source) {
  int width= source->get_width();
  int height= source->get_height();
  smart<TDib> result= new TDib(width,height);
  TDib::TPixels pix= source->get_pixels();
  TDib::TPixels pix2= result->get_pixels();
  int sort[9];
  for(register int y= 1; y<height-1; y++)
    for(register int x=1; x<width-1; x++) {
      sort[0]= pix[y-1][x-1].red;
      sort[1]= pix[y-1][x].red;
      sort[2]= pix[y-1][x+1].red;
      sort[3]= pix[y  ][x-1].red;
      sort[4]= pix[y  ][x].red;
      sort[5]= pix[y  ][x+1].red;
      sort[6]= pix[y+1][x-1].red;
      sort[7]= pix[y+1][x].red;
      sort[8]= pix[y+1][x+1].red;
      int9_sort(sort);
      pix2[y][x].red= sort[4];

      sort[0]= pix[y-1][x-1].green;
      sort[1]= pix[y-1][x].green;
      sort[2]= pix[y-1][x+1].green;
      sort[3]= pix[y  ][x-1].green;
      sort[4]= pix[y  ][x].green;
      sort[5]= pix[y  ][x+1].green;
      sort[6]= pix[y+1][x-1].green;
      sort[7]= pix[y+1][x].green;
      sort[8]= pix[y+1][x+1].green;
      int9_sort(sort);
      pix2[y][x].green= sort[4];

      sort[0]= pix[y-1][x-1].blue;
      sort[1]= pix[y-1][x].blue;
      sort[2]= pix[y-1][x+1].blue;
      sort[3]= pix[y  ][x-1].blue;
      sort[4]= pix[y  ][x].blue;
      sort[5]= pix[y  ][x+1].blue;
      sort[6]= pix[y+1][x-1].blue;
      sort[7]= pix[y+1][x].blue;
      sort[8]= pix[y+1][x+1].blue;
      int9_sort(sort);
      pix2[y][x].blue= sort[4];
    }
  return result;
}

smart<TDib> Intensity(const smart<TDib> source) {
  int width= source->get_width();
  int height= source->get_height();
  smart<TDib> result= new TDib(width,height);
  TDib::TPixels pix= source->get_pixels();
  TDib::TPixels pix2= result->get_pixels();
  for(register int y= 0; y<height; y++)
    for(register int x=0; x<width; x++) {
      int Y= pix[y][x].intensity();
      pix2[y][x]= ColorRGB(Y,Y,Y);
    }
  return result;
}

smart<TDib> Norm(const smart<TDib> source) {
  int width= source->get_width();
  int height= source->get_height();
  smart<TDib> result= new TDib(width,height);
  TDib::TPixels pix= source->get_pixels();
  TDib::TPixels pix2= result->get_pixels();
  for(register int y= 0; y<height; y++)
    for(register int x=0; x<width; x++) {
      ColorRGB rgb= pix[y][x];
      int Y= rgb.red*rgb.red + rgb.green*rgb.green + rgb.blue*rgb.blue;
      Y= (int)( sqrt(Y)/sqrt(3) );
      pix2[y][x]= ColorRGB(Y,Y,Y);
    }
  return result;
}

smart<TDib> Sobel(const smart<TDib> source,int tolerance,ColorRGB bg) {
  int width= source->get_width();
  int height= source->get_height();
  smart<TDib> result= new TDib(width,height);
  TDib::TPixels pix= source->get_pixels();
  TDib::TPixels pix2= result->get_pixels();
  int
    pixelHR, pixelVR, pixelR,
    pixelHG, pixelVG, pixelG,
    pixelHB, pixelVB, pixelB;
    
  for(register int y= 1; y<height-1; y++)
    for(register int x=1; x<width-1; x++) {
      pixelHR=
        pix[y+1][x-1].red - pix[y-1][x-1].red +
      ((pix[y+1][x  ].red - pix[y-1][x  ].red) << 1) +
        pix[y+1][x+1].red - pix[y-1][x+1].red;
      pixelHR= abs(pixelHR >> 2);

      pixelVR=
        pix[y-1][x+1].red - pix[y-1][x-1].red +
      ((pix[y  ][x+1].red - pix[y  ][x-1].red) << 1) +
        pix[y+1][x+1].red - pix[y+1][x-1].red;
      pixelVR= abs(pixelVR >> 2);

      pixelR= max(pixelHR,pixelVR);

      pixelHG=
        pix[y+1][x-1].green - pix[y-1][x-1].green +
      ((pix[y+1][x  ].green - pix[y-1][x  ].green) << 1) +
        pix[y+1][x+1].green - pix[y-1][x+1].green;
      pixelHG= abs(pixelHG >> 2);

      pixelVG=
        pix[y-1][x+1].green - pix[y-1][x-1].green +
      ((pix[y  ][x+1].green - pix[y  ][x-1].green) << 1) +
        pix[y+1][x+1].green - pix[y+1][x-1].green;
      pixelVG= abs(pixelVG >> 2);

      pixelG= max(pixelHG,pixelVG);

      pixelHB=
        pix[y+1][x-1].blue - pix[y-1][x-1].blue +
      ((pix[y+1][x  ].blue - pix[y-1][x  ].blue) << 1) +
        pix[y+1][x+1].blue - pix[y-1][x+1].blue;
      pixelHB= abs(pixelHB >> 2);

      pixelVB=
        pix[y-1][x+1].blue - pix[y-1][x-1].blue +
      ((pix[y  ][x+1].blue - pix[y  ][x-1].blue) << 1) +
        pix[y+1][x+1].blue - pix[y+1][x-1].blue;
      pixelVB= abs(pixelVB >> 2);

      pixelB= max(pixelHB,pixelVB);
      int gray= max(pixelR, max(pixelG,pixelB) );
      if(gray >= tolerance)
        pix2[y][x]= ColorRGB(255,255,255);
      else
        pix2[y][x]= ColorRGB(0,0,0);
    }
  return result;
}

smart<TDib> SobelGray(const smart<TDib> source,int tolerance) {
  int width = source->get_width();
  int height = source->get_height();
  smart<TDib> result= new TDib(width,height);
  TDib::TPixels pix= source->get_pixels();
  TDib::TPixels pix2= result->get_pixels();
  int pixelHR, pixelVR, pixelR;
    
  for(register int y= 1; y<height-1; y++)
    for(register int x=1; x<width-1; x++) {
      pixelHR=
        pix[y+1][x-1].red - pix[y-1][x-1].red +
      ((pix[y+1][x  ].red - pix[y-1][x  ].red) << 1) +
        pix[y+1][x+1].red - pix[y-1][x+1].red;
      pixelHR= abs(pixelHR >> 2);

      pixelVR=
        pix[y-1][x+1].red - pix[y-1][x-1].red +
      ((pix[y  ][x+1].red - pix[y  ][x-1].red) << 1) +
        pix[y+1][x+1].red - pix[y+1][x-1].red;
      pixelVR= abs(pixelVR >> 2);

      pixelR= max(pixelHR,pixelVR);

      if(pixelR >= tolerance)
        pix2[y][x]= ColorRGB(255,255,255);
      else
        pix2[y][x]= ColorRGB(0,0,0);
    }
  return result;
}

smart<TDib> Laplace(const smart<TDib> source) {
  int width= source->get_width();
  int height= source->get_height();
  smart<TDib> result= new TDib(width,height);
  TDib::TPixels pix= source->get_pixels();
  TDib::TPixels pix2= result->get_pixels();
  
  for(register int y= 1; y<height-1; y++)
    for(register int x=1; x<width-1; x++) {
      int value;

      value=
        	              - pix[y-1][x].red
        - pix[y  ][x-1].red + 4*pix[y  ][x].red - pix[y  ][x+1].red +
        			      - pix[y+1][x].red;
      pix2[y][x].red= 255-abs(value/4);

      value=
        	                - pix[y-1][x].green
        - pix[y  ][x-1].green + 4*pix[y  ][x].green - pix[y  ][x+1].green +
        			        - pix[y+1][x].green;
      pix2[y][x].green= 255-abs(value/4);

      value=
        	               - pix[y-1][x].blue
        - pix[y  ][x-1].blue + 4*pix[y  ][x].blue - pix[y  ][x+1].blue +
        			       - pix[y+1][x].blue;
      pix2[y][x].blue= 255-abs(value/4);

    }
  return result;
}

// Adds a line to the list
void addLineToList(float x1, float y1, float x2, float y2) {
  if (Num2DLines < MAX_LINES) {    
    Lines2D[Num2DLines].x1 = x1;
    Lines2D[Num2DLines].y1 = y1;
    
    Lines2D[Num2DLines].x2 = x2;
    Lines2D[Num2DLines].y2 = y2;
    /*Lines2D[Num2DLines][0][0] = x1;
    Lines2D[Num2DLines][0][1] = y1;
    
    Lines2D[Num2DLines][1][0] = x2;
    Lines2D[Num2DLines][1][1] = y2;*/
    Num2DLines++;
  }
}

// Returns the subpixel position of the corner at pixel (px,py)
void getCorner(int px, int py, float *x, float *y) {
  for (register int i = 0; i < Num2DLines; i++) {
    *x = Lines2D[i].x1;
    *y = Lines2D[i].y1;    
    if ( (int )(*x) == px && (int )(*y) == py ) return;
    
    *x = Lines2D[i].x2;
    *y = Lines2D[i].y2;
    if ( (int )(*x) == px && (int )(*y) == py ) return;
  }
  *x = *y = -1;
}
  
Line2DStruct *getLines() { return Lines2D; }
int getNumLines() { return Num2DLines; }
int getNumSelectedLines() { return NumSelectedLines; }

void getLine(int n, int *x1, int *y1, int *x2, int *y2) {
  *x1 = (int )Lines2D[n].x1;
  *y1 = (int )Lines2D[n].y1;
  
  *x2 = (int )Lines2D[n].x2;
  *y2 = (int )Lines2D[n].y2;
  /*
  *x1 = Lines2D[n][0][0];
  *y1 = Lines2D[n][0][1];
  
  *x2 = Lines2D[n][1][0];
  *y2 = Lines2D[n][1][1]; */
}

void getLine(int n, float *x1, float *y1, float *x2, float *y2) {
  *x1 = (int )Lines2D[n].x1;
  *y1 = (int )Lines2D[n].y1;
  
  *x2 = (int )Lines2D[n].x2;
  *y2 = (int )Lines2D[n].y2;
  /*
  *x1 = Lines2D[n][0][0];
  *y1 = Lines2D[n][0][1];
  
  *x2 = Lines2D[n][1][0];
  *y2 = Lines2D[n][1][1]; */
}

void ClearLines() {
  Num2DLines = 0;  
}

void ClearSelectedLines() {
  NumSelectedLines = 0;
}

void DrawLines(smart<TDib> dest) {
  int x1,y1, x2,y2,i,j;
  ColorRGB green(255,0,0), cyan(255,128,0);
  //bool Flag;
  int dx1,dy1, dx2,dy2;
  int bestdx1 = 1000, bestdy1 = 1000, bestdx2 = 1000, bestdy2 = 1000, bestidx = -1;
  int bx1,by1, bx2,by2;
  
  for (i = 0; i < Num2DLines; i++) {
    x1 = (int )Lines2D[i].x1;
    y1 = (int )Lines2D[i].y1;
    
    x2 = (int )Lines2D[i].x2;
    y2 = (int )Lines2D[i].y2;
    
    dest->line(x1,y1, x2,y2, green);
  }  
  
  for (j = 0; j < NumSelectedLines; j++) {
    bestidx = -1;
    bestdx1 = 1000; bestdy1 = 1000;
    bestdx2 = 1000; bestdy2 = 1000;
    bx1 = -1; by1 = -1;
    bx2 = -1; by2 = -1;
    for (i = 0; i < Num2DLines; i++) {
      x1 = (int )Lines2D[i].x1;
      y1 = (int )Lines2D[i].y1;    
      
      x2 = (int )Lines2D[i].x2;
      y2 = (int )Lines2D[i].y2;
    
      dx1 = abs(LinesSelected[j][0][0] - x1);
      dy1 = abs(LinesSelected[j][0][1] - y1);
      
      dx2 = abs(LinesSelected[j][1][0] - x2);
      dy2 = abs(LinesSelected[j][1][1] - y2);
      if (dx1 < bestdx1 && dy1 < bestdy1 && 
      	dx2 < bestdx2 && dy2 < bestdy2) {
        bx1 = x1; by1 = y1;
        bx2 = x2; by2 = y2;
        bestdx1 = dx1; bestdy1 = dy1;
        bestdx2 = dx2; bestdy2 = dy2;
        bestidx = i;
      }       
    } // for i
    // Update best current match for line j
    if (bestidx != -1) {
      //cerr << "Best match: (" << bx1 << ", " << by1 << ") (" << bx2 << ", " << by2 << ")\n";
      LinesSelected[j][0][0] = bx1;
      LinesSelected[j][0][1] = by1;
        
      LinesSelected[j][1][0] = bx2;
      LinesSelected[j][1][1] = by2;
    }
    // Draw best matching line for current j
    dest->line(LinesSelected[j][0][0], LinesSelected[j][0][1], 
    		   LinesSelected[j][1][0], LinesSelected[j][1][1], cyan);
  }
}

void AddSelectedLine(int x1, int y1, int x2, int y2) {
  if (NumSelectedLines < MAX_LINES_SELECTED) {
    LinesSelected[NumSelectedLines][0][0] = x1;
    LinesSelected[NumSelectedLines][0][1] = y1;
  
    LinesSelected[NumSelectedLines][1][0] = x2;
    LinesSelected[NumSelectedLines][1][1] = y2;
    NumSelectedLines++;
  }
}

void clearCorners() { NumCorners = 0; }

int getNumCorners() { return NumCorners; }

Corner *getCorners() { return Corners; }

void getCorner(int n, Corner &c) {
  if (n >= 0 && n < NumCorners)
    c = Corners[n];
  else {
    c.x = c.y = -1;
  }
}

bool addCorner(Corner c) {
  if (NumCorners < MAX_CORNERS) {
    Corners[NumCorners++] = c;
    return true;
  } else 
    return false;
}
  
void DrawCorners(smart<TDib> dest) {
  int x1,y1, x2,y2;
  TDib::TPixels pix = dest->get_pixels();
  for (int i = 0; i < Num2DLines; i++) {
    //cerr << "(" << Lines2D[i].x1 << ", " << Lines2D[i].y1 << ") - (" << Lines2D[i].x2 << ", " << Lines2D[i].y2 << ")" << endl;
    x1 = (int )Lines2D[i].x1;
    y1 = (int )Lines2D[i].y1;
    pix[y1][x1].green = 0x0FF;
    
    x2 = (int )Lines2D[i].x2;
    y2 = (int )Lines2D[i].y2;
    pix[y2][x2].green = 0x0FF;
  }
}

clifford cuat(ColorRGB rgb) {
  clifford result;
  result[0]= 1;
  result[1]= rgb.red;
  result[2]= rgb.green;
  result[3]= rgb.blue;
  return result;
}

bool is_gray(ColorRGB color) {
  int r,g,b,sum;
  float dot_product;
  r= color.red;
  g= color.green;
  b= color.blue;
  sum= r+g+b;
  dot_product= (float)(sum*sum)/(r*r + g*g +b*b);
  const float delta= 0.002;
  return dot_product>(3-delta) && dot_product<(3+delta);
}

smart<TDib> SangwineSobel(const smart<TDib> source) {
  int width= source->get_width();
  int height= source->get_height();
  smart<TDib> result= new TDib(width,height);
  TDib::TPixels pix= source->get_pixels();
  TDib::TPixels pix2= result->get_pixels();

  clifford R;
  R[0]= 1/sqrt(6)*cos(M_PI/4);
  R[1]= R[2]= R[3]= 1/sqrt(18)*sin(M_PI/4);
  clifford tildeR= (!R);
  clifford bar_gv, bar_gh, f1, f2;
  int tolerance = 30;
  ColorRGB bg(255,255,255);
  for(register int y= 1; y<height-1; y++)
    for(register int x= 1; x<width-1; x++){
      if( is_gray(pix[y][x]) ) {
        // à la Sobel
        int pixelHR=
          pix[y+1][x-1].red - pix[y-1][x-1].red +
       2*(pix[y+1][x  ].red - pix[y-1][x  ].red) +
          pix[y+1][x+1].red - pix[y-1][x+1].red;
        pixelHR= abs(pixelHR/4);

        int pixelVR=
          pix[y-1][x+1].red - pix[y-1][x-1].red +
       2*(pix[y  ][x+1].red - pix[y  ][x-1].red) +
          pix[y+1][x+1].red - pix[y+1][x-1].red;
        pixelVR= abs(pixelVR/4);

        int pixelR= max(pixelHR,pixelVR);

        int pixelHG=
          pix[y+1][x-1].green - pix[y-1][x-1].green +
       2*(pix[y+1][x  ].green - pix[y-1][x  ].green) +
          pix[y+1][x+1].green - pix[y-1][x+1].green;
        pixelHG= abs(pixelHG/4);

        int pixelVG=
          pix[y-1][x+1].green - pix[y-1][x-1].green +
       2*(pix[y  ][x+1].green - pix[y  ][x-1].green) +
          pix[y+1][x+1].green - pix[y+1][x-1].green;
        pixelVG= abs(pixelVG/4);

        int pixelG= max(pixelHG,pixelVG);

        int pixelHB=
          pix[y+1][x-1].blue - pix[y-1][x-1].blue +
       2*(pix[y+1][x  ].blue - pix[y-1][x  ].blue) +
          pix[y+1][x+1].blue - pix[y-1][x+1].blue;
        pixelHB= abs(pixelHB/4);

        int pixelVB=
          pix[y-1][x+1].blue - pix[y-1][x-1].blue +
       2*(pix[y  ][x+1].blue - pix[y  ][x-1].blue) +
          pix[y+1][x+1].blue - pix[y+1][x-1].blue;
        pixelVB= abs(pixelVB/4);

        int pixelB= max(pixelHB,pixelVB);
        int gray= max(pixelR, max(pixelG,pixelB) );
        if(gray >= tolerance)
          pix2[y][x]= pix[y][x];
        else
          pix2[y][x]= bg;
      }//if
      else {
        //à la Sangwine
        f1= cuat(pix[y-1][x-1]) + cuat(pix[y-1][x]) + cuat(pix[y-1][x+1]);
        f2= cuat(pix[y+1][x-1]) + cuat(pix[y+1][x]) + cuat(pix[y+1][x+1]);
        bar_gv= tildeR*f1*R + R*f2*tildeR;

        f1= cuat(pix[y-1][x-1]) + cuat(pix[y][x-1]) + cuat(pix[y+1][x-1]);
        f2= cuat(pix[y-1][x+1]) + cuat(pix[y][x+1]) + cuat(pix[y+1][x+1]);
        bar_gh= tildeR*f1*R + R*f2*tildeR;

        pix2[y][x].red=   (unsigned char)(bar_gv[1] > bar_gh[1] ? bar_gv[1] : bar_gh[1]);
        pix2[y][x].green= (unsigned char)(bar_gv[2] > bar_gh[2] ? bar_gv[2] : bar_gh[2]);
        pix2[y][x].blue=  (unsigned char)(bar_gv[3] > bar_gh[3] ? bar_gv[3] : bar_gh[3]);

        if( is_gray(pix2[y][x]) )
          pix2[y][x]= ColorRGB(255,255,255);

      }//else
    }//for  
  return result;
}

smart<TDib> Sangwine(const smart<TDib> source) {
  int width= source->get_width();
  int height= source->get_height();
  smart<TDib> result= new TDib(width,height);
  TDib::TPixels pix= source->get_pixels();
  TDib::TPixels pix2= result->get_pixels();
  clifford R;
  R[0]= 1/sqrt(6)*cos(M_PI/4);
  R[1]= R[2]= R[3]= 1/sqrt(18)*sin(M_PI/4);
  clifford tildeR= (!R);
  clifford bar_gv, bar_gh, f1, f2;
  for(register int y= 1; y<height-1; y++)
    for(register int x= 1; x<width-1; x++) {
      f1= cuat(pix[y-1][x-1]) + cuat(pix[y-1][x]) + cuat(pix[y-1][x+1]);
      f2= cuat(pix[y+1][x-1]) + cuat(pix[y+1][x]) + cuat(pix[y+1][x+1]);
      bar_gv= tildeR*f1*R + R*f2*tildeR;

      f1= cuat(pix[y-1][x-1]) + cuat(pix[y][x-1]) + cuat(pix[y+1][x-1]);
      f2= cuat(pix[y-1][x+1]) + cuat(pix[y][x+1]) + cuat(pix[y+1][x+1]);
      bar_gh= tildeR*f1*R + R*f2*tildeR;

      pix2[y][x].red=   (unsigned char)(bar_gv[1] > bar_gh[1] ? bar_gv[1] : bar_gh[1]);
      pix2[y][x].green= (unsigned char)(bar_gv[2] > bar_gh[2] ? bar_gv[2] : bar_gh[2]);
      pix2[y][x].blue=  (unsigned char)(bar_gv[3] > bar_gh[3] ? bar_gv[3] : bar_gh[3]);
    }
  return result;
}

smart<TDib> Invert(const smart<TDib> source) {
	int width= source->get_width();
	int height= source->get_height();
	smart<TDib> result= new TDib(width,height);
	TDib::TPixels pix= source->get_pixels();
	TDib::TPixels pix2= result->get_pixels();
  
	for(register int y= 0; y<height; y++)
	  for(register int x=0; x<width; x++) {
	    ColorRGB color= pix[y][x];
	    pix2[y][x]= ColorRGB( 255-color.red, 255-color.green, 255-color.blue );
	  }  
	return result;
}


smart<TDib> HighPass(const smart<TDib> source) {
  int width= source->get_width();
  int height= source->get_height();
  smart<TDib> result= new TDib(width,height);
  TDib::TPixels pix= source->get_pixels();
  TDib::TPixels pix2= result->get_pixels();
  
  for(register int y= 1; y<height-1; y++)
    for(register int x=1; x<width-1; x++) {
      int value;
      value=
        -pix[y-1][x-1].red - pix[y-1][x].red - pix[y-1][x+1].red +
        -pix[y  ][x-1].red + 8*pix[y  ][x].red - pix[y  ][x+1].red +
        -pix[y+1][x-1].red - pix[y+1][x].red - pix[y+1][x+1].red;
      pix2[y][x].red= 255-abs(value)/9;

      value=
        -pix[y-1][x-1].green - pix[y-1][x].green - pix[y-1][x+1].green +
        -pix[y  ][x-1].green + 8*pix[y  ][x].green - pix[y  ][x+1].green +
        -pix[y+1][x-1].green - pix[y+1][x].green - pix[y+1][x+1].green;
      pix2[y][x].green= 255-abs(value)/9;

      value=
        -pix[y-1][x-1].blue - pix[y-1][x].blue - pix[y-1][x+1].blue +
        -pix[y  ][x-1].blue + 8*pix[y  ][x].blue - pix[y  ][x+1].blue +
        -pix[y+1][x-1].blue - pix[y+1][x].blue - pix[y+1][x+1].blue;
      pix2[y][x].blue= 255-abs(value)/9;

    }
  return result;
}

template<class T>
inline
int round(T arg) {
  return (int)(arg+0.5);
}

smart<TDib> Ecualizate(const smart<TDib> source) {
  int width= source->get_width();
  int height= source->get_height();
  smart<TDib> result= new TDib(width,height);
  TDib::TPixels pix= source->get_pixels();
  TDib::TPixels pix2= result->get_pixels();
  
  int
    frecuences[255],
    accumulateds[255],
    n_value;
  n_value= width * height;
  memset(frecuences,0,sizeof frecuences);
  memset(accumulateds,0,sizeof accumulateds);
  for(register int y= 0; y<height; y++)
    for(register int x=0; x<width; x++) {
      int value= (int)(255 * pix[y][x].toHSB().brightness);
      ++frecuences[value];
    }

  for(register int k= 0; k<256; k++)
    for(register int j= 0; j<=k; j++)
      accumulateds[k]+= frecuences[j];

  for(register int y= 0; y<height; y++)
    for(register int x=0; x<width; x++) {
      ColorHSB color= pix[y][x].toHSB();
      float value=  255 * color.brightness;
      value*= (float)accumulateds[(int)value] / (float)n_value;
      color.brightness= value/255;
      pix2[y][x]= color.toRGB();
    }
  
  return result;  
}

smart<TDib> convolve_kitchen_rosenfeld_Beadut( const smart<TDib> input, smart<TDib> output_extra, int masksize,
								   int **maskx, int **masky, int **maskxy, 
								   int **maskxx, int **maskyy) {
   int r,c;
   smart<TDib> output = new TDib( input->get_width(), input->get_height() );   
   TDib::TPixels outputpix = output->get_pixels(); 
   TDib::TPixels inputpix = input->get_pixels(); 
   TDib::TPixels output_extrapix = output_extra->get_pixels(); 
   /*TDib::TPixels maskxpix = maskx->get_pixels();
   TDib::TPixels maskypix = masky->get_pixels();
   TDib::TPixels maskxxpix = maskxx->get_pixels();
   TDib::TPixels maskxypix = maskxy->get_pixels();
   TDib::TPixels maskyypix = maskyy->get_pixels();*/
   int maskxnrows = masksize;
   int maskxncols = masksize;   
   int maskyncols = masksize;
   int maskxxncols = masksize; 
   int maskyyncols = masksize;
   int maskxyncols = masksize;
   int NormFactor = masksize * masksize;
   /*
   int maskyncols = masky->get_width();         
   int maskxxncols = maskxx->get_width();      
   int maskyyncols = maskyy->get_width();      
   int maskxyncols = maskyy->get_width();
   */
      
   // initialize the output image to 0
   // could be done faster with a memset   
   for (r = 0; r < output->get_height(); r++ )
      for ( int c = 0; c < output->get_width(); c++ )
		  //outputpix[r][c] = output_extrapix[r][c] = 0.0;
		  outputpix[r][c] = output_extrapix[r][c] = ColorRGB(0,0,0);        
      
   // note: we will ignore borders!
   for ( r = maskxnrows/2; r < input->get_height() - 1 - maskxnrows/2; r++ )
      for ( c = maskxncols/2; c < input->get_width() - 1 - maskxncols/2; c++ ) {
  	  // compute convolution value for this pixel
	    int sumx,sumy,sumxx,sumyy,sumxy,sum_x_quad,sum_y_quad,divisor_kitchen;
	    int npixels = 0;
	    sumx = sumy = sumxx = sumyy = sumxy = 0;
	    for ( int rr = 0; rr < masksize; rr++ )
	      for ( int cc = 0; cc < masksize; cc++ ) {
	        sumxx += inputpix[r + rr - maskxxncols/2][c+cc-maskxxncols/2].red * maskxx[rr][cc];
	        sumyy += inputpix[r + rr - maskyyncols/2][c+cc-maskyyncols/2].red * maskyy[rr][cc];
		    sumx += inputpix[r + rr - maskxncols/2][c+cc-maskxncols/2].red * maskx[rr][cc];
  	      sumy += inputpix[r + rr - maskyncols/2][c+cc-maskyncols/2].red * masky[rr][cc];
		    sumxy += inputpix[r + rr - maskxyncols/2][c+cc-maskxyncols/2].red * maskxy[rr][cc];
		    npixels++;		
		  }
	  /*
      sumxx /= npixels;
      sumyy /= npixels; 
      sumx /= npixels; 
      sumy /= npixels;
      sumxy /= npixels;     
      */
      sumxx /= NormFactor;
      sumyy /= NormFactor;
      sumx /= NormFactor;
      sumy /= NormFactor;
      sumxy /= NormFactor;
	
	  sum_x_quad = sumxx * sumxx;
      sum_y_quad = sumyy * sumyy;

      divisor_kitchen = sum_x_quad + sum_y_quad;

      if (divisor_kitchen != 0)    
	    outputpix[r][c].red = outputpix[r][c].green = outputpix[r][c].blue = 
	      (sumxx * sum_y_quad + sumyy * sum_x_quad - 2 * sumxy * sumx * sumy) / divisor_kitchen;
	  else
        outputpix[r][c].red = outputpix[r][c].green = outputpix[r][c].blue = 0;
        
      output_extrapix[r][c].red = output_extrapix[r][c].green = output_extrapix[r][c].blue = (sumxx * sumyy - sumxy * sumxy);
    }
  return output;
} // Convolve Kitchen Rosenfeld Beadut

// ATTENTION: This method generates integer kernels. The divison factor is always width*height. To get consistent
// results, care must be taken while convolving so that this division factor is taken into account. The real value
// stored in each kernel can be obtained by dividing each element by (width*height)
/*void generate_derivative_kernels( double sigma, smart<TDib> image_gx, smart<TDib> image_gy,
						   smart<TDib> image_gxy, smart<TDib> image_gxx, smart<TDib> image_gyy, smart<TDib> image_gxxyy ) {*/
void generate_derivative_kernels(double sigma, int masksize, int **image_gx, int **image_gy,
  			int **image_gxy, int **image_gxx, int **image_gyy, int **image_gxxyy) {
    
  //int masksize = image_gx->get_width();
  double scale = 0.0, sum_integral = 0.0, factor = 2.0 * sigma * sigma;  

  int image_gnrows = masksize;
  int image_gncols = masksize;
  int NormFactor = image_gnrows * image_gncols;
/*
  TDib::TPixels image_gxpix = image_gx->get_pixels();
  TDib::TPixels image_gypix = image_gy->get_pixels();
  TDib::TPixels image_gxypix = image_gxy->get_pixels();
  TDib::TPixels image_gxxpix = image_gxx->get_pixels();
  TDib::TPixels image_gyypix = image_gyy->get_pixels();
  TDib::TPixels image_gxxyypix = image_gxxyy->get_pixels();
*/
  double **image_g; //, **image_gx, **image_gy, **image_gxy, **image_gxx, **image_gyy, **image_gxxyy;
  // Initialize arrays
  int idx;
  image_g = new (double *)[image_gnrows];

  for (idx = 0; idx < image_gnrows; idx++) {
    image_g[idx] = new double[image_gncols];
  }
	
  // generate the image of a Gauss kernel    
  int r,c,i,j;  
  for ( r = 0; r < image_gnrows; r++ )
    for ( c = 0; c < image_gncols; c++ ) {
      i = r - image_gnrows / 2; j = c - image_gncols / 2;
	  sum_integral += (image_g[r][c] = exp(-j*j/factor) * exp(-i*i/factor));
    }
    
  // Scale to a unit area kernel 
  for ( r = 0; r < image_gnrows; r++ )
    for ( c = 0; c < image_gncols; c++ )
      image_g[r][c] = image_g[r][c] / sum_integral;
 
  // First derivative kernels  along the x and y axes respectively
  scale = 1.0 / (sigma * sigma);	  
  for ( r = 0; r < image_gnrows; r++ )
    for ( c = 0; c < image_gncols; c++ ) {
      i = r - image_gnrows / 2; j = c - image_gncols / 2; 
      /*
	  image_gxpix[r][c].red = (unsigned char )(NormFactor * (-j * scale * image_g[r][c]));
	  image_gxpix[r][c].blue = image_gxpix[r][c].green = image_gxpix[r][c].red;
      image_gypix[r][c].red = (unsigned char )(NormFactor * (-i * scale * image_g[r][c]));
      image_gypix[r][c].blue = image_gypix[r][c].green = image_gypix[r][c].red;
      */
      image_gx[r][c] = (int )(NormFactor * (-j * scale * image_g[r][c]));
      //image_gy[r][c].red = (int )(NormFactor * (-i * scale * image_g[r][c]));
    }
   
  // Second derivative kernels along the x and y axes respectively   
  for ( r = 0; r < image_gnrows; r++ )
    for ( c = 0; c < image_gncols; c++ ) {
      i = r - image_gnrows / 2; j = c - image_gncols / 2;     
      image_gxx[r][c] = (int )(NormFactor * (scale * (1 - scale * j * j) * image_g[r][c]));
      //image_gxxpix[r][c].blue = image_gxxpix[r][c].green = image_gxxpix[r][c].red;
      image_gyy[r][c] = (int )(NormFactor * (scale * (1 - scale * i * i) * image_g[r][c]));
      //image_gyypix[r][c].blue = image_gyypix[r][c].green = image_gyypix[r][c].red;
    }

  // Derivative kernel with respect to x and y axes   
  scale = 1.0 / (sigma * sigma * sigma * sigma);	  
  for ( r = 0; r < image_gnrows; r++ )
    for ( c = 0; c < image_gncols; c++ ) {
	  i = r - image_gncols / 2; j = c - image_gncols / 2; 
	  image_gxy[r][c] = (int )(NormFactor * (i * j * scale * image_g[r][c]));
	  //image_gxypix[r][c].blue = image_gxypix[r][c].green = image_gxypix[r][c].red;
    } 
      
  // Laplacian
  scale = 1.0 / (sigma * sigma);	  
  for ( r = 0; r < image_gnrows; r++ )
    for ( c = 0; c < image_gncols; c++ ) {
      i = r - image_gnrows / 2; j = c - image_gncols / 2;     
      image_gxxyy[r][c] = (int )(NormFactor * (2 * scale * (1 - (scale * (j * j + i * i) / 2)) * image_g[r][c]));
      //image_gxxyypix[r][c].blue = image_gxxyypix[r][c].green = image_gxxyypix[r][c].red;
	}
	
  // Destroy temporary storage
  for (idx = 0; idx < image_gnrows; idx++) 
    delete[] image_g[idx];
  delete[] image_g;    
} // generate_derivative_kernels

smart<TDib> binary_image( smart<TDib> input, unsigned char rthresh, unsigned char gthresh, unsigned char bthresh ) {
  int r, c;   
  smart<TDib> output = new TDib( input->get_width(), input->get_height() );
  TDib::TPixels outputpix = output->get_pixels();
  TDib::TPixels inputpix = input->get_pixels();
      
  for ( r = 0; r < input->get_height(); r++ )
    for ( c = 0; c < input->get_width(); c++ ) {
  	if ( inputpix[r][c].red > rthresh )
        outputpix[r][c].red = 255;
      else 
		outputpix[r][c].red = 0;
	
	  if ( inputpix[r][c].green > gthresh )
        outputpix[r][c].green = 255;
      else 
		outputpix[r][c].green = 0;
		
	  if ( inputpix[r][c].blue > bthresh )
        outputpix[r][c].blue = 255;
      else 
		outputpix[r][c].blue = 0;
	}
  return output;
} // binary_image

smart<TDib> convolve( smart<TDib> input, int masksize, int  **mask ) {
  smart<TDib> output = new TDib(input->get_width(), input->get_height());
  TDib::TPixels outputpix = output->get_pixels();
  TDib::TPixels inputpix = input->get_pixels();
  int r,c, NormFactor = masksize * masksize;

  // Note: we will ignore borders!
  for ( r = masksize / 2; r < input->get_height() - 1 - masksize / 2; r++ )
    for ( c = masksize / 2; c < input->get_width() - 1 - masksize / 2; c++ ) {
	 // compute convolution value for this pixel
	 int sum = 0;
	 for ( int rr = 0; rr < masksize; rr++ )
	    for ( int cc = 0; cc < masksize; cc++ ) {
	      sum += inputpix[r + rr - masksize / 2][c + cc - masksize / 2].red * mask[rr][cc];
	      //npixels++;
	    }
  	  sum /= NormFactor;
	    outputpix[r][c].red = outputpix[r][c].green = outputpix[r][c].blue = sum;
      }
  return output;
} // convolve

void FindLinesYX(smart<TDib> dest) {
  int Width = dest->get_width(), Height = dest->get_height();  
  int x,y, lx,ly, dx,dy, nx,ny, i,j, R, fx, fy;
  bool Found;
  ColorRGB black(0,0,0);
  TDib::TPixels pix = dest->get_pixels();

  for (y = 1; y < Height - 1; y++) {
    for (x = 1; x < Width - 1; x++) {
      R = pix[y][x].red;

      if (R != 0) {
        lx = x; ly = y;
        pix[y][x] = black;

        Found = false;
        // Search neighboring pixels
        for (j = ly - 1; j <= ly + 1 && !Found; j++)
          for (i = lx - 1; i <= lx + 1 && !Found; i++)
            if (i != lx || j != ly)
              if ( (i > 0) && (i < Width) &&
                   (j > 0) && (j < Height) &&
                   (pix[j][i].red != 0) ) {
                pix[j][i] = black;
                lx = i; ly = j;
                dx = lx - x; dy = ly - y;
                Found = true;
                break;
              }

        // We found approximate direction of line and follow it.
        fx = 0; fy = 0;
        while (Found) {
          Found = false;
          // Search neighboring pixels
          for (j = ly - 1; j <= ly + 1 && !Found; j++)
            for (i = lx - 1; i <= lx + 1 && !Found; i++)
              if (i != lx || j != ly)
                if ( (i > 0) && (i < Width) &&
                     (j > 0) && (j < Height) &&
                	 (pix[j][i].red != 0) ) {
                  nx = i - lx;
                  ny = j - ly;
                  if ((nx != dx && ny != dy) ||
                      (ny != dy && fx != 0) ||
                      (nx != dx && fy != 0) ||
                      (ny != dy && ny != fy && fy != 0) ||
                      (nx != dx && nx != fx && fx != 0)
                     ) { Found = false; break; }
                  if (nx != dx && ny == dy && !fx && !fy) fx = nx;
                  if (nx == dx && ny != dy && !fx && !fy) fy = ny;
                  pix[j][i] = black;
                  lx = i; ly = j; // Should I update dx and dy?
                  Found = true;
                  break;
                }

          if (!Found)
            if ( abs(x - lx) > 3 || abs(y - ly) > 3 ) {
              /*dest->Pen->Color = TColor(0x0FF0000);
              dest->MoveTo(x,y);
              dest->LineTo(lx,ly);*/

              // Add line to list
              addLineToList( x,y, lx,ly );
            }

        }
      } // if R != 0
    } // for x    
  }
} // FindLines yx

void FindLinesXY(smart<TDib> dest) {
  int Width = dest->get_width(), Height = dest->get_height();  
  int x,y, lx,ly, dx,dy, nx,ny, i,j, R, fx, fy;
  bool Found;
  ColorRGB black(0,0,0);
  TDib::TPixels pix = dest->get_pixels();

  for (x = 1; x < Width - 1; x++) {
    for (y = 1; y < Height - 1; y++) {    
      R = pix[y][x].red;

      if (R != 0) {
        lx = x; ly = y;
        pix[y][x] = black;

        Found = false;
        // Search neighboring pixels
        for (j = ly - 1; j <= ly + 1 && !Found; j++)
          for (i = lx - 1; i <= lx + 1 && !Found; i++)
            if (i != lx || j != ly)
              if ( (i > 0) && (i < Width) &&
                   (j > 0) && (j < Height) &&
                   (pix[j][i].red != 0) ) {
                pix[j][i] = black;
                lx = i; ly = j;
                dx = lx - x; dy = ly - y;
                Found = true;
                break;
              }

        // We found approximate direction of line and follow it.
        fx = 0; fy = 0;
        while (Found) {
          Found = false;
          // Search neighboring pixels
          for (j = ly - 1; j <= ly + 1 && !Found; j++)
            for (i = lx - 1; i <= lx + 1 && !Found; i++)
              if (i != lx || j != ly)
                if ( (i > 0) && (i < Width) &&
                     (j > 0) && (j < Height) &&
                	 (pix[j][i].red != 0) ) {
                  nx = i - lx;
                  ny = j - ly;
                  if ((nx != dx && ny != dy) ||
                      (ny != dy && fx != 0) ||
                      (nx != dx && fy != 0) ||
                      (ny != dy && ny != fy && fy != 0) ||
                      (nx != dx && nx != fx && fx != 0)
                     ) { Found = false; break; }
                  if (nx != dx && ny == dy && !fx && !fy) fx = nx;
                  if (nx == dx && ny != dy && !fx && !fy) fy = ny;
                  pix[j][i] = black;
                  lx = i; ly = j; // Should I update dx and dy?
                  Found = true;
                  break;
                }

          if (!Found)
            if ( abs(x - lx) > 3 || abs(y - ly) > 3 ) {
              // Add line to list
              addLineToList( x,y, lx,ly );
            }

        }
      } // if R != 0
    } // for x    
  }
} // FindLines xy

smart<TDib> FindAllLines(smart<TDib> srcdib, int threshold) {
  // Pass sobel filter to original image
  // I guess the Sobel filter does NOT overwrite the borders of the image, thus leaving a frame around the whole thing
  // making my code crash and burn
  ColorRGB black(0,0,0);
  smart<TDib> temp = SobelGray(srcdib, threshold);
  //smart<TDib> temp = srcdib;
  
  int Width = srcdib->get_width(), Height = srcdib->get_height();
  smart<TDib> destdib = new TDib(Width, Height);
  TDib::TPixels dest = destdib->get_pixels();
  TDib::TPixels src = temp->get_pixels();
  int R, LR = 0, x,y;

  for (y = 0; y < Height; y++) {
    LR = src[y][0].blue;
    dest[y][0] = black;
    //Flag = false;
    for (x = 1; x < Width - 1; x++) {
      R = src[y][x].blue;
      dest[y][x] = black;
      if ((R - LR) > 30)
        dest[y][x].red = dest[y][x].green = 0x0FF;
      
      LR = R;
    }    
  }      
  // Find first lines
  ClearLines();
  FindLinesYX(destdib);
  
  // Find next lines
  for (x = 0; x < Width; x++) {
    LR = src[0][x].blue;
    dest[0][x] = black;
    //Flag = false;
    for (y = 1; y < Height - 1; y++) {
      R = src[y][x].blue;
      dest[y][x] = black;
      if ((R - LR) > 30)
        dest[y][x].red = dest[y][x].green = 0x0FF;
      LR = R;
    }    
  } 
  FindLinesXY(destdib);
  DrawLines(destdib);
  DrawCorners(destdib);
  
  return destdib;
   
} // FindAllLines
/*
smart<TDib> FindAllLines(smart<TDib> srcdib, int threshold, int x1, int y1, int x2, int y2) {
  // Pass sobel filter to original image
  // I guess the Sobel filter does NOT overwrite the borders of the image, thus leaving a frame around the whole thing
  // making my code crash and burn
  ColorRGB black(0,0,0);
  smart<TDib> temp = Sobel(srcdib, threshold, black);
  
  int Width = srcdib->get_width(), Height = srcdib->get_height();
  smart<TDib> destdib = new TDib(Width, Height);
  TDib::TPixels dest = destdib->get_pixels();
  TDib::TPixels src = temp->get_pixels();
  int R, LR = 0, x,y;
  int ELeft, ERight, ECenter;
  bool Flag;  
    
  for (y = y1; y < y2; y++) {
    LR = src[y][0].blue;
    dest[y][0] = black;
    Flag = false;
    for (x = x1; x < x2; x++) {
      R = src[y][x].blue;
      dest[y][x] = black;
      if ((R - LR) > 30)
        dest[y][x].red = dest[y][x].green = 0x0FF;
      
      LR = R;
    }    
  }    
  // Find first lines
  ClearLines();
  FindLinesYX(destdib, x1,y1, x2,y2);
  
  // Find next lines
  for (x = x1; x < x2; x++) {
    LR = src[0][x].blue;
    dest[0][x] = black;
    Flag = false;
    for (y = y1; y < y2; y++) {
      R = src[y][x].blue;
      dest[y][x] = black;
      if ((R - LR) > 30)
        dest[y][x].red = dest[y][x].green = 0x0FF;
      LR = R;
    }    
  } 
  FindLinesXY(destdib, x1,y1, x2,y2);
  DrawLines(destdib);
  DrawCorners(destdib);
  return destdib;
   
} // FindAllLines
*/

void DrawEdges(smart<TDib> dest, Tina::Imrect * edgerect, bool AddEdgesToo = false) {
  TDib::TPixels pix = dest->get_pixels();
  int lx, ly, ux, uy;
  int x, y;
  if (edgerect == NULL) return;

  lx = edgerect->region->lx;
  ly = edgerect->region->ly;
  ux = edgerect->region->ux;
  uy = edgerect->region->uy;

  ColorRGB color(0,0,0), yellow(255,255,0);
  Tina::Edgel *eptr;

  Corner c;
  clearCorners();  
  for (y = ly; y < uy; y++)
	for (x = lx; x < ux; x++) {
      eptr = (Tina::Edgel *) IM_PTR(edgerect, y, x);
      if (eptr == NULL) continue;

	  c.x = eptr->pos.el[0];
      c.y = eptr->pos.el[1];
	  //c.x = x; c.y = y;
	  switch (eptr->type & EDGE_GET_CONN_MASK) {
	  	/*
	  	case EDGE_NOLINK: 
	      case EDGE_TERMIN: 
  	    case EDGE_CONN: 
	      case EDGE_JUNC: 
	      case EDGE_ISOLATED: */	      
	      case EDGE_NOLINK:
		    color = ColorRGB(255,255,255);
		    if (!addCorner(c)) std::cerr << "Reached maximum corner count" << std::endl;
    		break;
	      case EDGE_TERMIN:
		    color = ColorRGB(120,120,255);
		    if (!addCorner(c)) std::cerr << "Reached maximum corner count" << std::endl;
    		break;
  	    case EDGE_CONN:
		    color = ColorRGB(255,255,0);
		    if (AddEdgesToo)
  		    if (!addCorner(c)) std::cerr << "Reached maximum corner count" << std::endl;
  		  break;
	      case EDGE_JUNC:
		    color = ColorRGB(255,128,128);
		    if (!addCorner(c)) std::cerr << "Reached maximum corner count" << std::endl;
    		break;
	      case EDGE_ISOLATED:/* corner feature */
		    color = ColorRGB(255,0,255);
			if (!addCorner(c)) std::cerr << "Reached maximum corner count" << std::endl;
    		break;
  		default:
		    color = ColorRGB(255,255,255);
  		break;
	  }
      //pix[y][x] = color;
      pix[y][x] = yellow;
    }
}

void CollectCorners(Tina::Imrect *edgerect, int margin = 0) {
  int lx, ly, ux, uy;
  int x, y;
  if (edgerect == NULL) return;

  lx = edgerect->region->lx + margin;
  ly = edgerect->region->ly + margin;
  ux = edgerect->region->ux - margin;
  uy = edgerect->region->uy - margin;

  Tina::Edgel *eptr;
  
  Corner c;
  clearCorners();  
  for (y = ly; y < uy; y++)
	for (x = lx; x < ux; x++) {
      eptr = (Tina::Edgel *) IM_PTR(edgerect, y, x);
      if (eptr == NULL) continue;

	  switch (eptr->type & EDGE_GET_CONN_MASK) {
	      case EDGE_NOLINK: // color = ColorRGB(255,255,255);
	      case EDGE_TERMIN: // color = ColorRGB(120,120,255);
  	    case EDGE_CONN: // color = ColorRGB(255,255,0);
	      case EDGE_JUNC: // color = ColorRGB(255,128,128);
	      case EDGE_ISOLATED: /* corner feature */
	        c.x = eptr->pos.el[0];
	        c.y = eptr->pos.el[1];
		    if (!addCorner(c)) { 
			    std::cerr << "Reached MAX_CORNER count!" << std::endl;
		      return;
		    }
  		break;
	  }
    }
}

smart<TDib> Canny(smart<TDib> src, bool AddEdgesToo = false) {
  // Transform the src TDib into an imrect
  Tina::Imrect *inputImage = src->toImrect();
  // Apply the canny filter
  Tina::Imrect *edgerect = Tina::canny(inputImage, 1.0, 0.01, 3.0, 5.0, 5);
    
  // Draw the edges
  int w = src->get_width(), h = src->get_height();
  smart<TDib> result = new TDib(w, h);
  result->FillRect(0,0, w-1,h-1, ColorRGB(0,0,0));
  clearCorners();
  DrawEdges( result, edgerect, AddEdgesToo );

  // Free images
  Tina::im_free(inputImage);
  Tina::im_free(edgerect);
  return result;
}

/*
void FindCorners(smart<TDib> src) {
  // Transform the src TDib into an imrect
  Tina::Imrect *inputImage = src->toImrect();
  // Apply the corner filter
  Tina::Imrect *edgerect = Tina::corner(inputImage, 1.0, 0.01, 0.0128);
  // Collect the corners
  CollectCorners();
  // Free images
  Tina::im_free(inputImage);
  Tina::im_free(edgerect);
  return result;
}
*/

//smart<TDib> FindCorners(smart<TDib> src, int margin = 0) {
smart<TDib> FindCorners(smart<TDib> src, int margin ) {
  // Transform the src TDib into an imrect
  Tina::Imrect *inputImage = src->toImrect();
  // Apply the corner filter
  //Tina::Imrect *edgerect = Tina::corner(inputImage, 1.0, 0.01, 0.0128);
  //Tina::Imrect *edgerect = Tina::corner(inputImage, 1.0, 0.01, 0.02); // Default
  //Tina::Imrect *edgerect = Tina::corner(inputImage, 5.0, 0.01, 45); // Low resolution
  Tina::Imrect *edgerect = Tina::corner(inputImage, 1.0, 0.01, 1.0); // High resolution
  //Tina::Imrect *edgerect = Tina::corner(inputImage, 0.8, 0.07, 0.1); // Higher resolution
  // Collect the corners
  CollectCorners(edgerect, margin);  
  
  // Draw the corners
  int w = src->get_width(), h = src->get_height();
  smart<TDib> result = new TDib(w, h);
  result->FillRect(0,0, w,h, ColorRGB(0,0,0));
  ColorRGB yw(255,255,0);
  Corner c;
  for (register int i = 0; i < NumCorners; i++) {
    c = Corners[i];
    result->PutPixel( (int )c.x, (int )c.y, yw );
  }
  
  // Free images
  Tina::im_free(inputImage);
  Tina::im_free(edgerect);
  return result;
}

void FindLinesYX(smart<TDib> dest, Tina::Imrect *edgerect) {
  int Width = dest->get_width(), Height = dest->get_height();  
  int x,y, lx,ly, dx,dy, nx,ny, i,j, R, fx, fy;
  bool Found;
  ColorRGB black(0,0,0);
  TDib::TPixels pix = dest->get_pixels();
  Tina::Edgel *eptr0, *eptr1;

  for (y = 1; y < Height - 1; y++) {
    for (x = 1; x < Width - 1; x++) {
      R = pix[y][x].red;

      if (R != 0) {
        lx = x; ly = y;
        pix[y][x] = black;

        Found = false;
        // Search neighboring pixels
        for (j = ly - 1; j <= ly + 1 && !Found; j++)
          for (i = lx - 1; i <= lx + 1 && !Found; i++)
            if (i != lx || j != ly)
              if ( (i > 0) && (i < Width) &&
                   (j > 0) && (j < Height) &&
                   (pix[j][i].red != 0) ) {
                pix[j][i] = black;
                lx = i; ly = j;
                dx = lx - x; dy = ly - y;
                Found = true;
                break;
              }

        // We found approximate direction of line and follow it.
        fx = 0; fy = 0;
        while (Found) {
          Found = false;
          // Search neighboring pixels
          for (j = ly - 1; j <= ly + 1 && !Found; j++)
            for (i = lx - 1; i <= lx + 1 && !Found; i++)
              if (i != lx || j != ly)
                if ( (i > 0) && (i < Width) &&
                     (j > 0) && (j < Height) &&
                	 (pix[j][i].red != 0) ) {
                  nx = i - lx;
                  ny = j - ly;
                  if ((nx != dx && ny != dy) ||
                      (ny != dy && fx != 0) ||
                      (nx != dx && fy != 0) ||
                      (ny != dy && ny != fy && fy != 0) ||
                      (nx != dx && nx != fx && fx != 0)
                     ) { Found = false; break; }
                  if (nx != dx && ny == dy && !fx && !fy) fx = nx;
                  if (nx == dx && ny != dy && !fx && !fy) fy = ny;
                  pix[j][i] = black;
                  lx = i; ly = j; // Should I update dx and dy?
                  Found = true;
                  break;
                }

          if (!Found)
            if ( abs(x - lx) > 3 || abs(y - ly) > 3 ) {
              /*dest->Pen->Color = TColor(0x0FF0000);
              dest->MoveTo(x,y);
              dest->LineTo(lx,ly);*/

              // Add line to list
              //addLineToList( x,y, lx,ly );
              eptr0 = (Tina::Edgel *) IM_PTR(edgerect, y, x);
              eptr1 = (Tina::Edgel *) IM_PTR(edgerect, ly, lx);
              if (eptr0 == NULL || eptr1 == NULL) 
                std::cerr << "NULL feature!" << std::endl;
              else
                addLineToList( eptr0->pos.el[0], eptr0->pos.el[1],
                			   eptr1->pos.el[0], eptr1->pos.el[1] );
            }

        }
      } // if R != 0
    } // for x    
  }
} // FindLines yx

void FindLinesXY(smart<TDib> dest, Tina::Imrect *edgerect) {
  int Width = dest->get_width(), Height = dest->get_height();  
  int x,y, lx,ly, dx,dy, nx,ny, i,j, R, fx, fy;
  bool Found;
  ColorRGB black(0,0,0);
  TDib::TPixels pix = dest->get_pixels();
  Tina::Edgel *eptr0, *eptr1;

  for (x = 1; x < Width - 1; x++) {
    for (y = 1; y < Height - 1; y++) {    
      R = pix[y][x].red;

      if (R != 0) {
        lx = x; ly = y;
        pix[y][x] = black;

        Found = false;
        // Search neighboring pixels
        for (j = ly - 1; j <= ly + 1 && !Found; j++)
          for (i = lx - 1; i <= lx + 1 && !Found; i++)
            if (i != lx || j != ly)
              if ( (i > 0) && (i < Width) &&
                   (j > 0) && (j < Height) &&
                   (pix[j][i].red != 0) ) {
                pix[j][i] = black;
                lx = i; ly = j;
                dx = lx - x; dy = ly - y;
                Found = true;
                break;
              }

        // We found approximate direction of line and follow it.
        fx = 0; fy = 0;
        while (Found) {
          Found = false;
          // Search neighboring pixels
          for (j = ly - 1; j <= ly + 1 && !Found; j++)
            for (i = lx - 1; i <= lx + 1 && !Found; i++)
              if (i != lx || j != ly)
                if ( (i > 0) && (i < Width) &&
                     (j > 0) && (j < Height) &&
                	 (pix[j][i].red != 0) ) {
                  nx = i - lx;
                  ny = j - ly;
                  if ((nx != dx && ny != dy) ||
                      (ny != dy && fx != 0) ||
                      (nx != dx && fy != 0) ||
                      (ny != dy && ny != fy && fy != 0) ||
                      (nx != dx && nx != fx && fx != 0)
                     ) { Found = false; break; }
                  if (nx != dx && ny == dy && !fx && !fy) fx = nx;
                  if (nx == dx && ny != dy && !fx && !fy) fy = ny;
                  pix[j][i] = black;
                  lx = i; ly = j; // Should I update dx and dy?
                  Found = true;
                  break;
                }

          if (!Found)
            if ( abs(x - lx) > 3 || abs(y - ly) > 3 ) {
              // Add line to list
              //addLineToList( x,y, lx,ly );
              eptr0 = (Tina::Edgel *) IM_PTR(edgerect, y, x);
              eptr1 = (Tina::Edgel *) IM_PTR(edgerect, ly, lx);
              if (eptr0 == NULL || eptr1 == NULL) 
                std::cerr << "NULL feature!" << std::endl;
              else
                addLineToList( eptr0->pos.el[0], eptr0->pos.el[1],
                			   eptr1->pos.el[0], eptr1->pos.el[1] );

            }

        }
      } // if R != 0
    } // for x    
  }
} // FindLines xy

smart<TDib> FindAllLinesWCanny(smart<TDib> srcdib) {
  // 1. Pass the Canny filter to original image
  // Transform the src TDib into an imrect
  int w = srcdib->get_width(), h = srcdib->get_height();
  Tina::Imrect *inputImage = srcdib->toImrect();
  // Apply the canny filter
  Tina::Imrect *edgerect = Tina::canny(inputImage, 1.0, 0.01, 3.0, 5.0, 5);    

  ColorRGB black(0,0,0);
  // Draw the edges
  smart<TDib> result1 = new TDib(w, h);
  result1->FillRect(0,0, w-1,h-1, black);
  DrawEdges( result1, edgerect );
  
  // 2. Find the straight lines from result and edgerect
  // Find lines
  ClearLines();
  //FindLinesYX(result1, edgerect);
  FindLinesXY(result1, edgerect);
  
  DrawLines(result1);
  DrawCorners(result1);

  Tina::im_free(edgerect);  
  Tina::im_free(inputImage);
  return result1;
   
} // FindAllLines

/*
int MatchImages(smart<TDib> img1, smart<TDib> img2, SVDMatch::MatchPair *matches, int MaxMatches) {
  // Calculate corners on the first image
  Corner corners1[MAX_CORNERS], corners2[MAX_CORNERS];
  int nc1, nc2;
  
  FindCorners( img1 );  
  nc1 = getNumCorners();
  for (register int i = 0; i < nc1; i++)
    getCorner(i, corners1[i]);
    
  FindCorners( img2 );
  nc2 = getNumCorners();
  for (register int i = 0; i < nc2; i++)
    getCorner(i, corners2[i]);
  
  int NumMatches = Match::LocalMatch( img1, corners1, nc1, img2, matches, MaxMatches, corners2, nc2, 5, 50.0, 0.7 );
  return NumMatches;
}

int MatchImages(smart<TDib> img1, smart<TDib> img2, SVDMatch::MatchPair *matches, int MaxMatches, Corner *corners1, Corner *corners2) {
  int nc1, nc2;
  
  FindCorners( img1 );  
  nc1 = getNumCorners();
  for (register int i = 0; i < nc1; i++)
    getCorner(i, corners1[i]);
    
  FindCorners( img2 );
  nc2 = getNumCorners();
  for (register int i = 0; i < nc2; i++)
    getCorner(i, corners2[i]);  
  
  int NumMatches = SVDMatch::LocalMatch( img1, corners1, nc1, img2, corners2, nc2, 
			     						matches, MaxMatches, 5, 50.0, 0.7 );
  return NumMatches;
}
*/

// img/edgerect must be the result of the Canny edge detector over another image, only the red channel is searched for the presence of an
// edge: if the red component == 255 then, the curent pixel belongs to an edge.
// the StartX and StartY are the coords where the search of img begins, they are modified to point to the origin of the chain
// or to -1,-1 if no more chains were discovered
// The input image is MODIFIED by deleteting the edge pixels (setting them to black)
std::vector<Corner> ExtractChain( smart<TDib> img, Tina::Imrect *edgerect, int &StartX, int &StartY ) {
  int Width = img->get_width(), Height = img->get_height();
  TDib::TPixels pix = img->get_pixels();
  Tina::Edgel *eptr;
  
  register int x = StartX, y = StartY;
  ColorRGB col(0,0,0), black(0,0,255);
 
  bool found = false;
  col = pix[y][x];
  if (col.red == 255) found = true;
  
  std::vector<Corner> Chain; Chain.clear();
  Corner c;
  if (!found) {
    StartX = StartY = -1;
  } else {    
    // Initialize the chain
    pix[y][x] = black;
    //std::cerr << "Marked [" << x << ", " << y << "]" << std::endl;
    
    StartX = x; StartY = y;    
    eptr = (Tina::Edgel *)IM_PTR(edgerect, y, x);
    c.x = eptr->pos.el[0];
    c.y = eptr->pos.el[1];
    //c.x = x; c.y = y;
    
    //cerr << "Following chain from point: (" << c.x << ", " << c.y << ")" << endl;
    Chain.push_back( c );
    
    // Follow the chain until it ends
    int ix,iy;
    bool bailout;
    while (true) {    
      bailout = false;
      //cerr << "Checking vicinity of: " << x << ", " << y << endl;  
      //cerr << "pix[2][22].red == " << (int )pix[2][22].red << endl;
      iy = y-1;
      while (!bailout && iy <= y+1) {
		ix = x-1;
		while (!bailout && ix <= x+1) {
          if (ix >= 0 && iy >= 0 &&
          	ix < Width && iy < Height) {
          	  //cerr << "Checking: " << ix << ", " << iy << endl;
          	  col = pix[iy][ix];
          	  if (col.red == 255) {          	    
          	    pix[iy][ix] = black;
          	    //cerr << "Marked [" << ix << ", " << iy << "]" << endl;
          	    bailout = true;
          	    break;
          	  }
          	}
          if (bailout) break;
          ix++;  
        }
        if (bailout) break;
        iy++;
      }
      
      if (bailout) {
        x = ix; y = iy;        
        eptr = (Tina::Edgel *)IM_PTR(edgerect, y, x);
        c.x = eptr->pos.el[0];
        c.y = eptr->pos.el[1];
        //c.x = x; c.y = y;        
        Chain.push_back( c );
        //cerr << "Added Point: (" << c.x << ", " << c.y << ")" << endl; 
      } else {
        //cerr << "No more edge pixels found in current vicinity: " << ix << ", " << iy << endl;
        break;
      }   
      //cin >> char1;
  
    } // while    
  } // if found
  
  return Chain;
}

std::vector<LaserLines::Line> ExtractChains(smart<TDib> img, float LineBreakThreshold = 1.0f, unsigned int MinLineSize = 20) {
  // Run the Canny filter on the img
  // Transform the src TDib into an imrect
  Tina::Imrect *inputImage = img->toImrect();
  // Apply the Canny filter
  Tina::Imrect *edgerect = Tina::canny(inputImage, 1.0, 0.01, 3.0, 5.0, 5);
    
  // Draw the edges
  int w = img->get_width(), h = img->get_height();
  smart<TDib> result = new TDib(w, h);
  result->FillRect(0,0, w-1,h-1, ColorRGB(0,0,0));
  clearCorners();
  DrawEdges( result, edgerect );

  // Free images
  Tina::im_free(inputImage);
  
  std::vector<Corner> TempCornerVector;
  std::vector<LaserLines::Line> LineVector, TempLineVector;
  LineVector.clear(); 
  TempLineVector.clear();  
  TempCornerVector.clear();
  
  // Extract all the chains in the image
  int ix,iy;
  Corner c;
  for (register int i = 0; i < Filter::getNumCorners(); i++) {    
    Filter::getCorner(i, c);
    ix = (int )c.x; iy = (int )c.y;
    
    TempCornerVector = ExtractChain(result,edgerect, ix,iy);
    if (TempCornerVector.size() > MinLineSize) {
      // Extract the lines for this chain
      TempLineVector = LaserLines::extractLines( TempCornerVector, LineBreakThreshold );
      // Copy the lines to the full vector
      for (std::vector<LaserLines::Line>::iterator it = TempLineVector.begin(); it != TempLineVector.end(); it++)
        LineVector.push_back( *it );
      TempLineVector.clear();
    }
  }
  
  // Free images
  result = 0;
  Tina::im_free(edgerect);
  return LineVector;
}

std::vector<LaserLines::Line> ExtractChains(smart<TDib> img, Corner *corners, int nc, float LineBreakThreshold = 1.0f, int FuseThreshold = 9, unsigned int MinLineSize = 20) {
  // Run the Canny filter on the img
  // Transform the src TDib into an imrect
  Tina::Imrect *inputImage = img->toImrect();
  // Apply the Canny filter
  Tina::Imrect *edgerect = Tina::canny(inputImage, 1.0, 0.01, 3.0, 5.0, 5);
    
  // Draw the edges
  int w = img->get_width(), h = img->get_height();
  smart<TDib> result = new TDib(w, h);
  result->FillRect(0,0, w-1,h-1, ColorRGB(0,0,0));
  clearCorners();
  DrawEdges( result, edgerect );

  // Free images
  Tina::im_free(inputImage);
  
  std::vector<Corner> TempCornerVector;
  std::vector<LaserLines::Line> LineVector, TempLineVector;
  LineVector.clear(); 
  TempLineVector.clear();  
  TempCornerVector.clear();
  
  // Extract all the chains in the image
  int ix,iy;
  Corner c;
  
  for (register int i = 0; i < Filter::getNumCorners(); i++) {    
    Filter::getCorner(i, c);
    ix = (int )c.x; iy = (int )c.y;
    
    TempCornerVector = ExtractChain(result,edgerect, ix,iy);
    if (TempCornerVector.size() > MinLineSize) {
      // Extract the lines for this chain
      TempLineVector = LaserLines::extractLines( TempCornerVector, LineBreakThreshold, FuseThreshold );
      // Correct the lines
      LaserLines::CorrectCorners( TempLineVector );
      // Copy the lines to the full vector
      for (std::vector<LaserLines::Line>::iterator it = TempLineVector.begin(); it != TempLineVector.end(); it++)
        LineVector.push_back( *it );
      TempLineVector.clear();
    }
  }
  
  // Extract segments from corner list
  bool DoExtraction;
  for (register int i = 0; i < nc; i++) {
    DoExtraction = false;
    c = corners[i];
    ix = (int )c.x; iy = (int )c.y;
    
    if ((result->GetPixel(ix,iy)).red == 255) DoExtraction = true;        
    if (!DoExtraction && (result->GetPixel(ix-1,iy)).red == 255) {
      ix--; DoExtraction = true;
    }    
    if (!DoExtraction && (result->GetPixel(ix+1,iy)).red == 255) {
      ix++; DoExtraction = true;
    }
    if (!DoExtraction && (result->GetPixel(ix,iy-1)).red == 255) {
      iy--; DoExtraction = true;
    }
    if (!DoExtraction && (result->GetPixel(ix,iy+1)).red == 255) {
      iy++; DoExtraction = true;
    }
    
    if (!DoExtraction && (result->GetPixel(ix-1,iy-1)).red == 255) {
      ix--; iy--; DoExtraction = true;
    }
    if (!DoExtraction && (result->GetPixel(ix+1,iy-1)).red == 255) {
      ix++; iy--; DoExtraction = true;
    }
    if (!DoExtraction && (result->GetPixel(ix-1,iy+1)).red == 255) {
      ix--; iy++; DoExtraction = true;
    }
    if (!DoExtraction && (result->GetPixel(ix+1,iy+1)).red == 255) {
      ix++; iy++; DoExtraction = true;
    }
    
    if (DoExtraction) {    
      TempCornerVector = ExtractChain(result,edgerect, ix,iy);
      if (TempCornerVector.size() > MinLineSize) {
        // Extract the lines for this chain
        TempLineVector = LaserLines::extractLines( TempCornerVector, LineBreakThreshold, FuseThreshold );
        // Correct the lines
        LaserLines::CorrectCorners( TempLineVector );
        // Copy the lines to the full vector
        for (std::vector<LaserLines::Line>::iterator it = TempLineVector.begin(); it != TempLineVector.end(); it++)
          LineVector.push_back( *it );
        TempLineVector.clear();
      }
    }
  }
  
  // Free images
  result = 0;
  Tina::im_free(edgerect);
  return LineVector;
}

// Same as the function above, but automatically calculates extra corners using the harris corner detector
//std::vector<LaserLines::Line> ExtractChainsNCorners(smart<TDib> img, float LineBreakThreshold = 1.0f, int FuseThreshold = 9, unsigned int MinLineSize = 20) {
std::vector<LaserLines::Line> ExtractChainsNCorners(smart<TDib> img, float LineBreakThreshold, int FuseThreshold, unsigned int MinLineSize) {
  // Find extra corners  
  FindCorners( img );  
  
  std::vector<LaserLines::Line> LineVector;  
  LineVector.clear();
  return ExtractChains( img, Corners, NumCorners, LineBreakThreshold, FuseThreshold, MinLineSize ); 
}

  // Cuts lines that are close to the borders of the image and eliminates all lines that are too close to being horizontal.
  //void FilterLinesForEpipolarMatch( std::vector<LaserLines::Line> &Lines, double xmargin = 20, double ymargin = 30 ) {
  void FilterLinesForEpipolarMatch( std::vector<LaserLines::Line> &Lines, double xmargin, double ymargin ) {
    // Filter out lines that are too horizontal, too small or too close to the borders...
    double dx,dy, Mag,Ang;
    double Lim1 = 10*0.01745, Lim2 = (180-10)*0.01745;
    //double Lim1 = 18*0.01745, Lim2 = 162*0.01745;
    
    std::vector<LaserLines::Line>::iterator it = Lines.begin();
    while (it != Lines.end()) {
      dx = it->p1.x - it->p2.x;
      dy = it->p1.y - it->p2.y;
      // Get the slope angles of the lines
      Ang = fabs(atan2( dy, dx ));
      Mag = sqrt(dx*dx + dy*dy);
      if (Ang < Lim1 || Ang > Lim2 || Mag < 15) 
        Lines.erase(it); 
      else {
        // Clip the line
        if (it->p1.x < xmargin) {
          it->p1.x = xmargin;
          it->p1.y = (-it->c - it->a*xmargin)/it->b;
        } else if (it->p1.x > 320-xmargin) {
          it->p1.x = 320-xmargin;
          it->p1.y = (-it->c - it->a*(320-xmargin))/it->b;
        }
        
        if (it->p2.x < xmargin) {
          it->p2.x = xmargin;
          it->p2.y = (-it->c - it->a*xmargin)/it->b;
        } else if (it->p2.x > 320-xmargin) {
          it->p2.x = 320-xmargin;
          it->p2.y = (-it->c - it->a*(320-xmargin))/it->b;
        }
        
        // Clip the line on the y-axis
        if (it->p1.y < ymargin) {
          it->p1.y = ymargin;
          it->p1.x = (-it->c - it->b*ymargin)/it->a;
        } else if (it->p1.y > 240-ymargin) {
          it->p1.y = 240-ymargin;
          it->p1.x = (-it->c - it->b*(240-ymargin))/it->a;
        }      
   
   	 if (it->p2.y < ymargin) {
          it->p2.y = ymargin;
          it->p2.x = (-it->c - it->b*ymargin)/it->a;
        } else if (it->p2.y > 240-ymargin) {
          it->p2.y = 240-ymargin;
          it->p2.x = (-it->c - it->b*(240-ymargin))/it->a;
        }      
        
   	 // Check new line length
        dx = it->p1.x - it->p2.x;
        dy = it->p1.y - it->p2.y;
        Mag = sqrt(dx*dx + dy*dy);
        if (Mag < 15) Lines.erase(it); else it++;
      }
    }
  }

} // namespace Filter


#ifndef __dib
#define __dib

#include <gdk-pixbuf/gdk-pixbuf.h>
#include <gdk--/drawable.h>
#include <gdk--/pixmap.h>
#include <gdk--/gc.h>
#include <stdio.h>
#include <string>
#include <iostream>

#include "smart.h"
#include "color.h"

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

class TDib {
	public:
	  typedef ColorRGB *TScanLine, **TPixels;
	  enum interp_t {
		nearest_interp= GDK_INTERP_NEAREST,
		tiles_interp= GDK_INTERP_TILES,
		bilinear_interp= GDK_INTERP_BILINEAR,
		hyper_interp= GDK_INTERP_HYPER
	  };

	  enum color_pack_t {
		linear_gray,
		linear_rgb,
		linear_rgbx
	  };
  
	  TDib();
	  TDib(int w,int h);
	  TDib(std::string filename);
	  TDib(GdkPixbuf *pixbuf);
	  TDib(int w, int h, unsigned char *data, color_pack_t packing);	  
	  TDib(Tina::Imrect *image); // Builds a TDib from a Tina::Imrect pointer
	  ~TDib();	  

	  void init();  
	  void create(int w,int h);
	  void create(std::string filename);
	  void create(GdkPixbuf *pixbuf);
	  void create(int w,int h,unsigned char *data);
	  void create(int w, int h, unsigned char *data, color_pack_t packing);
	  void overwrite(int w, int h, unsigned char *data, color_pack_t packing);
 
	  void destroy();

	  void copy_from(smart<TDib> src);

	  TPixels get_pixels() const;
	  // Puts a pixel at the specified location. The coordinates are validated against actual image limits
	  void PutPixel(int x, int y, ColorRGB col);
	  // Gets the color of a pixel at the specified location. The coordinates are validated against actual image limits
      ColorRGB GetPixel(int x, int y);
 
	  bool is_null() const;
 	  int get_width() const;
	  int get_height() const;

	  const GdkPixbuf *get_pixmap();
	  unsigned char *get_raw_data();
	  unsigned char *get_grayscale_raw_data();
	  void get_grayscale_raw_data(unsigned char *dest);
	  void draw(Gdk_Drawable &drawable) const;
	  void draw(Gdk_Drawable &drawable,int src_x,int src_y,int dest_x,int dest_y,int width,int height) const;

	  TDib *scale(int w,int h,interp_t interp=tiles_interp);
	  TDib *subImage(int x1, int y1, int x2, int y2);
	  Tina::Imrect *toImrect(); // Converts this TDib into a Tina::Imrect
	  Tina::Imrect *toImrect(bool average); // ... lets the programmer specify whether averaging is used for color images for grayscale conversion
  
	  void vertical_line(int x,int y1, int y2,ColorRGB color);
	  void vertical_line(int x,ColorRGB color);
	  void horizontal_line(int y,int x1, int x2,ColorRGB color);
	  void horizontal_line(int y,ColorRGB color);
	  void line(int x1,int y1,int x2,int y2,ColorRGB color);
 	  void draw_rectangle(int x1,int y1, int x2,int y2,ColorRGB color);
 	  void FillRect(int x1, int y1, int x2, int y2, ColorRGB color);
	  void draw_ellipse(int xc,int yc,int rx, int ry,ColorRGB color);
	  void draw_hyperbola(int xc,int yc,int rx, int ry,ColorRGB color);
	  void save_as_text(std::string filename);
	  void load_from_text(std::string filename);	  
	  void save_as_bin(std::string filename);
	  void load_from_bin(std::string filename);
	  void save_as_pgm(std::string filename);
	  void load_from_pgm(std::string filename);
	  void save_as_ppm(std::string filename);
	  void load_from_ppm(std::string filename);
	  // Fills a convex polygon. An array of points must be provided. The points must appear in order (i.e. neighboring points in the
	  // array must also be neighboring points geometrically). The first point is joined with the last point to close the polygon
	  void FillPoly(int *x, int *y, int NumPts, ColorRGB col);
	  void FloodFill(int x, int y, ColorRGB Col);
	  void FloodFill(int x, int y, ColorRGB Col, ColorRGB BackCol);
	  
	  void rotate_sidewards(int distance);
	  void rotate_vertical(int distance);
	  void increaseBrightness(int incr);
	  
	  // Limpia el cambas
	  void clear(ColorRGB color = ColorRGB(255,255,255));

	private:
	  int Width, Height;
	  GdkPixbuf *m_pixbuf;
	  TPixels m_pixels;
	  void prepare_pixels();  
	  int SelectPolySegment(int *x, int *y, char *SegmentUsed, int NumPts, int *UpX, int *UpY, int *LowX, int *LowY);
	  
};

#endif


#include "dib.h"

// skip over whitespace and comments in a stream.

static void skipWhiteSpace (std::string filename, FILE *f)
{
  int c,d;
  for(;;) {
    c = fgetc(f);
    if (c==EOF) std::cerr << "unexpected end of file in " << filename << std::endl;

    // skip comments
    if (c == '#') {
      do {
	d = fgetc(f);
	if (d==EOF) std::cerr << "unexpected end of file in " << filename << std::endl;
      } while (d != '\n');
      continue;
    }

    if (c > ' ') {
      ungetc (c,f);
      return;
    }
  }
}

TDib::TDib() {
	init();
}

TDib::TDib(int w,int h) {
	init();
	create(w,h);
	Width = w; Height = h;
}

TDib::TDib(std::string filename) {
	init();
	create(filename);
	Width = get_width(); Height = get_height();
}

TDib::TDib(GdkPixbuf *pixbuf) {
	init();
	create(pixbuf);
	Width = get_width(); Height = get_height();
}

TDib::TDib(int w, int h, unsigned char *data, color_pack_t packing) {
	init();
	create(w,h,data,packing);
	Width = get_width(); Height = get_height();
}

TDib::TDib(Tina::Imrect *image) {
  int x0 = image->region->lx, y0 = image->region->ly;
  int x1 = image->region->ux, y1 = image->region->uy;
  int w = x1 - x0, h = y1 - y0;

  init();
  create(w,h);
  Width = w; Height = h;
  
  ColorRGB col;  
  for (register int y = 0; y < h; y++)
    for (register int x = 0; x < w; x++) {
      col.green = col.blue = col.red = (unsigned char)Tina::im_get_pix(image, y, x);
      m_pixels[y][x] = col;
    }
}

TDib::~TDib() {
	destroy();
}

void TDib::init()  {
	m_pixels= 0;
	m_pixbuf= 0;
}

void TDib::create(int w,int h) {
	destroy();
	m_pixbuf= gdk_pixbuf_new(GDK_COLORSPACE_RGB,false,8,w,h);
	memset(
	  gdk_pixbuf_get_pixels(m_pixbuf),
	  0xff,
	  gdk_pixbuf_get_rowstride(m_pixbuf)*gdk_pixbuf_get_height(m_pixbuf) );
	prepare_pixels();
}

void TDib::create(std::string filename) {
	destroy();
	m_pixbuf = gdk_pixbuf_new_from_file( filename.c_str() );
	if (m_pixbuf != 0)
	  prepare_pixels();
}

void TDib::create(GdkPixbuf *pixbuf) {
	destroy();
	m_pixbuf= pixbuf;
	if(m_pixbuf != 0)
	  prepare_pixels();
}

void TDib::create(int w, int h, unsigned char *data, color_pack_t packing) {
	destroy();
	create(w,h);
	TDib::TPixels pix= get_pixels();
	switch(packing) {
	  case linear_gray:
	    for(int y=0;y<h;y++)  
	      for(int x=0;x<w;x++) {
	        unsigned char gray= *data++;
	        pix[y][x]= ColorRGB(gray,gray,gray);
	      }
	    break;
	  case linear_rgb:
	    for(int y=0;y<h;y++)  
	      for(int x=0;x<w;x++) {
	        pix[y][x].red=   *data++;
	        pix[y][x].green= *data++;
	        pix[y][x].blue=  *data++;
	      }
	    break;
	  case linear_rgbx:
	    for(int y=0;y<h;y++)  
	      for(int x=0;x<w;x++) {
	      	unsigned char red = *data++;
	      	unsigned char green = *data++;
	      	unsigned char blue = *data++;
//	      	unsigned char x = *data++;
	      	pix[y][x] = ColorRGB(red, green, blue);
//	        pix[y][x].red=   *data++;
//	        pix[y][x].green= *data++;
//	        pix[y][x].blue=  *data++;
	         data++;
	      }
	    break;  
	}
}

void TDib::overwrite(int w, int h, unsigned char *data, color_pack_t packing) {
	TDib::TPixels pix= get_pixels();
	switch(packing) {
	  case linear_gray:
	    for(int y=0;y<h;y++)  
	      for(int x=0;x<w;x++) {
	        unsigned char gray= *data++;
	        pix[y][x]= ColorRGB(gray,gray,gray);
	      }
	    break;
	  case linear_rgb:
	    for(int y=0;y<h;y++)  
	      for(int x=0;x<w;x++) {
	        pix[y][x].red=   *data++;
	        pix[y][x].green= *data++;
	        pix[y][x].blue=  *data++;
	      }
	    break;
	  case linear_rgbx:
	    for(int y=0;y<h;y++)  
	      for(int x=0;x<w;x++) {
	      	unsigned char red = *data++;
	      	unsigned char green = *data++;
	      	unsigned char blue = *data++;
	      	pix[y][x] = ColorRGB(red, green, blue);
	         data++;
	      }
	    break;  
	}
}

void TDib::prepare_pixels() {
	int rowstride= gdk_pixbuf_get_rowstride (m_pixbuf);
	int h= get_height();
	unsigned char *pixels=  gdk_pixbuf_get_pixels(m_pixbuf);
	m_pixels= (TScanLine*)new TScanLine[h];
	for(int i=0; i<h; i++)
	  m_pixels[i]= (TScanLine)(pixels + i*rowstride);
}

void TDib::destroy() {
	if(m_pixels != 0) {
	  delete[] m_pixels;
	  m_pixels= 0;
	}  
	if(m_pixbuf != 0) {
	  gdk_pixbuf_unref(m_pixbuf);
	  m_pixbuf= 0;
	}  
}

/* Old version - deprecated
void TDib::copy_from(smart<TDib> src) {
  int width = get_width(), height = get_height();
  int src_width = src->get_width() < width ? src->get_width():width;
  int src_height = src->get_height() < height ? src->get_height():height ;
  TDib::TPixels pix = get_pixels();
  TDib::TPixels src_pix = src->get_pixels();
  
  
  for (register int y = 0; y < src_height; y++)
    for (register int x = 0; x < src_width; x++)
      pix[y][x] = src_pix[y][x];

  for (register int y = src_height; y < height; y++)
    for (register int x = src_width; x < width; x++)
      pix[y][x] = ColorRGB(0,0,0);
}
*/

void TDib::copy_from(smart<TDib> src) {
  destroy();
  m_pixbuf = gdk_pixbuf_copy(src->get_pixmap());
  if (m_pixbuf != 0)
    prepare_pixels();
}

const GdkPixbuf *TDib::get_pixmap(){
  return m_pixbuf;
}

unsigned char *TDib::get_raw_data() {
  return gdk_pixbuf_get_pixels(m_pixbuf);
}

unsigned char *TDib::get_grayscale_raw_data() {
  int width = get_width(), height = get_height();
  unsigned char *res = new unsigned char[ width * height ];
  register int ofs = 0;
  TDib::TPixels pix = get_pixels();
  
  for (register int y = 0; y < height; y++)
    for (register int x = 0; x < width; x++)
      res[ofs++] = pix[y][x].red;
  return res;
}

void TDib::get_grayscale_raw_data(unsigned char *dest) {
  int width = get_width(), height = get_height();
  register int ofs = 0;
  TDib::TPixels pix = get_pixels();
  
  for (register int y = 0; y < height; y++)
    for (register int x = 0; x < width; x++)
      dest[ofs++] = pix[y][x].red;
}

bool TDib::is_null() const {
	return m_pixbuf == 0;
}

TDib::TPixels TDib::get_pixels() const {
	return m_pixels;
}

int TDib::get_width() const {
	 return gdk_pixbuf_get_width(m_pixbuf);
}

int TDib::get_height() const {
	return gdk_pixbuf_get_height(m_pixbuf);
}

void TDib::PutPixel(int x, int y, ColorRGB col) {
  int width = gdk_pixbuf_get_width(m_pixbuf);
  int height = gdk_pixbuf_get_height(m_pixbuf);
  if (x >= 0 && x < width && y >= 0 && y < height)
    m_pixels[y][x] = col;
}

ColorRGB TDib::GetPixel(int x, int y) {
  ColorRGB col(0,0,0);
  int width = gdk_pixbuf_get_width(m_pixbuf);
  int height = gdk_pixbuf_get_height(m_pixbuf);
  if (x >= 0 && x < width && y >= 0 && y < height)
    col = m_pixels[y][x];
  return col;
}

void TDib::draw(Gdk_Drawable &drawable) const {
	Gdk_GC gc(drawable);
	gdk_pixbuf_render_to_drawable(
	  m_pixbuf,drawable.gdkobj(),gc.gdkobj(),
	  0,0, 0,0, get_width(),get_height(),
	  GDK_RGB_DITHER_MAX,0,0);
}

void TDib::draw(
  Gdk_Drawable &drawable, int src_x,int src_y,
  int dest_x,int dest_y, int width,int height) const {
	Gdk_GC gc(drawable);
	if(src_x + width > get_width())
	  width= get_width()-src_x;
	if(width <= 0)
	  return;  
	if(src_y + height > get_height())
	  height = get_height()-src_y;
	if(height <= 0)
	  return;  
	gdk_pixbuf_render_to_drawable(
	  m_pixbuf,drawable.gdkobj(),gc.gdkobj(),
	  src_x,src_y, dest_x,dest_y, width,height,
	  GDK_RGB_DITHER_MAX,0,0);
}

TDib* TDib::scale(int w,int h,TDib::interp_t) {
	return new TDib( gdk_pixbuf_scale_simple(m_pixbuf,w,h,(GdkInterpType)tiles_interp) );
}

TDib *TDib::subImage(int x1, int y1, int x2, int y2) {
  TDib *temp = new TDib((x2 - x1) + 1, (y2 - y1) + 1);
  TDib::TPixels temppix = temp->get_pixels();
  
  int x,y;
  for (y = y1; y <= y2; y++)
    for (x = x1; x <= x2; x++) 
      temppix[y-y1][x-x1] = m_pixels[y][x];
  
  return temp;
}

Tina::Imrect *TDib::toImrect() {
  int width = get_width(), height = get_height();
  Tina::Imregion region;
  region.lx = 0; region.ly = 0;
  region.ux = width; region.uy = height;
  
  Tina::Imrect *outputImage =  Tina::im_alloc(height, width, &region, Tina::uchar_v);
  int data;
  
  for (register int y = 0; y < height; y++)
    for (register int x = 0; x < width; x++) {
      data = m_pixels[y][x].red;
      Tina::im_put_pix(data, outputImage, y, x);
    }
  return outputImage;
}

Tina::Imrect *TDib::toImrect(bool average) {
  int width = get_width(), height = get_height();
  Tina::Imregion region;
  region.lx = 0; region.ly = 0;
  region.ux = width; region.uy = height;
  
  Tina::Imrect *outputImage =  Tina::im_alloc(height, width, &region, Tina::uchar_v);
  ColorRGB col;
  int data;
  
  for (register int y = 0; y < height; y++)
    for (register int x = 0; x < width; x++) {
      col = m_pixels[y][x];
      if (average) { data = (col.red + col.green + col.blue) / 3; } else data = (int )col.red;
      Tina::im_put_pix(data, outputImage, y, x);
    }
  return outputImage;
}

void TDib::vertical_line(int x,int y1,int y2,ColorRGB color) {
	if(y1>y2) {
		int t= y1;
		y1= y2;
		y2= t;
	}	
	
	// Clip
	int width = get_width(), height = get_height();
	if (x < 0) x = 0; else if (x >= width) x = width - 1;
	if (y1 < 0) y1 = 0;
	if (y2 >= height) y2 = height - 1;	
	
	for(int y=y1; y<=y2; y++)
	  m_pixels[y][x]= color;
}

void TDib::vertical_line(int x,ColorRGB color) {
	vertical_line(x,0,get_height()-1,color);
}

void TDib::horizontal_line(int y,int x1, int x2,ColorRGB color) {
	if (x1 > x2) {
		int t= x1;
		x1= x2;
		x2= t;
	}	
	
	// Clip
	int width = get_width(), height = get_height();	
	if (y < 0) y = 0; else if (y >= height) y = height - 1;
	if (x1 < 0) x1 = 0;
	if (x2 >= width) x2 = width - 1;
	
	for(int x=x1; x<=x2; x++)
	  m_pixels[y][x]= color;
}

void TDib::horizontal_line(int y,ColorRGB color) {
	horizontal_line(y,0,get_width()-1,color);
}

void TDib::draw_rectangle(int x1,int y1,int x2,int y2,ColorRGB color) {
	horizontal_line(y1,x1,x2,color);
	horizontal_line(y2,x1,x2,color);
	vertical_line(x1,y1,y2,color);
	vertical_line(x2,y1,y2,color);
}

void TDib::FillRect(int x1, int y1, int x2, int y2, ColorRGB color) {
  if (x1 > x2) { int t = x2; x2 = x1; x1 = t; }
  if (y1 > y2) { int t = y2; y2 = y1; y1 = t; }
  
  // Clip
  int width = get_width(), height = get_height();
  if (x1 < 0) x1 = 0; 
  if (x2 >= width) x2 = width - 1;
  
  if (y1 < 0) y1 = 0;
  if (y2 >= height) y2 = height - 1;

  int i,j;
  for (i = x1; i <= x2; i++) 
    for (j = y1; j <= y2; j++)
      m_pixels[j][i] = color;
}

void TDib::line(int x1,int y1,int x2,int y2,ColorRGB color) {
    int width = get_width(), height = get_height();
    
    double slope = ((double)y2-(double)y1)/((double)x2-(double)x1);
    if(x1 > x2) {
      int tempx= x1;
      x1 = x2;
      x2 = tempx;
      int tempy= y1;
      y1 = y2;
      y2 = tempy;
    }
    int x=x1;
    int y=y1;
    int range, rangex, rangey, dx, dy;

    if(slope >= 0.0 && slope <= 1.0) {
      range= rangex= x2 - x1;
      rangey = y2 - y1;
      dx = 2 * rangex;
      dy = 2 * rangey;
      for(int i=0; i<=range; i++) {
        if (x >= 0 && x < width &&
        	y >= 0 && y < height)
              m_pixels[y][x]= color;
        x++;
        rangex -= dy;
        if(rangex < 0) {
          y++;
          rangex += dx;
        }
      }
    } 
    else
    if(slope <= 0.0 && slope >= -1.0) {
      range= rangex = x2 - x1;
      rangey= y2 - y1;
      dx= 2 * rangex;
      dy= 2 * rangey;
      for(int i=0; i<=range; i++) {
        if (x >= 0 && x < width &&
        	y >= 0 && y < height)
              m_pixels[y][x]= color;
        x++;
        rangex += dy;
        if(rangex < 0) {
          y--;
          rangex += dx;
        }
      }
    }
    else
    if (slope > 1.0) {
      range= rangey = y2 - y1;
      rangex= x2 - x1;
      dx= 2 * rangex;
      dy= 2 * rangey;
      for(int i=0; i<=range; i++) {
        if (x >= 0 && x < width &&
        	y >= 0 && y < height)
              m_pixels[y][x]= color;
        y++;
        rangey -= dx;
        if (rangey < 0) {
          x++;
          rangey += dy;
        }
      }
    }
    else
    if (slope < -1.0) {
      range= rangey = y2 - y1;
      rangex= x2 - x1;
      dx = 2 * rangex;
      dy = 2 * rangey;
      for(int i=0; i>=range; i--) {
        if (x >= 0 && x < width &&
        	y >= 0 && y < height)
              m_pixels[y][x]= color;
        y--;
        rangey += dx;
        if (rangey > 0) {
          x++;
          rangey += dy;
        }
      }
    }  
}

void TDib::draw_ellipse(int xc,int yc,int rx, int ry,ColorRGB color) {
    int x= 0;
    int y= rx;
    int s= 3 - 2*ry;
	int xe;
	double ratio= (double)ry/(double)rx;
    while (x <= y) {
    	
	  xe= (int)(x*ratio);
      m_pixels[ xe+yc][ y+xc]= color;
      m_pixels[ xe+yc][-y+xc]= color;
      m_pixels[-xe+yc][ y+xc]= color;
      m_pixels[-xe+yc][-y+xc]= color;
	
	  xe= (int)(y*ratio);
      m_pixels[ xe+yc][ x+xc]= color;
      m_pixels[ xe+yc][-x+xc]= color;
      m_pixels[-xe+yc][ x+xc]= color;
      m_pixels[-xe+yc][-x+xc]= color;

      if(s<0)
        s += 4*(x++) + 6;
      else
        s+= 4*(x++ - y--) + 10;
	}          
}

void TDib::draw_hyperbola(int xc,int yc,int rx, int ry,ColorRGB color) {
/*	rx /= 2;
  ry /= 2;
  int x = rx;
  int y = ry;
	int a = (rx*rx - ry*ry);
  int s =  ( 2*ry - 3)/a;
	while (x*x >= a && y >= 0) {
      m_pixels[(int)y+yc] [(int) x+xc]= color;
      m_pixels[(int) y+yc][(int)-x+xc]= color;
      m_pixels[(int)-y+yc][(int) x+xc]= color;
      m_pixels[(int)-y+yc][(int)-x+xc]= color;
	
      if(s<0)
        s += (2*(y--) - 3);
      else
        s+= (2*(y-- - x--) - 1);
	}  */
	
  rx /= 2;
  ry /= 2;
	float a = 4*rx/5;
	float b = 4*ry/3;
  float ratio = (b*b)/(a*a);
  float x = a;
  float y = 0;
  float s = 1/a + 1/(4*a*a) - 1/(b*b);
	while (x <= rx && y <= ry) {
      m_pixels[(int)y+yc] [(int) x+xc]= color;
      m_pixels[(int) y+yc][(int)-x+xc]= color;
      m_pixels[(int)-y+yc][(int) x+xc]= color;
      m_pixels[(int)-y+yc][(int)-x+xc]= color;
	
      if(s>0)
        s += -2*(y++) - 3;
      else
        s += ratio*(2*x++ + 2) -2*y++ - 3;
	}          
}

void TDib::save_as_text(std::string filename) {
  int x,y, width = get_width(), height = get_height();
  FILE *file = fopen(filename.c_str(), "wt");
  
  fprintf(file, "%d %d\n", width, height);
  
  for (y = 0; y < height; y++)
    for (x = 0; x < width; x++) 
      fprintf(file, "%d %d %d\n", m_pixels[y][x].red, m_pixels[y][x].green, m_pixels[y][x].blue);
  
  fclose( file );
}

void TDib::load_from_text(std::string filename) {
  int x,y, width = get_width(), height = get_height();
  int r,g,b;
  FILE *file = fopen(filename.c_str(), "rt");
  
  fscanf(file, "%d %d\n", &width, &height);
  std::cerr << "Width: " << width << " Height: " << height << "\n";
  
  for (y = 0; y < height; y++)
    for (x = 0; x < width; x++) {
      fscanf(file, "%d %d %d\n", &r, &g, &b);
      m_pixels[y][x].red = (unsigned char )r;
      m_pixels[y][x].green = (unsigned char )g;
      m_pixels[y][x].blue = (unsigned char )b;
    }
  
  fclose( file );
}

void TDib::save_as_bin(std::string filename) {
  int x,y, width = get_width(), height = get_height();
  FILE *file = fopen(filename.c_str(), "wb");
  
  fwrite( &width, sizeof(int), 1, file );
  fwrite( &height, sizeof(int), 1, file );
  
  for (y = 0; y < height; y++)
    for (x = 0; x < width; x++) 
      fwrite( &m_pixels[y][x].red, sizeof(unsigned char), 1, file );
      //fprintf(file, "%d %d %d\n", m_pixels[y][x].red, m_pixels[y][x].green, m_pixels[y][x].blue);
  
  fclose( file );
}

void TDib::load_from_bin(std::string filename) {
  int x,y, width = get_width(), height = get_height();
  //int r,g,b;
  unsigned char red;
  FILE *file = fopen(filename.c_str(), "rb");
  
  //fscanf(file, "%d %d\n", &width, &height);
  fread( &width, sizeof(width), 1, file );
  fread( &height, sizeof(height), 1, file );
  std::cerr << "Width: " << width << " Height: " << height << "\n";
  
  for (y = 0; y < height; y++)
    for (x = 0; x < width; x++) {
      //fscanf(file, "%d %d %d\n", &r, &g, &b);
      fread( &red, sizeof(unsigned char), 1, file );
      m_pixels[y][x].red = red;
      m_pixels[y][x].green = red;
      m_pixels[y][x].blue = red;
    }
  
  fclose( file );
}


void TDib::save_as_pgm(std::string filename) {
  int x,y, width = get_width(), height = get_height();
  FILE *file = fopen(filename.c_str(), "wb");
  
   // write PGM header
  fprintf( file, "P5\n%d %d\n255\n", width, height );

  for (y = 0; y < height; y++)
    for (x = 0; x < width; x++) 
      fwrite( &m_pixels[y][x].red, sizeof(unsigned char), 1, file );
      //fprintf(file, "%d %d %d\n", m_pixels[y][x].red, m_pixels[y][x].green, m_pixels[y][x].blue);
  
  fclose( file );
}

void TDib::load_from_pgm(std::string filename) {
  int x,y, width, height;
  //int r,g,b;
  unsigned char red;
  unsigned int max_val;

  FILE *file = fopen(filename.c_str(), "rb");
  
  if (!file) { 
    std::cerr << "Can't open image file " << filename << std::endl;
    return;
  }

  //Read PGM header
  if (fgetc(file) != 'P' || fgetc(file) != '5'){
    std::cerr << "image file \"" << filename << "\" is not a binary PPM (no P5 header)\n";
    return;
  }

  skipWhiteSpace (filename,file);
  fscanf( file, "%d", &width );
  skipWhiteSpace (filename,file);
  fscanf( file, "%d", &height );
  skipWhiteSpace (filename,file);
  fscanf( file, "%d\n", &max_val );

  if(max_val != 255){
    std::cerr << "image file \"" << filename << "\" is not 255 gray range\n";
    return;
  }

  std::cerr << "Width: " << width << " Height: " << height << "\n";
  
  for (y = 0; y < height; y++)
    for (x = 0; x < width; x++) {
      //fscanf(file, "%d %d %d\n", &r, &g, &b);
      fread( &red, sizeof(unsigned char), 1, file );
      m_pixels[y][x].red = red;
      m_pixels[y][x].green = red;
      m_pixels[y][x].blue = red;
    }
  
  fclose( file );
}

void TDib::save_as_ppm(std::string filename) {
  int x,y, width = get_width(), height = get_height();
  FILE *file = fopen(filename.c_str(), "wb");
  
   // write PGM header
  fprintf( file, "P6\n%d %d\n255\n", width, height );

  for (y = 0; y < height; y++)
    for (x = 0; x < width; x++) {
      fwrite( &m_pixels[y][x].red, sizeof(unsigned char), 1, file );
      fwrite( &m_pixels[y][x].green, sizeof(unsigned char), 1, file );
      fwrite( &m_pixels[y][x].blue, sizeof(unsigned char), 1, file );
    }
      //fprintf(file, "%d %d %d\n", m_pixels[y][x].red, m_pixels[y][x].green, m_pixels[y][x].blue);
  
  fclose( file );
}

void TDib::load_from_ppm(std::string filename) {
  int x,y, width, height;
  //int r,g,b;
  unsigned char r,g,b;
  unsigned int max_val;

  FILE *file = fopen(filename.c_str(), "rb");
  
  if (!file) { 
    std::cerr << "Can't open image file " << filename << std::endl;
    return;
  }

  //Read PGM header
  if (fgetc(file) != 'P' || fgetc(file) != '6'){
    std::cerr << "image file \"" << filename << "\" is not a binary PPM (no P6 header)\n";
    return;
  }

  skipWhiteSpace (filename,file);
  fscanf( file, "%d", &width );
  skipWhiteSpace (filename,file);
  fscanf( file, "%d", &height );
  skipWhiteSpace (filename,file);
  fscanf( file, "%d\n", &max_val );

  if(max_val != 255){
    std::cerr << "image file \"" << filename << "\" is not 255 gray range\n";
    return;
  }

  std::cerr << "Width: " << width << " Height: " << height << "\n";
  
  for (y = 0; y < height; y++)
    for (x = 0; x < width; x++) {
      //fscanf(file, "%d %d %d\n", &r, &g, &b);
      fread( &r, sizeof(unsigned char), 1, file );
      fread( &g, sizeof(unsigned char), 1, file );
      fread( &b, sizeof(unsigned char), 1, file );
      m_pixels[y][x].red = r;
      m_pixels[y][x].green = g;
      m_pixels[y][x].blue = b;
    }
  
  fclose( file );
}

void TDib::rotate_sidewards(int distance) {  
  register int x,y;
  int width = get_width(), height = get_height(), dest;
  TDib tempimg(width, height);
  TDib::TPixels pix = tempimg.get_pixels();
  if (distance > 0) 
    for (y = 0; y < height; y++)
      for (x = 0; x < width; x++) {
        dest = (x + distance) % width;
        pix[y][dest] = m_pixels[y][x];
      }
  else // distance < 0
    for (y = 0; y < height; y++)
      for (x = 0; x < width; x++) {
        dest = x + distance; if (dest < 0) dest += width;
        pix[y][dest] = m_pixels[y][x];
      }
      
  for (y = 0; y < height; y++)
    for (x = 0; x < width; x++)
      m_pixels[y][x] = pix[y][x];
}

void TDib::rotate_vertical(int distance) {  
  register int x,y;
  int width = get_width(), height = get_height(), dest;
  TDib tempimg(width, height);
  TDib::TPixels pix = tempimg.get_pixels();
  if (distance > 0) 
    for (y = 0; y < height; y++)
      for (x = 0; x < width; x++) {
        dest = (y + distance) % height;
        pix[dest][x] = m_pixels[y][x];
      }
  else // distance < 0
    for (y = 0; y < height; y++)
      for (x = 0; x < width; x++) {
        dest = y + distance; if (dest < 0) dest += height;
        pix[dest][x] = m_pixels[y][x];
      }
      
  for (y = 0; y < height; y++)
    for (x = 0; x < width; x++)
      m_pixels[y][x] = pix[y][x];
}

void TDib::increaseBrightness(int incr) {
  int width = get_width(), height = get_height();
  ColorRGB temp;
  for (register int y = 0; y < height; y++)
    for (register int x = 0; x < width; x++) {
      temp = m_pixels[y][x];
      temp.red = (unsigned char)(temp.red + incr);
      temp.green = (unsigned char)(temp.green + incr);
      temp.blue = (unsigned char)(temp.blue + incr);
      m_pixels[y][x] = temp;
    }
}

/*
void TDib::floodfill(int x1, int y1, ColorRGB color) {
	int width = get_width(), height = get_height();
	int x,y;	
	
    for (x = x1; x < width; x++) 
      if (m_pixels[y1][x].red != 0) 
        m_pixels[y1][x] = color;
      else {
        if (x >= 0 && x < width) { 
          if (y1 > 0 && m_pixels[y1-1][x].red != 0)
            floodfill(x, y1-1, color);           
      	if (y1 < height - 1 && m_pixels[y1+1][x].red != 0)
	        floodfill(x, y1+1, color);
	    }
	      
	    break;
	  }
        
    if (x1 >= 0) {
      for (x = x1 - 1; x >= 0; x--) 
        if (m_pixels[y1][x].red != 0)
		   m_pixels[y1][x] = color;
		   
	  if (y1 > 0 && m_pixels[y1-1][x].red != 0)
        floodfill(x, y1-1, color);
           
	  if (y1 < height - 1 && m_pixels[y1+1][x].red != 0)
		floodfill(x, y1+1, color);
	}	   
		
      else {
		if (y1>y3) if (my_color[x-x3 +  (y1-1-y3)*w1] == 0 && pix2[y1-1][x].red!=0)
 	 	floodfill(x, y1-1, x2, y2, x3, y3, dib2, my_color, colors, areas);
		if (y1<y2-1) if(my_color[x-x3 +  (y1+1-y3)*w1] == 0 && pix2[y1+1][x].red!=0)
		  floodfill(x, y1+1, x2, y2, x3, y3, dib2, my_color, colors, areas);    	
        break;
      }
	if (y1>y3) if (my_color[x1-x3 +  (y1-1-y3)*w1] == 0 && pix2[y1-1][x1].red!=0)
  	floodfill(x1, y1-1, x2, y2, x3, y3, dib2, my_color, colors, areas);
	if (y1<y2-1) if(my_color[x1-x3 +  (y1+1-y3)*w1] == 0 && pix2[y1+1][x1].red!=0)
	  floodfill(x1, y1+1, x2, y2, x3, y3, dib2, my_color, colors, areas);
}
*/

int TDib::SelectPolySegment(int *x, int *y, char *SegmentUsed, int NumPts, int *UpX, int *UpY, int *LowX, int *LowY) {
  int i,j = 1, Segment = -1, lowestY = 1000;
  for (i = 0; i < NumPts; i++) {
	if (!SegmentUsed[i]) {
	  if (y[i] < lowestY) {
		lowestY = y[i]; Segment = i;
		*UpX = x[i]; *UpY = y[i];
		*LowX = x[j]; *LowY = y[j];
	  }
	  if (y[j] < lowestY) {
		lowestY = y[j]; Segment = i;
		*UpX = x[j]; *UpY = y[j];
		*LowX = x[i]; *LowY = y[i];
	  }
	} // If !SegmentUsed[i]
	j = (j + 1) % NumPts;
  }

  return Segment;
}

void TDib::FillPoly(int *x, int *y, int NumPts, ColorRGB col) {
  char *SegmentUsed = new char[NumPts];
  int i, Seg1, Seg2, UpX,UpY, LowX, LowY1, LowY2, dy;
  float m1, m2, curx1,curx2,cury;
  for (i = 0; i < NumPts; i++) SegmentUsed[i] = 0;

  // Find the segment on the uppermost coord
  dy = 0;
  while (!dy) {
	Seg1 = SelectPolySegment(x,y, SegmentUsed, NumPts, &UpX, &UpY, &LowX, &LowY1);
	if (Seg1 == -1) { delete SegmentUsed; return; }
	// Mark the segment
	SegmentUsed[ Seg1 ] = 1;
	// Get the slope
	dy = LowY1 - UpY;
	if (dy)	{
	  m1 = (LowX - UpX)/(float )dy;
	  curx1 = UpX; cury = UpY;
	}
  }

  // Find the segment on the uppermost coord
  dy = 0;
  while (!dy) {
	Seg2 = SelectPolySegment(x,y, SegmentUsed, NumPts, &UpX, &UpY, &LowX, &LowY2);
	if (Seg2 == -1) { delete SegmentUsed; return; }
	// Mark the segment
	SegmentUsed[ Seg2 ] = 1;
	// Get the slope
	dy = LowY2 - UpY;
	if (dy) {
	  m2 = (LowX - UpX)/(float )dy;
	  curx2 = UpX;
	}
  }

  // Cycle to paint polygon
  while (Seg1 != -1 || Seg2 != -1) {
	//Line( (int )curx1, (int )cury, (int )curx2, (int )cury, col );
	horizontal_line( (int )cury, (int )curx1, (int )curx2, col );
	curx1 = curx1 + m1;
	curx2 = curx2 + m2;
	cury = cury + 1;

	// Replace segments?
	if (cury >= LowY1) {
	  dy = 0;
	  while (!dy) {
		Seg1 = SelectPolySegment(x,y, SegmentUsed, NumPts, &UpX, &UpY, &LowX, &LowY1);
		if (Seg1 == -1) break;
		// Mark the segment
		SegmentUsed[ Seg1 ] = 1;
		// Get the slope
		dy = LowY1 - UpY;
		if (dy)	{
		  m1 = (LowX - UpX)/(float )dy;
		  curx1 = UpX;
		}
	  }
	}

	if (cury >= LowY2) {
	  dy = 0;
	  while (!dy) {
		Seg2 = SelectPolySegment(x,y, SegmentUsed, NumPts, &UpX, &UpY, &LowX, &LowY2);
		if (Seg2 == -1) break;
		// Mark the segment
		SegmentUsed[ Seg2 ] = 1;
		// Get the slope
		dy = LowY2 - UpY;
		if (dy) {
		  m2 = (LowX - UpX)/(float )dy;
		  curx2 = UpX;
		}
	  }
	}
  }
  // Draw the "tail" of the polygon
  //Line( (int )curx1, (int )cury, (int )curx2, (int )cury, col );
  horizontal_line( (int )cury, (int )curx1, (int )curx2, col );

  delete SegmentUsed;
}

void TDib::FloodFill(int x, int y, ColorRGB Col) {
  ColorRGB BackCol = m_pixels[y][x];
  FloodFill(x, y, Col, BackCol);
}

/*
void TDib::FloodFill(int x, int y, ColorRGB Col, ColorRGB BackCol) {
  //if (x == 122 && y == 33) {
    std::cerr << "(" << x << ", " << y << ")" << std::endl;
  //  std::cerr << "Width: " << Width << ", Height: " << Height << std::endl;
  //}
  
  //int w = get_width(), h = get_height();
  if (x < 0 || x >= Width || y < 0 || y >= Height) return;

  if (m_pixels[y][x] != BackCol) return;
  //std::cerr << "(" << x << ", " << y << ")" << std::endl;
  

  m_pixels[y][x] = Col;
  int initx = x;
  if (y - 1 >= 0)
    if (m_pixels[y-1][x] == BackCol) FloodFill(x, y-1, Col, BackCol);    
  if (y + 1 < Height)
    if (m_pixels[y+1][x] == BackCol) FloodFill(x, y+1, Col, BackCol);
  
  x++;  
  while (x < Width) {
    if (m_pixels[y][x] == BackCol)
      m_pixels[y][x] = Col;
    else
      break;

    if (y - 1 >= 0)
      if (m_pixels[y-1][x] == BackCol) FloodFill(x, y-1, Col, BackCol);
  
    if (y + 1 < Height)
      if (m_pixels[y+1][x] == BackCol) FloodFill(x, y+1, Col, BackCol);
    x++;
  }

  x = initx - 1;
  while (x >= 0) {    
    if (m_pixels[y][x] == BackCol)
      m_pixels[y][x] = Col;
    else
      break;

    if (y - 1 >= 0)
      if (m_pixels[y-1][x] == BackCol) FloodFill(x, y-1, Col, BackCol);
      
    if (y + 1 < Height)
      if (m_pixels[y+1][x] == BackCol) FloodFill(x, y+1, Col, BackCol);
    x--;
  }
}
*/

void TDib::FloodFill(int x, int y, ColorRGB Col, ColorRGB BackCol) {
  int initx = x, x0,x1;
  while (x >= 0) {
    if (m_pixels[y][x] == BackCol) 
      m_pixels[y][x] = Col;
    else
      break;
    x--;
  }
  x0 = x + 1;
  
  x = initx + 1;
  while (x < Width) {
    if (m_pixels[y][x] == BackCol) 
      m_pixels[y][x] = Col;
    else
      break;
    x++;
  }
  x1 = x - 1;
  
  if (y - 1 >= 0)
    for (x = x0; x <= x1; x++)
      if (m_pixels[y-1][x] == BackCol) FloodFill(x, y-1, Col, BackCol);

  if (y + 1 < Height)
    for (x = x0; x <= x1; x++)
      if (m_pixels[y+1][x] == BackCol) FloodFill(x, y+1, Col, BackCol);      
}

void TDib::clear(ColorRGB color){
  int i,j, width = get_width(), height = get_height();
  for (i = 0; i < width; i++) 
    for (j = 0; j < height; j++)
      m_pixels[j][i] = color;
}


#ifndef __color
#define __color

struct ColorHSB;

struct ColorRGB {
  unsigned char red;
  unsigned char green;
  unsigned char blue;

  ColorRGB();
  ColorRGB(int r,int g,int b);
 
  ColorHSB toHSB() const;

  unsigned char & operator[] (int i);

  int intensity() const;

  bool operator == (ColorRGB lcolor) const;
  bool operator != (ColorRGB lcolor) const;
};

//------------------------------------------------------------------------------

struct ColorHSB {
  float hue;
  float saturation;
  float brightness;

  ColorHSB();
  ColorHSB(float hue,float saturation,float brightness);

  ColorRGB toRGB() const;

  float& operator[] (int i);

  bool operator == (ColorHSB lcolor) const;
  bool operator != (ColorHSB lcolor) const;
};

inline
unsigned char & ColorRGB::operator[] (int i) {
  return ((unsigned char*)this)[i];
}

inline
float& ColorHSB::operator[] (int i) {
  return ((float*)this)[i];
}

#endif


#include <math.h>
#include "color.h"

ColorRGB::ColorRGB() {
  blue= green= red= 0;
}

ColorRGB::ColorRGB(int r,int g,int b) {
  red= (unsigned char)r;
  green= (unsigned char)g;
  blue= (unsigned char)b;
}


ColorHSB ColorRGB::toHSB() const {
  ColorHSB hsb;
  int cmax = (red > green) ? red : green;
  if(blue > cmax)
    cmax = blue;
  int cmin = (red < green) ? red : green;
  if(blue < cmin)
    cmin = blue;

  hsb.brightness= ((float) cmax) / 255.0f;
  if(cmax != 0)
    hsb.saturation = ((float) (cmax - cmin)) / ((float) cmax);
  else
    hsb.saturation = 0;
  if(hsb.saturation == 0)
    hsb.hue = 0;
  else {
    float redc = ((float) (cmax - red)) / ((float) (cmax - cmin));
    float greenc = ((float) (cmax - green)) / ((float) (cmax - cmin));
    float bluec = ((float) (cmax - blue)) / ((float) (cmax - cmin));
    if(red == cmax)
      hsb.hue = bluec - greenc;
    else
    if(green == cmax)
      hsb.hue = 2.0f + redc - bluec;
    else
      hsb.hue = 4.0f + greenc - redc;
    hsb.hue /= 6.0f;
    if(hsb.hue < 0)
      hsb.hue+= 1.0f;
  }
  return hsb;
}

bool ColorRGB::operator == (ColorRGB lcolor) const {
  return
    red == lcolor.red &&
    green == lcolor.green &&
    blue == lcolor.blue;
}

bool ColorRGB::operator != (ColorRGB lcolor) const {
  return
    red != lcolor.red ||
    green != lcolor.green ||
    blue != lcolor.blue;
}

int ColorRGB::intensity() const {
  return (int)(
    0.072169*red +
    0.715160*green +
    0.21267*blue);
}
//------------------------------------------------------------------------------

ColorHSB::ColorHSB() {
  hue= saturation= brightness= 0;
}

ColorHSB::ColorHSB(float h,float s,float i) {
  hue= h;
  saturation= s;
  brightness= i;
}

ColorRGB ColorHSB::toRGB() const {
  ColorRGB rgb;
  if(saturation == 0) {
    rgb.red= rgb.green= rgb.blue= (int) (brightness * 255.0f + 0.5f);
  }
  else {
    float h = (hue - (float)floor(hue)) * 6.0f;
    float f = h - (float)floor(h);
    float p = brightness * (1.0f - saturation);
    float q = brightness * (1.0f - saturation * f);
    float t = brightness * (1.0f - (saturation * (1.0f - f)));
    switch((int) h) {
      case 0:
	rgb.red = (int) (brightness * 255.0f + 0.5f);
	rgb.green = (int) (t * 255.0f + 0.5f);
	rgb.blue = (int) (p * 255.0f + 0.5f);
	break;
      case 1:
	rgb.red = (int) (q * 255.0f + 0.5f);
	rgb.green = (int) (brightness * 255.0f + 0.5f);
	rgb.blue = (int) (p * 255.0f + 0.5f);
	break;
      case 2:
	rgb.red = (int) (p * 255.0f + 0.5f);
	rgb.green = (int) (brightness * 255.0f + 0.5f);
	rgb.blue = (int) (t * 255.0f + 0.5f);
	break;
      case 3:
	rgb.red = (int) (p * 255.0f + 0.5f);
	rgb.green = (int) (q * 255.0f + 0.5f);
	rgb.blue = (int) (brightness * 255.0f + 0.5f);
	break;
      case 4:
	rgb.red = (int) (t * 255.0f + 0.5f);
	rgb.green = (int) (p * 255.0f + 0.5f);
	rgb.blue = (int) (brightness * 255.0f + 0.5f);
	break;
      case 5:
	rgb.red= (int) (brightness * 255.0f + 0.5f);
	rgb.green = (int) (p * 255.0f + 0.5f);
	rgb.blue = (int) (q * 255.0f + 0.5f);
	break;
    }
  }
  return rgb;
}

bool ColorHSB::operator == (ColorHSB lcolor) const {
  return
    hue == lcolor.hue &&
    saturation == lcolor.saturation &&
    brightness == lcolor.brightness;
}

bool ColorHSB::operator != (ColorHSB lcolor) const {
  return
    hue != lcolor.hue ||
    saturation != lcolor.saturation ||
    brightness != lcolor.brightness;
}
//------------------------------------------------------------------------------



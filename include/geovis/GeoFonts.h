#ifndef GEO_FONTS
#define GEO_FONTS

#include <gtk--/window.h>
#include <gtk--/drawingarea.h>

#include <string>
#include <vector>

#include "color.h"

struct coordenada {
  short x,y;
  coordenada(short _X, short _Y) {
    x = _X;
    y = _Y;
  }
};

class GeoFonts {

    std::vector<coordenada> vCoord;
    std::vector<std::string> vMsg;
    std::vector<ColorRGB> vCol;
    std::vector<unsigned char> vFontSize;
    std::vector<unsigned short> vIdT;

    unsigned short idText;

    Gdk_Window *window;
    Gdk_GC gc;
    Gdk_Font font;
    Gdk_Color gdkCol;

  public:

    GeoFonts(Gdk_Window *gdkwin);
    ~GeoFonts();

    // Dibuja todos los textos
    void dibuja();

    // Inserta Texto, devuelve el identificador del texto
    int iText(short _x, short _y, std::string sMsg);
    int iText(short _x, short _y, std::string sMsg, ColorRGB col, unsigned char tam);

    // Borra el texto de acuerdo a su identificador
    void  dText(int idT);

};

#endif


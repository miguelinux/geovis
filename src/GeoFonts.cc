#include "GeoFonts.h"

GeoFonts::GeoFonts(Gdk_Window *gdkwin){
  window = gdkwin;
  gc.create( (*window) );
  font.create("-misc-fixed-medium-r-*-*-*-140-*-*-*-*-*-*");
  gdkCol.set_rgb_p(0.0, 0.0, 0.0);
  idText = 0;
}

GeoFonts::~GeoFonts(){
  font.release();
  vCoord.clear();
  vMsg.clear();
  vCol.clear();
  vFontSize.clear();
  vIdT.clear();
}

void GeoFonts::dibuja(){
  unsigned short cont;
  ColorRGB co(0,0,0);
  char cambio = 0; 
  for ( cont=0; cont < vMsg.size(); cont++ ) {
    if ( vCol[cont] != co ){
      gdkCol.set_rgb_p(vCol[cont].red/255.0, vCol[cont].green/255.0, vCol[cont].blue/255.0);
      gc.set_foreground( gdkCol );
      cambio |= 0x01;
    }
    switch ( vFontSize[cont] ) {
      case  75:
		font.release();
		font.create("-misc-fixed-medium-r-*-*-*-75-*-*-*-*-*-*");
      		cambio |= 0x02;
	      break;
      case 100:
		font.release();
		font.create("-misc-fixed-medium-r-*-*-*-100-*-*-*-*-*-*");
      		cambio |= 0x02;
	      break;
    };
    window->draw_text(font, gc, vCoord[cont].x, vCoord[cont].y, vMsg[cont].c_str(), vMsg[cont].size());
    if (cambio & 0x01) {
      gdkCol.set_rgb_p(0.0, 0.0, 0.0);
      gc.set_foreground( gdkCol );
    }
    if (cambio & 0x02) {
      font.release();
      font.create("-misc-fixed-medium-r-*-*-*-140-*-*-*-*-*-*");
    }
    cambio = 0;
  }
}

int GeoFonts::iText(short _x, short _y, std::string sMsg) {
  idText++;
  vCoord.push_back( coordenada(_x,_y) );
  vMsg.push_back( sMsg );
  vCol.push_back( ColorRGB(0,0,0) );
  vFontSize.push_back( (unsigned char) 140 );
  vIdT.push_back(idText);
  return ( idText );
}

int GeoFonts::iText(short _x, short _y, std::string sMsg, ColorRGB col, unsigned char tam) {
  idText++;
  vCoord.push_back( coordenada(_x,_y) );
  vMsg.push_back( sMsg );
  vCol.push_back( col );
  vFontSize.push_back( tam );
  vIdT.push_back(idText);
  return ( idText );
}

void  GeoFonts::dText(int idT) {
    unsigned short cont;
    for(cont=0; cont < vMsg.size(); cont++){
      if (idT == vIdT[cont]) break;
    }
    if (cont == vMsg.size()) return;
    std::vector<coordenada>::iterator iCoord=vCoord.begin();
    std::vector<std::string>::iterator iMsg=vMsg.begin();
    std::vector<ColorRGB>::iterator iCol=vCol.begin();
    std::vector<unsigned char>::iterator iFontSize=vFontSize.begin();
    std::vector<unsigned short>::iterator  iIdT=vIdT.begin();

    iCoord+=cont;
    iMsg+=cont;
    iCol+=cont;
    iFontSize+=cont;
    iIdT+=cont;

    vCoord.erase(iCoord);
    vMsg.erase(iMsg);
    vCol.erase(iCol);
    vFontSize.erase(iFontSize);
    vIdT.erase(iIdT);
}


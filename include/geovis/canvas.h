#ifndef CANVAS_H
#define CANVAS_H

#include <gtk--/window.h>
#include <gtk--/drawingarea.h>
#include "dib.h"

#include "GeoFonts.h"

class Canvas : public Gtk::DrawingArea {
	private:
	  //int width, height;
	  TDib *dib;
	  virtual gint expose_event_impl(GdkEventExpose* expose);
          Gdk_Window myWin;
	  bool iniciado;
	  
	public:
	  GeoFonts *fuente;
	  
	  Canvas(TDib *dibptr);
	  ~Canvas();

	  void Redraw();
	  void setDib(TDib *dibptr);
	  // Copia lo que esta en el window hacia el TDib
	  void win2dib();
	  //virtual void draw_impl(GdkRectangle *rect);
	  //gint button_press_event_impl(GdkEventButton *event);
};

#endif


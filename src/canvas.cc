#include "canvas.h"

Canvas::Canvas(TDib *dibptr) {
  dib = dibptr;
  size( dib->get_width(), dib->get_height() );
  set_events(GDK_EXPOSURE_MASK|
             GDK_BUTTON_PRESS_MASK|
             GDK_BUTTON_MOTION_MASK|
             GDK_POINTER_MOTION_HINT_MASK|
             GDK_BUTTON_PRESS_MASK|
             GDK_BUTTON_RELEASE_MASK);
  iniciado=false;
}

Canvas::~Canvas(){
  delete fuente;
}

gint Canvas::expose_event_impl(GdkEventExpose *event)
  {
   // we are CPU intensive so we should wait for the last event
   if (event->count>0) return 0;
   Redraw();
   return true;
  }


void Canvas::setDib(TDib *dibptr) {
  dib = dibptr;
  size( dib->get_width(), dib->get_height() );
}

/*
void Canvas::draw_impl(GdkRectangle *rect) {
	//Gdk_Window window = area1.get_window();	
	Gdk_Window window = get_window();	
	dib->draw(window, 0,0, 0,0, dib->get_width(), dib->get_height());
}
*/
void Canvas::Redraw() {
  if (!iniciado) {
    myWin = get_window();	
    fuente = new GeoFonts( &myWin ) ;
    iniciado=true;
  }
  dib->draw(myWin, 0,0, 0,0, dib->get_width(), dib->get_height());
  fuente->dibuja();
  show_now();
}

/*
gint Canvas::button_press_event_impl(GdkEventButton *event) {  

  return TRUE;
}
*/
void Canvas::win2dib(){
}


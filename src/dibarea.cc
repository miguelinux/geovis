#include <stdio.h>
#include "dibarea.h"

DibArea* DibArea::selected_area= 0;

DibArea::DibArea() : Gtk::ScrolledWindow() {
	configure_gui_objects();
	configure_gui_nesting();
	configure_gui_events();
	init();
}

DibArea::~DibArea() {
}

void DibArea::configure_gui_objects() {
	set_policy(GTK_POLICY_AUTOMATIC,GTK_POLICY_AUTOMATIC);
	area1.set_events(GDK_BUTTON_PRESS_MASK);
}

void DibArea::configure_gui_nesting() {
	add_with_viewport(area1);
}

void DibArea::configure_gui_events() {
	area1.expose_event.connect( slot(this,&DibArea::area1_expose_event_impl) );
}

void DibArea::init() {
	int w=320,h=240;
	smart<TDib> dib= new TDib(w,h);
	TDib::TPixels Pixels= dib->get_pixels();
	for(int y=0;y<h;y++) {
	  TDib::TScanLine ScanLine= Pixels[y];
	  for(int x=0;x<w;x++)
	    ScanLine[x]= ColorRGB(255*x/w,255*y/h,128);
   }
	ColorRGB color(255,255,255);
	dib->draw_ellipse(w/2,h/2,w/3,h/3,color);
	update_dib(dib);
}

smart<TDib> DibArea::get_dib() {
	return dib;
}

void DibArea::set_dib(smart<TDib> draw_dib) {
	dib= draw_dib;
}

DibArea* DibArea::get_selected() {
	return selected_area;
}

void DibArea::set_selected() {
    selected_area= this;
}

void DibArea::update_dib() {
	area1.size( dib->get_width(),dib->get_height() );
//	area1.hide();
	area1.show_now();
}

void DibArea::update_dib(smart<TDib> draw_dib) {
	set_dib(draw_dib);
	update_dib();
}

gint DibArea::area1_expose_event_impl(GdkEventExpose *e) {
	Gdk_Window window= area1.get_window();
	GdkRectangle rect= e->area;
	dib->draw(window,rect.x,rect.y,rect.x,rect.y,rect.width,rect.height);
	return false;
}

gint DibArea::button_press_event_impl(GdkEventButton *e) {
	set_selected();
	return true;
}

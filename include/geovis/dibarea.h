#ifndef __DibArea1
#define __DibArea1

#include <gtk--/scrolledwindow.h>
#include <gtk--/drawingarea.h>

#include "dib.h"
#include "smart.h"

class DibArea: public Gtk::ScrolledWindow {
	public:
      Gtk::DrawingArea area1;
	    smart<TDib> dib;
	public:
	 DibArea();
	 ~DibArea();
	 void configure_gui_objects();
	 void configure_gui_nesting();
	 void configure_gui_events();
	 void init();

	 smart<TDib> get_dib();
	 void set_dib(smart<TDib> dib);
	  
	 static DibArea* get_selected();
	 void set_selected();
	  
	 void update_dib();
	 void update_dib(smart<TDib> dib);
	  
	protected:
	 static DibArea *selected_area;
	 gint area1_expose_event_impl(GdkEventExpose *e);
	 gint DibArea::button_press_event_impl(GdkEventButton *e);
};

#endif


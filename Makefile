#########################################
#  					#
#    Makefile de la libreria geovis	#
# 					#
#########################################

include Makefile.in

ifeq (.config, $(wildcard .config))
include .config
endif

NOMBRE = geovis
VERSION = $(shell date +%Y.%m.%d)

# Directorios

prefix = /usr/local

libdir = ${prefix}/lib
includedir = ${prefix}/include/$(NOMBRE)

# Hacier en make config que pregunte por estas rutas
ARIA_DIR = ${prefix}/Aria-2
SVS_DIR = ${prefix}/svs23i

# Compiladores

CC = gcc
CXX = g++

# Variables para incluir las librerias

GTKMM_FLAGS = `gtkmm-config --cflags` 

GDK_PIXBUF_FLAGS = `gdk-pixbuf-config --cflags`

ARIA_FLAGS = -I$(ARIA_DIR)/include  

SVS_FLAGS = -I$(SVS_DIR)/src  

TINA_FLAGS = -I$(TINA_INCLUDEDIR)  

###############################################################################


# Modificada del original para quitarle el -g
#TINA_COMPILE_FLAGS = -ansi -D_BSD_SOURCE -D_POSIX_C_SOURCE -DLITTLE_ENDIAN_ARCHITECTURE

ISDEBUG=   " "  
CFLAGS :=
ifeq ('$(DEPURACION)', 's')
CFLAGS += -g -ggdb3
ISDEBUG= "[d]"
endif
#CFLAGS += -pipe -Wall -DLINUX -Dlinux -DLinux -I./include -I./include/geovis $(TINA_COMPILE_FLAGS)
CFLAGS += -pipe -Wall -DLINUX -Dlinux -DLinux -I./include -I./include/geovis 

CXXFLAGS = $(CFLAGS) $(GTKMM_FLAGS) $(GDK_PIXBUF_FLAGS) $(TINA_FLAGS) \
	   $(ARIA_FLAGS) $(SVS_FLAGS)  

# Source files
# obtiene todos los códigos fuente del directorio actual
SRCS := $(wildcard src/*.c) $(wildcard src/*.cc) $(wildcard src/*.C)
# lista los nombres de los archivos objeto
SRCO := $(patsubst %.c,%.o, $(wildcard src/*.c)) \
	$(patsubst %.cc,%.o,$(wildcard src/*.cc)) \
	$(patsubst %.C,%.o, $(wildcard src/*.C))

# cambiando el directorio de los objs y deps
OBJS := $(patsubst src%,obj%, $(SRCO))

# directorio de las dependencias
DDIR := $(patsubst obj%,obj/deps%, $(OBJS))
# lista de nombre de los archivos de dependencias
DEPS := $(patsubst %.o,%.d, $(DDIR))

help: 
	@echo "Escoje uno de los siguientes comandos:"
	@echo -e "\t[1;36mmake config[0m\tPara configurar algunas opciones"
	@echo -e "\t[1;36mmake all[0m\tPara crear todas las librerias"
	@echo -e "\t[1;36mmake [1;32mlibreria[0m\tPara crear una librerias especifica"
	@echo -e "\t[1;36mmake objs[0m\tPara crear solo los archivos objeto"
	@echo -e "\t[1;36mmake [1;31mextra[0m\tCrea las librerias extras"
	@echo -e "\t[1;36mmake libs[0m\tDespliega las librerias a crear"
	@echo -e "\t[1;36mmake help[0m\tDespliega este mensaje"
	@echo -e "\t[1;36mmake clean[0m\tBorra las librerias"
	@echo -e "\t[1;36mmake realclean[0m\tBorra los archivos objeto y librerias"
	@echo -e "\t[1;36mmake all_clean[0m\tBorra los archivos objeto y librerias extras"

all: objs
	for n_lib in $(N_LIBS) ; do $(MAKE) $$n_lib ; done

libs: 
	@echo "Librerias disponibles:"
	@for n_lib in $(N_LIBS) ; do echo -e "\t[1;32m$$n_lib[0m" ; done

ifeq (.config, $(wildcard .config))
check:nada
else
check:config
endif

nada:

config:
	@scripts/configura.sh
	@echo "[1;33mFin de la configuración.[0m"

objs: check $(DEPS) $(OBJS)
	@echo "[1;33mDependencias y archivos objeto finalisada.[0m"

extra:
	$(MAKE) -C extras

clean:
	rm -f lib/* 

realclean:
	rm -f obj/*.o obj/deps/*.d lib/* .config

all_clean:
	rm -f obj/*.o obj/deps/*.d lib/* .config
	$(MAKE) -C extras clean

###############################################################################
# Dependency build rules
obj/deps/%.d: src/%.c
	@echo "Dependencias [1;36m $(<)[0m"
	@$(CC) -c -M $(CFLAGS) $(CPPFLAGS) $<  | \
	  awk '$$1 ~ /:/{printf "obj/%s\n", $$0} $$1 !~ /:/' > $@
	@$(CC) -c -M $(CFLAGS) $(CPPFLAGS) $< | sed s/\\.o/.d/ | \
	  awk '$$1 ~ /:/{printf "obj/deps/%s\n", $$0} $$1 !~ /:/' >> $@

obj/deps/%.d: src/%.cc
	@echo "Dependencias [1;36m $(<)[0m"
	@$(CXX) -c -M $(CXXFLAGS) $(CPPFLAGS) $< | \
	  awk '$$1 ~ /:/{printf "obj/%s\n", $$0} $$1 !~ /:/' > $@
	@$(CXX) -c -M $(CXXFLAGS) $(CPPFLAGS) $< | sed s/\\.o/.d/ | \
	  awk '$$1 ~ /:/{printf "obj/deps/%s\n", $$0} $$1 !~ /:/' >> $@

obj/deps/%.d: src/%.C
	@echo "Dependencias [1;36m $(<)[0m"
	@$(CXX) -c -M $(CXXFLAGS) $(CPPFLAGS) $< | \
	  awk '$$1 ~ /:/{printf "obj/%s\n", $$0} $$1 !~ /:/' > $@
	@$(CXX) -c -M $(CXXFLAGS) $(CPPFLAGS) $< | sed s/\\.o/.d/ | \
	  awk '$$1 ~ /:/{printf "obj/deps/%s\n", $$0} $$1 !~ /:/' >> $@

###############################################################################
# Objects build rules
obj/%.o: src/%.c
	@echo "Creando  $(ISDEBUG) [1;34m $(@)[0m"
	@$(CC) $(CFLAGS) $(CPPFLAGS) -c -o $@ $<

obj/%.o: src/%.cc
	@echo "Creando  $(ISDEBUG) [1;34m $(@)[0m"
	@$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c -o $@ $<

obj/%.o: src/%.C
	@echo "Creando  $(ISDEBUG) [1;34m $(@)[0m"
	@$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c -o $@ $<

###############################################################################
# Objects build rules

install: uninstall install_lib
	if [ ! -d $(includedir) ]; then mkdir -p -m 755 $(includedir) ; fi
	install -m 644 -o 0 -g 0 include/geovis/*.h $(includedir)
	if [ ! -d $(includedir)/LinAlg ]; then mkdir -p -m 755 $(includedir)/LinAlg ; fi
	install -m 644 -o 0 -g 0 include/geovis/LinAlg/*.h $(includedir)/LinAlg
	if [ ! -d $(includedir)/rtrack_pub ]; then mkdir -p -m 755 $(includedir)/rtrack_pub ; fi
	install -m 644 -o 0 -g 0 include/geovis/rtrack_pub/*.h $(includedir)/rtrack_pub
	/sbin/ldconfig

install_lib:
	if [ ! -d $(libdir) ]; then mkdir -p -m 755 $(libdir) ; fi
	install -m 755 -o 0 -g 0 lib/*.$(VERSION) $(libdir)
	(cd lib; for l in *.$(VERSION) ; do ln -fs $$l $(libdir)/`basename $$l .$(VERSION)` ; done)
	$(MAKE) -C extras install

uninstall:
	rm -rf $(includedir)
	rm -f $(libdir)/lib$(NOMBRE)*

#################################
#  				#
#    Nombre de las Librerias 	#
# 				#
#################################
#
#lib$(NOMBRE): $(DEPS) $(OBJS)
#	$(CXX) -shared -Xlinker -soname -Xlinker $@ -o lib/$@.$(VERSION) $(OBJS)
################################################################################

lib$(NOMBRE): $(DEPS) $(OBJS) 
	@echo "Creando      [1;32m $@ [0men [1;33mlib/$@.so.$(VERSION)[0m"
	@rm -f lib/$@.so.$(VERSION)
	@$(CXX) -shared -Xlinker -soname -Xlinker $@.so -o lib/$@.so.$(VERSION) $(MIOS)

lib$(NOMBRE)FULL: $(DEPS) $(OBJS) 
	@echo "Creando      [1;32m $@ [0men [1;33mlib/$@.so.$(VERSION)[0m"
	@rm -f lib/$@.so.$(VERSION)
	@$(CXX) -shared -Xlinker -soname -Xlinker $@.so -o lib/$@.so.$(VERSION) $(FULL)

tar: all_clean
	touch src/* include/* include/geovis/*
	(cd /home/miguel/prog/robot; tar czf geovis-0.01.tar.gz geovis-0.01)

ifneq ("","$(wildcard obj/deps/*.d)")
include $(DEPS)
endif


#################################################################
#  Makefile de las librerias extras que se usan en geovis	#
#################################################################

prefix = /usr

libdir = ${prefix}/lib

NOMBRE_LIBEXTRAS = libgeovisExtras

MESCHACH = meschach/meschach/meschach.a  

RTRACK_PUB =  rtrack_pub/array2.o     rtrack_pub/MeschachIntfC.o \
	      rtrack_pub/minirtrack.o rtrack_pub/minirtrackR.o  

LINALG = LinAlg/myenv.o LinAlg/matrix1.o LinAlg/matrix2.o LinAlg/matrix_sub.o \
	LinAlg/vector.o LinAlg/determinant.o LinAlg/matrix_inv.o \
	LinAlg/zeroin.o LinAlg/fminbr.o LinAlg/ali.o LinAlg/hjmin.o \
	LinAlg/svd.o 

all:
	$(MAKE) -C LinAlg
	$(MAKE) -C meschach/meschach
	$(MAKE) -C rtrack_pub
	@echo "Creando  [1;32m libgeovisExtras.so  [0men  [1;33mextras/lib/libgeovisExtras.so[0m"
	@rm -f lib/*.so
	@$(CXX) -shared -Xlinker -soname -Xlinker $(NOMBRE_LIBEXTRAS).so -o lib/$(NOMBRE_LIBEXTRAS).so $(LINALG) $(RTRACK_PUB) $(MESCHACH) 

clean:
	$(MAKE) -C LinAlg clean
	$(MAKE) -C meschach/meschach cleanup
	$(MAKE) -C rtrack_pub clean
	rm -f lib/*

install:
	if [ ! -e $(libdir)/libgeovisExtras.so ]; then install -m 755 -o 0 -g 0 lib/libgeovisExtras.so $(libdir) ; fi

uninstall:
	rm -f $(libdir)/libgeovisExtras.so


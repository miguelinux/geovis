BINDIR = .

MODULES = minirtrackL minirtrackR MeschachIntfC minirtrack
OTHERJUNK = core *~ #*  *% 

# where Numerical Recipes routines are

#NRLIB =   -lnr
NRLIBDIR = ../nr/lib
NRINCDIR = ../nr/include

# where MESCHACH is 

#MESCHLIB = -lmeschach
MESCHLIB = ../meschach/meschach/meschach.a
MESCHLIBDIR = ../meschach/meschach/
MESCHINCDIR = ../meschach/meschach/

HIPSPUB_INC= ../hipspub/include/

CC = gcc
LDFLAGS  =  -L $(NRLIBDIR) -L $(MESCHLIBDIR)
CPPFLAGS =  -I $(NRINCDIR) -I $(MESCHINCDIR) -I $(HIPSPUB_INC)
CFLAGS   =  -O3  -DNDEBUG 
LIBRARIES  = -lm 

# make defaults
# LINK.c     =   $(CC) $(CFLAGS) $(CPPFLAGS) $(LDFLAGS)
# COMPILE.c  =   $(CC)$(CFLAGS)$(CPPFLAGS)-c

all: $(MODULES)

minirtrack: minirtrack.c array2.o
	$(CC) -c -o minirtrack.o minirtrack.c $(CPPFLAGS) $(CFLAGS)

minirtrackL: minirtrackL.c array2.o
	$(CC) -c -o minirtrackL.o minirtrackL.c $(CPPFLAGS) $(CFLAGS)
	
minirtrackR: minirtrackR.c array2.o
	$(CC) -c -o minirtrackR.o minirtrackR.c $(CPPFLAGS) $(CFLAGS)	
	
MeschachIntfC: MeschachIntfC.c
	$(CC) -c -o MeschachIntfC.o MeschachIntfC.c $(CPPFLAGS) $(CFLAGS)

array2.o: array2.c array2.h 
	$(COMPILE.c) array2.c 

clean:
	\rm -f  $(MODULES)   $(OTHERJUNK) *.o

install: 
	\mv  $(MODULES) $(BINDIR)/.


OFILES = base/Matrix.o \
	 base/Volume.o \
	 base/Fields.o \
	 base/LinearAlgebra.o \
	 base/Camera.o \
	 base/Color.o \
	 base/ImplicitVolumeShapes.o \
	 base/ImplicitVectorShapes.o \
	 base/ImplicitColors.o \
	 base/ImplicitMatrixShapes.o 

AFILES = $(OFILES)

ROOTDIR = .
LIB = -L$(ROOTDIR)/lib -lstarter  -lm 

CXX = g++ -shared -g -O2 -fPIC -fopenmp -fopenmp -std=c++17

SWIGCXX = g++ -shared -g -O2 -fPIC -fopenmp -fopenmp -std=c++17

PYTHONINCLUDE = -I/usr/include/python3.8

SWIGEXEC = swig4.0

INCLUDES = -I ./include/ -Isrc -Isrc/engine -Isrc/ray -Isrc/rayMarcher -Isrc/renderer -Isrc/scene -Isrc/shapes -Isrc/grid -Isrc/objects -Isrc/util -Isrc/util/dsm -Isrc/util/levelset -Isrc/util/noise -Isrc/wedges -Isrc/terrain -Isrc/vectorField -Isrc/advection $(PYTHONINCLUDE)  

all: $(AFILES) 
	ar rv ./lib/libstarter.a $?

.C.o: $<
	$(CXX) -c $(INCLUDES) $< -o $@

clean:
	rm -rf *.o bin/* base/*.o core ./lib/libstarter.a  *~ swig/*~ swig/*.so swig/*.o swig/*.cxx swig/*.pyc swig/bishop.py* doc/html doc/latex python/*.pyc 

genswig:	swig/bishop.i	$(OFILES)
	$(SWIGEXEC) -c++ -python -shadow -I./include/ swig/bishop.i
	$(SWIGCXX) -c swig/bishop_wrap.cxx  $(INCLUDES) -o swig/bishop_wrap.o
	$(SWIGCXX) swig/bishop_wrap.o $(LIB) -o swig/_bishop.so

MAINCXX = g++ -g -O2 -fopenmp -std=c++17
SRCS = $(shell find src -name '*.cpp')
MAINOUT = render
EXTRAFLAGS = $(shell pkg-config --cflags OpenImageIO) -lOpenImageIO -lOpenImageIO_Util

render: all
	$(MAINCXX) $(INCLUDES) -Isrc $(SRCS) $(EXTRAFLAGS) $(LIB) -o $(MAINOUT)
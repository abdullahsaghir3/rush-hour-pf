CXXFLAGS = -g3 -Wall -fmessage-length=0

OBJS = util.o game.o drawing.o bonus.o

LIBS = -L/usr/X11R6/lib -L/sw/lib -L/usr/sww/lib -L/usr/sww/bin \
       -L/usr/sww/pkg/Mesa/lib \
       -lglut -lGLU -lGL -lX11 -lfreeimage -pthread

TARGET = game

$(TARGET): $(OBJS)
	$(CXX) -o $(TARGET) $(OBJS) $(LIBS)

util.o: util.cpp util.h
	$(CXX) $(CXXFLAGS) -c util.cpp

game.o: game.cpp game.h bonus.h util.h
	$(CXX) $(CXXFLAGS) -c game.cpp

drawing.o: drawing.cpp game.h bonus.h util.h
	$(CXX) $(CXXFLAGS) -c drawing.cpp

bonus.o: bonus.cpp bonus.h game.h util.h
	$(CXX) $(CXXFLAGS) -c bonus.cpp

all: $(TARGET)

test: $(TARGET)
	./$(TARGET) --test

clean:
	rm -f $(OBJS) $(TARGET)
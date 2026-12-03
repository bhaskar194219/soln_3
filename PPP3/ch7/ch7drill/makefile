ch7drill: ch7drill.o foo.o
	g++ -o ch7drill ch7drill.o foo.o
ch7drill.o: ch7drill.cpp foo.h
	g++ -c ch7drill.cpp
foo.o: foo.cpp foo.h
	g++ -c foo.cpp
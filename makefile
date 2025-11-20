CXX = g++
CXXFLAGS = -Wall

driver: railroad.o mytest.cpp
	$(CXX) $(CXXFLAGS) railroad.cpp mytest.cpp -o test

clean:
	rm *.o
	rm *~

railroad:
	emacs railroad.cpp
mytest:
	emacs mytest.cpp

test:
	./test

val:
	valgrind ./test

submit1:
	cp railroad.h railroad.cpp mytest.cpp ~/cs341proj/proj1/


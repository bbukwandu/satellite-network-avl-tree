CXX = g++
CXXFLAGS = -Wall

# Build both implementations
all: mytest mytest_manual

# Recursive deletion (satnetCopy.cpp)
mytest: satnetCopy.o mytest.cpp
	$(CXX) $(CXXFLAGS) satnetCopy.o mytest.cpp -o mytest

satnetCopy.o: satnet.h satnetCopy.cpp
	$(CXX) $(CXXFLAGS) -c satnetCopy.cpp

# Manual deletion (satnet.cpp)
mytest_manual: satnet.o mytest.cpp
	$(CXX) $(CXXFLAGS) satnet.o mytest.cpp -o mytest_manual

satnet.o: satnet.h satnet.cpp
	$(CXX) $(CXXFLAGS) -c satnet.cpp

clean:
	rm -f *~ *.o mytest mytest_manual

run:
	./mytest

run_manual:
	./mytest_manual

val:
	valgrind ./mytest

val_manual:
	valgrind ./mytest_manual

debug:
	gdb gdbarg1 --args ./mytest

# Builds the solutions. -I. first, so the solution headers win over the
# starting files in .. (eager.hpp, matvec_expression.hpp come from ..).
MATRIXLIBRARY ?= ../../../lib/twsmatrix/include
HW3 = ../../../Homeworks/hw3_bienfet_alexandregatien_r0995723

CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -I. -I.. -I$(MATRIXLIBRARY)
DEBUGFLAGS = -g
OPTFLAGS = -O3 -march=native -DNDEBUG
LIBS = -llapack -lblas

.PHONY: all clean

all: test_expressions time_sum time_nested lu_residual

test_expressions: test_expressions.cpp vector_expressions.hpp
	$(CXX) $(CXXFLAGS) $(DEBUGFLAGS) -o $@ $<

time_sum: time_sum.cpp vector_expressions.hpp timing.hpp ../eager.hpp
	$(CXX) $(CXXFLAGS) $(OPTFLAGS) -o $@ $<

time_nested: time_nested.cpp timing.hpp ../matvec_expression.hpp
	$(CXX) $(CXXFLAGS) $(OPTFLAGS) -o $@ $<

lu_residual: lu_residual.cpp matrix_expressions.hpp
	$(CXX) $(CXXFLAGS) $(DEBUGFLAGS) -I$(HW3) -o $@ $< $(LIBS)

clean:
	rm -f test_expressions time_sum time_nested lu_residual *.exe *.o *.png


LINK=g++
#LIBS= -L../../diagnostics/.libs -ldiagnostics
LIBS= ../../diagnostics/.libs/libdiagnostics.a
COMPILE=g++ -I../.. -pedantic -c
PREPROCESS=g++ -I../.. -pedantic -E

CPP_FILES=bit_count1.t.cpp bit_count2.t.cpp bit_count3.t.cpp
EXEC_FILES=$(CPP_FILES:.cpp=)
OBJECT_FILES=$(CPP_FILES:.cpp=.o)

all: $(EXEC_FILES)

list.t.o: list.t.cpp list.hpp

bit_count1.t.o: bit_count1.t.cpp bit_count1.hpp
bit_count2.t.o: bit_count2.t.cpp bit_count2.hpp
bit_count3.t.o: bit_count3.t.cpp bit_count2.hpp

clean:
	rm -f $(EXEC_FILES) $(OBJECT_FILES)

%.t: %.t.o 
	$(LINK) $< $(LIBS) -o $@

%.o: %.cpp 
	$(COMPILE) $< -o $@

%.E.cpp: %.cpp
	$(PREPROCESS) $< -o $@


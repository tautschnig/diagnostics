
LINK=g++ -static
LIBS= -L../../diagnostics/.libs -ldiagnostics
COMPILE=g++ -I../.. -pedantic -c
PREPROCESS=g++ -I../.. -pedantic -E

all: list.t

list.t: list.t.o 
	$(LINK) $< $(LIBS) -o $@

%.o: %.cpp
	$(COMPILE) $< -o $@

%.E.cpp: %.cpp
	$(PREPROCESS) $< -o $@

clean:
	rm -f list.t list.t.o
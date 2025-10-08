EXECUTABLES := L40 L41
CXX := g++

all: compile

compile:
		${CXX} -o L40 L40.cpp
		${CXX} -o L41 L41.cpp
	
clean:
		rm -f ${EXECUTABLES}
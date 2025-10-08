EXECUTABLES := L40 L41 L42
CXX := g++

all: compile

compile:
		${CXX} -o L40 L40.cpp
		${CXX} -o L41 L41.cpp
		${CXX} -o L42 L42.cpp
	
clean:
		rm -f ${EXECUTABLES}
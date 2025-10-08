EXECUTABLES := L40
CXX := g++

all: compile

compile:
		${CXX} -o L40 L40.cpp
	
clean:
		rm -f ${EXECUTABLES}
EXECUTABLES := L40 L41 L42 L43 L44
CXX := g++

all: compile

compile:
		${CXX} -o L40 L40.cpp
		${CXX} -o L41 L41.cpp
		${CXX} -o L42 L42.cpp
		${CXX} -o L43 L43.cpp
		${CXX} -o L44 L44.cpp
	
clean:
		rm -f ${EXECUTABLES}
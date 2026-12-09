trace: trace.cpp int.h bigint.h
	g++ trace.cpp -std=c++0x -o trace
filter: filter.cpp int.h bigint.h
	g++ filter.cpp -std=c++0x -o filter
main: main.cpp int.h bigint.h spoke.h sieve.h wheel.h skip.h
	g++ main.cpp -std=c++0x -o main
testsave: testsave.cpp int.h spoke.h wheel.h
	g++ testsave.cpp -std=c++0x -o testsave
skiptest: skiptest.cpp int.h skip.h
	g++ skiptest.cpp -std=c++0x -o skiptest
parinit:
	module load openmpi-x86_64
mainmpi: mainmpi.cpp int.h bigint.h spoke.h sieve.h wheel.h skip.h config.h
	mpicxx mainmpi.cpp -std=c++0x -o mainmpi

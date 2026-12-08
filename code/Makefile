psssetup: psssetup.c
	g++ psssetup.c -o psssetup
Extrudepar.h: Filter.h bigint.h gcd.h
	touch Extrudepar.h
psspar: psspar.c Extrudepar.h
	mpicxx -O psspar.c -o psspar
elist: elist.c Extrudepar.h
	g++ elist.c -o elist
run: psspar
	mpirun -np 4 ./psspar
clean:
	rm data/*.out data/*.save
	mv pssjob.e* eo
	mv pssjob.o* eo
run.out: data/00.out
	cat data/*.out | sort -n > run.out

#include "gauss.h"
#include "backsubst.h"
#include "mat_io.h"
#include <stdlib.h>
#include <stdio.h>


int main(int argc, char ** argv) {
	int res;
	Matrix * A = readFromFile(argv[1]);
	Matrix * b = readFromFile(argv[2]);
	Matrix * x;

	if (A == NULL) return -1;
	if (b == NULL) return -2;
	printToScreen(A);
	printToScreen(b);

	res = eliminate(A,b);
	if (res == 1) {
		fprintf(stderr, "%s: ERROR: Macierz jest osobliwa\n", argv[0]);
		return EXIT_FAILURE;
	}
	x = createMatrix(b->r, 1);
	if (x != NULL) {
		res = backsubst(x,A,b);
		if (res == 1) {
			fprintf(stderr, "%s: ERROR: Element na diagonali = 0 (blad dzielenia przez 0)\n", argv[0]);
			return EXIT_FAILURE;
		}
		if (res == 2) {
			fprintf(stderr, "%s: ERROR: Nieprawidlowy rozmiar macierzy\n", argv[0]);
			return EXIT_FAILURE;
		}
		printToScreen(x);
	  freeMatrix(x);
	} else {
					fprintf(stderr,"Błąd! Nie mogłem utworzyć wektora wynikowego x.\n");
	}

	freeMatrix(A);
	freeMatrix(b);

	return 0;
}

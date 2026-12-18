all:
	gcc -Wall --pedantic src/*.c -o bin/gauss

test: all
	@echo "=== Test 1: Domyslny 2x2 ==="
	bin/gauss dane/A dane/b
	@echo "=== Test 2: Zamiana wierszy 3x3 (oczekiwane: x=1, y=2, z=3) ==="
	bin/gauss dane/A2 dane/b2
	@echo "=== Test 3: Standardowy 3x3 (oczekiwane: x=2, y=-1, z=4) ==="
	bin/gauss dane/A3 dane/b3
	@echo "=== Test 4: Macierz osobliwa (oczekiwany blad / kod 1) ==="
	bin/gauss dane/A_osobliwa dane/b_osobliwa

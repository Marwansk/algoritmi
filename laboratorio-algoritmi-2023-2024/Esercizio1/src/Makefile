# Impostazioni di compilazione
CC = gcc
CFLAGS = -g -Wall -Wextra -Wpedantic -Wconversion

# Include tutti gli header nella directory src
INCLUDES = src/*.h

# Dipendenze comuni
COMMON_DEPS = $(INCLUDES)

# Comandi per creare le directory necessarie (bin e build) all'interno della directory corrente
mkdir:
	mkdir -p build bin

# Target principale: crea i due eseguibili main_ex1 e ex1_unit_test
all: mkdir bin/main_ex1 bin/ex1_unit_test

# Comando per pulire la build (rimuove i file nella directory build e bin)
clean:
	rm -rf build/* bin/*

# Comando per eseguire i test automatizzati
tests: bin/ex1_unit_test
	./bin/ex1_unit_test

# Comando per eseguire l'applicazione principale
use_case: bin/main_ex1
	./bin/main_ex1 <path_to_csv> <output_file> <field>

# Regole per compilare i file .c in file .o all'interno di build
build/%.o: src/%.c $(COMMON_DEPS)
	$(CC) $(CFLAGS) -c $< -o $@

# Regola per creare l'eseguibile main_ex1 all'interno di bin
bin/main_ex1: build/merge_quick_sort.o build/main_ex1.o
	$(CC) $(CFLAGS) -o $@ build/merge_quick_sort.o build/main_ex1.o

# Regola per creare l'eseguibile ex1_unit_test all'interno di bin
bin/ex1_unit_test: build/ex1_unit_test.o build/merge_quick_sort.o src/unity.c
	$(CC) $(CFLAGS) -I src -o $@ build/ex1_unit_test.o build/merge_quick_sort.o src/unity.c

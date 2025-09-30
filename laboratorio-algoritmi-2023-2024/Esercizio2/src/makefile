#folder definition
BIN_SRC := src
BIN_DIR := bin

#creates bin folder if it doesn't already exist
$(shell mkdir -p $(BIN_DIR))

#compilation of source files into executables
all: 
	gcc -o $(BIN_DIR)/ex2_unit_test $(BIN_SRC)/ex2_unit_test.c $(BIN_SRC)/edit_distance.c
	gcc -o $(BIN_DIR)/main_ex2 $(BIN_SRC)/main_ex2.c $(BIN_SRC)/edit_distance.c

#cleaning up object files and executables
cleanup:
	rm -f $(BIN_DIR)/*.o $(BIN_DIR)/_ex2 $(BIN_DIR)/test_ex2 $(BIN_DIR)/main_ex2
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <time.h>
#include "merge_quick_sort.h"

#define MAX_LINE_LENGTH 25

// Definition of the structure Record
typedef struct {
    int id;
    char field1[MAX_LINE_LENGTH];
    int field2;
    double field3;
} Record;

// Comparison method for record IDs
int compare_id(const void *a, const void *b) {
    const Record *record_a = (const Record *)a;
    const Record *record_b = (const Record *)b;
    return record_a->id - record_b->id;
}

// Comparison method for filed1
int compare_field1(const void *a, const void *b) {
    const Record *record_a = (const Record *)a;
    const Record *record_b = (const Record *)b;
    return strcasecmp(record_a->field1, record_b->field1);
}

// Comparison method for filed2
int compare_field2(const void *a, const void *b) {
    const Record *record_a = (const Record *)a;
    const Record *record_b = (const Record *)b;
    return record_a->field2 - record_b->field2;
}

// Comparison method for filed3
int compare_field3(const void *a, const void *b) {
    const Record *record_a = (const Record *)a;
    const Record *record_b = (const Record *)b;
    if (record_a->field3 < record_b->field3) return -1;
    if (record_a->field3 > record_b->field3) return 1;
    return 0;
}

// Count the number of records in the file
int count_records(FILE *infile) {
    int count = 0;
    char line[1000];
    while (fgets(line, sizeof(line), infile) != NULL) {
        count++;
    }
    rewind(infile);
    return count;
}

// sort_records method
void sort_records(FILE *infile, FILE *outfile, size_t field, size_t algo) {
    // Variables for field and algorithm names
    const char *field_name;
    const char *field_type;
    const char *algo_name;

    // Selection of field and its type 
    int (*compar)(const void *, const void *);
    switch (field) {
        case 1:
            compar = compare_field1;
            field_name = "field1";
            field_type = "String";
            break;
        case 2:
            compar = compare_field2;
            field_name = "field2";
            field_type = "Integer";
            break;
        case 3:
            compar = compare_field3;
            field_name = "field3";
            field_type = "Float";
            break;
        default:
            fprintf(stderr, "Invalid input, choose field 1, 2, or 3\n");
            exit(EXIT_FAILURE);
    }

    // Algorithm selection
    void (*sorting_algorithm)(void **, size_t, int (*)(const void *, const void *));
    switch (algo) {
        case 1:
            sorting_algorithm = merge_sort;
            algo_name = "merge sort";
            break;
        case 2:
            sorting_algorithm = quick_sort;
            algo_name = "quick sort";
            break;
        default:
            fprintf(stderr, "Invalid input, select algorithm 1 (merge) or 2 (quick)\n");
            exit(EXIT_FAILURE);
    }

    // Print initial message with field name, type and sorting algorithm
    printf("You have selected %s sorting on %s (%s)\n", algo_name, field_name, field_type);

    // Count the records
    int num_records = count_records(infile);
    
    // Initialization of the array of records
    Record **records = malloc((size_t)num_records * sizeof(Record *));
    if (records == NULL) {
        exit(EXIT_FAILURE);
    }

    // Read the input file
    clock_t start_time = clock(); // start of reading time
    num_records = 0;
    char line[1000];
    while (fgets(line, sizeof(line), infile) != NULL) {
        records[num_records] = malloc(sizeof(Record));
        sscanf(line, "%d,%[^,],%d,%lf", &records[num_records]->id, records[num_records]->field1, &records[num_records]->field2, &records[num_records]->field3);
        num_records++;
    }
    clock_t end_time = clock();
    double reading_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    printf("Reading time: %.2f seconds\n", reading_time);

    start_time = clock();   //start of sorting time
    sorting_algorithm((void **)records, (size_t)num_records, compar);
    end_time = clock();
    double execution_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    printf("Sorting time: %.2f seconds\n", execution_time);

    // Writes sorted records on an output file
    start_time = clock();   // start of writing time
    for (int i = 0; i < num_records; i++) {
        fprintf(outfile, "%d,%s,%d,%.6f\n", records[i]->id, records[i]->field1, records[i]->field2, records[i]->field3);
        free(records[i]);
    }
    end_time = clock();
    double writing_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    printf("Writing time: %.2f seconds\n\n", writing_time);
    // Total time
    printf("Total duration: %.2f seconds\n", reading_time + execution_time + writing_time);

    free(records);
}

int main(int argc, char *argv[]) {
    // Checks if the number of arguments is correct
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <input_file> <output_file> <sorting_field> <sorting_algorithm>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *file_input = argv[1];
    char *file_output = argv[2];
    size_t field = (size_t)atoi(argv[3]);
    size_t algorithm = (size_t)atoi(argv[4]);

    FILE *infile = fopen(file_input, "r");
    if (!infile) {
        fprintf(stderr, "Error opening input file %s\n", file_input);
        return EXIT_FAILURE;
    }

    FILE *outfile = fopen(file_output, "w");
    if (!outfile) {
        fprintf(stderr, "Error creating output file %s\n", file_output);
        fclose(infile);
        return EXIT_FAILURE;
    }

    sort_records(infile, outfile, field, algorithm);

    // Closes files after usage
    fclose(infile);
    fclose(outfile);

    return EXIT_SUCCESS;
}

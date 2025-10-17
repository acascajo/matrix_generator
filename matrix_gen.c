/**
 *
 *    Jacobi iterative method
 *
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <unistd.h>

void generate_matrix (int dim, double *A, double *B);


int main (int argc, char *argv[])
{
    if(argc < 3) {
        fprintf(stderr, "Usage: %s <matrix_dimension> <output_file_prefix>\n", argv[0]);
        return EXIT_FAILURE;
    }

    double *matrixA = NULL;
    double *vectorB = NULL;
    int dim = strtol(argv[1], NULL, 10);
    char * prefix_file = argv[2];

    // book memory for arrays
    matrixA = (double*) calloc (dim*dim, sizeof (double));
    vectorB = (double*) calloc (dim, sizeof (double));

    // Generates the matrix
    printf ("Generating matrix with dimension = %dx%d\n", dim, dim);

    generate_matrix (dim, matrixA, vectorB);

    printf ("Matrix generation completed\n");

    printf ("\nSaving the generated matrix and vector to files\n");
    // Save matrixA to file
    char matrix_file[256];
    snprintf(matrix_file, sizeof(matrix_file), "%s_matrix.dat", prefix_file);
    FILE *mf = fopen(matrix_file, "wb");
    if (mf == NULL) {
        perror("Error opening matrix file for writing");
        return EXIT_FAILURE;
    }
    fwrite(matrixA, sizeof(double), dim * dim, mf);
    fclose(mf);
    printf ("Matrix saved to %s\n", matrix_file);
    // Save vectorB to file
    char vector_file[256];
    snprintf(vector_file, sizeof(vector_file), "%s_vector.dat", prefix_file);
    FILE *vf = fopen(vector_file, "wb");
    if (vf == NULL) {
        perror("Error opening vector file for writing");
        return EXIT_FAILURE;
    }
    fwrite(vectorB, sizeof(double), dim, vf);
    fclose(vf);
    printf ("Vector saved to %s\n", vector_file);   

    free(matrixA);
    free(vectorB);

    return 0;
}


// Generate matrix's values
void generate_matrix (int dim, double *A, double *B) {

    for (int i = 0; i < dim; i ++) {
        
        //printf ("B: i=%d\n",i);
        B[i] = (i % 5) + 1;
    
        for (int j = 0; j < dim; j ++){
        
            //A[(i*dim)+j]= 30-60*(rand() / RAND_MAX );  // Original random distribution
            //printf ("A: i=%d, j=%d, (i*dim)+j=%d\n",i,j,(i*dim)+j);

            A[(i*dim)+j]=(double)((i*dim)+j); // For I/O debugging purposes
        }
    }
    
    for (int i = 0; i < dim; i ++) {
        double temp = 0.0;
        for (int j = 0; j < dim; j ++){
            //printf ("A(AGAIN): i=%d, j=%d,  (i*dim)+j=%d\n",i,j,(i*dim)+j);
            temp = temp + A[(i*dim)+j];
        }
        //printf ("A(----): i=%d, (i*dim)+i=%d\n",i, (i*dim)+i);
        A[(i*dim)+i] = temp + dim;
    }
}

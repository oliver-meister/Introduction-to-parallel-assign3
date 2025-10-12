#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <omp.h>


double rand_double_in(double low, double high) {
    return low + (high - low) * ((double)rand() / (double)RAND_MAX);
}

double **create_random_matrix(int dim, double low, double high)
{
    double **A = (double**)malloc(dim * sizeof(double*));

    double *data = (double*)malloc(dim*dim*sizeof(double));

    for(int i = 0; i < dim; i++)
    {
        A[i] = data + dim*i;
    }

    for(int i = 0; i < dim * dim; i++)
    {
        data[i] = rand_double_in(low, high);
    }

    return A;

}


void free_matrix(double **A)
{
    free(A[0]); 
    free(A);    
}


void matrix_multiplication(double **a, double **b, double **c, int dim)
{
    #pragma omp parallel for default(none) shared(a,b,c,dim)
    for(int i = 0; i < dim; i++)
    {
        #pragma omp parallel for default(none) shared(a,b,c,dim,i)
        for(int j = 0; j < dim; j++)
        {
            c[i][j] = 0;
            #pragma omp parallel for default(none) shared(a,b,c,dim,i,j)
            for(int k = 0; k < dim; k++)
            {
                c[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

int main(int argc, char * argv[])
{
    srand((unsigned)time(NULL));

    int threads;
    int dim;  
    
    double time;			//variables for timing
	struct timeval ts,tf;   

    if(argc != 3)
    {
        printf("wring number of arguments: <threads> <dim>");
        exit(-1);
    }else{
        threads = atoi(argv[1]);
        dim = atoi(argv[2]);
    }
    omp_set_num_threads(threads);

    double **a = create_random_matrix(dim, -1.0, 1.0);
    double **b = create_random_matrix(dim, -1.0, 1.0);
    double **c = create_random_matrix(dim, -1.0, 1.0);

    gettimeofday(&ts,NULL);

    matrix_multiplication(a, b, c, dim);

    gettimeofday(&tf,NULL);
    time = (tf.tv_sec-ts.tv_sec)+(tf.tv_usec-ts.tv_usec)*0.000001;

    printf("Matrix multiplication: threads %d dim %d Time %lf\n", threads, dim, time);
    free_matrix(a);
    free_matrix(b);
    free_matrix(c);
}
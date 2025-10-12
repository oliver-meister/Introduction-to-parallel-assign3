
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <omp.h>

double rand_double_in(double low, double high) {
    return low + (high - low) * ((double)rand() / (double)RAND_MAX);
}

double* create_random_vector(int dim, double low, double high){
    double *x = (double*)malloc(dim*sizeof(double));
    for(int i = 0; i < dim; i++)
    {
        x[i] = rand_double_in(low, high);
    }
    return x;
}

void free_vector(double *x)
{
    free(x);
}



double **create_random_triangular_matrix(int dim, double low, double high)
{
    double **A = (double**)malloc(dim * sizeof(double*));
    double *data = (double*)malloc(dim * dim * sizeof(double));

    for (int i = 0; i < dim; i++)
        A[i] = data + dim * i;

    for (int i = 0; i < dim; i++)
    {
        for (int j = 0; j < dim; j++)
        {
            if (j >= i)
                A[i][j] = rand_double_in(low, high);
            else
                A[i][j] = 0.0;                        
        }
    }

    return A;
}

void free_matrix(double **A)
{
    free(A[0]); 
    free(A);    
}



void row_oriented(double **A, double *b, double *x, int n)
{
    for(int row = n-1; row >= 0; row--)
    {
        x[row] = b[row];

        #pragma omp parallel for default(none) shared(A,x,n,row) schedule(dynamic)
        for(int col = row+1; col < n; col++)
        {
            x[row] -= A[row][col] * x[col];
        }
        x[row] /= A[row][row];
    }

}

void column_oriented(double **A, double *b, double *x, int n)
{
    #pragma omp parallel for default(none) shared(x,b,n) schedule(dynamic)
    for (int row = 0; row < n; row++)
    {
        x[row] = b[row];
    }
    for (int col = n-1; col >= 0; col--)
    {
        x[col] /= A[col][col];
        #pragma omp parallel for default(none) shared(x,A,col) schedule(dynamic)
        for (int row = 0; row < col; row++)
        {
            x[row] -= A[row][col] * x[col];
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

    double **A = create_random_triangular_matrix(dim, -10.0, 10.0);
    double *x = create_random_vector(dim, -10.0, 10.0);
    double *b = create_random_vector(dim, -10.0, 10.0);

    // row oriented
    gettimeofday(&ts,NULL);

    row_oriented(A,b,x,dim);

    gettimeofday(&tf,NULL);

    time = (tf.tv_sec-ts.tv_sec)+(tf.tv_usec-ts.tv_usec)*0.000001;
    printf("row_oriented: threads %d dim %d Time %lf\n", threads, dim, time);
    
    // column orented
    gettimeofday(&ts,NULL);

    column_oriented(A,b,x,dim);

    gettimeofday(&tf,NULL);

    time = (tf.tv_sec-ts.tv_sec)+(tf.tv_usec-ts.tv_usec)*0.000001;
    printf("column_oriented: threads %d dim %d Time %lf\n", threads, dim, time);

    free_matrix(A);
    free_vector(x);
    free_vector(b);

}
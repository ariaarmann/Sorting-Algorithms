#include <stdio.h>
#include <stdlib.h>
// prototypes
double *array_get(void);

double *Selection_sort(double *array, int size);
double *Bubble_sort(double *array, int size);
double *Insertation_sort(double *array , int size);
double *Merge_sort(double *array);
double *Quick_sort(double *array);

int main()
{
    double test_array[] = {5, 2, 8, 1, 4};

    double *Array = array_get();
    int size = (int)Array[0];
    printf("%d\n", size);
    double work_array[size];
    for (int i = 0; i < size; i++)
    {
        work_array[i] = Array[i + 1];
    }
    free(Array);

    double *sort = Bubble_sort(work_array, size);

    for (int j = 0; j < size; j++)
    {
        printf("%lf ", sort[j]);
    }

    return 0;
}

double *array_get(void)
{
    double num = 0;
    double *array = malloc(1000 * sizeof(double));
    // double array[1000];
    int i = 1;
    while (scanf("%lf", &num) == 1 && num != 0.001)
    {
        array[i] = num;
        i++;
    }
    array[0] = i - 1;
    return array;
}

double *Selection_sort(double *array, int size)
{
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size - 1; j++)
        {
            if (array[j] > array[j + 1])
            {
                double tmp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = tmp;
            }
        }
    }
    return array;
}

double *Bubble_sort(double *array, int size)
{
    for (int i = 0; i < size; i++)
    {
        for (int j = i; j < size; j++)
        {
            double lowest = array[i];
            if (array[j] < lowest)
            {
                array[i] = array[j];
                array[j] = lowest;
            }
        }
    }
    return array;
}



double *Insertation_sort(double *array , int size)
{




    return array;
}
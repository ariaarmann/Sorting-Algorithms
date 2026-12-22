#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
// prototypes
double *array_get(void);
double time_laps(double *(*sorting_algorithm_name)(double *, int), double *array, int size);
double *copy_array(double *array, int size);

double *Selection_sort(double *array, int size);
double *Bubble_sort(double *array, int size);
double *Insertation_sort(double *array, int size);
double *Merge_sort_divide(double *array, int start, int end);
double *Merge_sort_merge(double *array_1, double *array_2, int size_1, int size_2); // its never called directrly.
double *Quick_sort(double *array, int start, int end);
int Quick_sort_partition(double *array, int size);        // its never called directly.

double *Merge_sort_func_wrapper(double *array, int size); // wraps the func to maintan the 2 arguments system.
double *Quick_sort_func_wrapper(double *array, int size);
int main()
{
    double test_array[] = {7, 6, 5, 4, 3, 2, 1};
    double test_array2[] = {4, 5, 6};
    double *Array = array_get();
    int size = (int)Array[0];
    printf("%d\n", size);
    double work_array[size];
    for (int i = 0; i < size; i++)
    {
        work_array[i] = Array[i + 1];
    }
    free(Array);

    double *selection_copy = copy_array(work_array , size);
    double *Bubble_copy = copy_array(work_array , size);
    double *Insertation_copy = copy_array(work_array , size);
    double *merge_copy = copy_array(work_array , size);
    double *quick_copy = copy_array(work_array , size);
    printf("Selection  sort = %lf\n" , time_laps(Selection_sort , selection_copy , size));
    printf("Bubble     sort = %lf\n" , time_laps(Bubble_sort , Bubble_copy , size));
    printf("Insertaion sort = %lf\n" , time_laps(Insertation_sort, Insertation_copy , size));
    printf("Merge      sort = %lf\n" , time_laps(Merge_sort_func_wrapper , merge_copy , size));
    printf("Quick      sort = %lf\n" , time_laps(Quick_sort_func_wrapper , quick_copy , size));
    // double *sort = Insertation_sort(work_array, size );
    // for (int j = 0; j < size; j++)
    // {
    //     printf("%lf ", sort[j]);
    // }

    return 0;
}

double *array_get(void)
{
    printf("Enter your array (Elements should be seperated by SPACE):\n");
    printf("Enter (0.001+Enter) when your elements finished.\n");
    double num = 0;
    double *array = malloc(100000 * sizeof(double));
    int i = 1;
    while (scanf("%lf", &num) == 1 && num != 0.001)
    {
        array[i] = num;
        i++;
    }
    array[0] = i - 1;
    return array;
}
double *copy_array(double *array, int size)
{
    double *copy = malloc(size * sizeof(double));

    if (copy == NULL)
        return NULL;

    for (int i = 0; i < size; i++)
        copy[i] = array[i];

    return copy;
}


double time_laps(double *(*sorting_algorithm_name)(double *, int), double *array, int size)
{
    LARGE_INTEGER start, end, frequency;
    QueryPerformanceFrequency(&frequency);

    QueryPerformanceCounter(&start);

    sorting_algorithm_name(array, size);

    QueryPerformanceCounter(&end);
    double time_elapsed = (double)(end.QuadPart - start.QuadPart) / frequency.QuadPart;
    return time_elapsed;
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
    for (int i = 0; i < size - 1; i++)
    {
        int swapped = 0;

        for (int j = 0; j < size - i - 1; j++)
        {
            if (array[j] > array[j + 1])
            {
                double temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;

                swapped = 1;
            }
        }

        if (swapped == 0)
            break;
    }

    return array;
}
double *Insertation_sort(double *array, int size)
{
    for (int i = 1; (i < size); i++)
    {
        int flag = 0;
        if (array[i] > array[i - 1])
            continue;
        for (int k = i - 1; k >= 0; k--)
        {
            if (array[k] <= array[i])
            {
                double tmp = array[i];
                for (int l = i - 1; l >= k + 1; l--)
                {
                    array[l + 1] = array[l];
                }
                array[k + 1] = tmp;
                flag = 1;
                break;
            }
        }
        if (flag == 0)
        {
            double temp = array[i];
            for (int l = i - 1; l >= 0; l--)
            {
                array[l + 1] = array[l];
            }
            array[0] = temp;
        }
    }
    return array;
}
double *Merge_sort_divide(double *array, int start, int end)
{
    int middle = start + (end - start) / 2;
    int size = (end - start) + 1;

    if (size == 1)
    {
        // double *merged = Merge_sort_merge(array, array, 1, 1);
        double *_array = malloc(1 * sizeof(double));
        if (_array == NULL)
            return NULL;
        _array[0] = array[start];
        return _array;
    }

    double *pt1 = Merge_sort_divide(array, start, (middle));
    if (pt1 == NULL)
    {
        return NULL;
    }

    double *pt2 = Merge_sort_divide(array, (middle + 1), end);
    if (pt2 == NULL)
    {
        free(pt1);
        return NULL;
    }
    double *merged = Merge_sort_merge(pt1, pt2, middle - start + 1, end - middle);
    if (merged == NULL)
    {
        free(pt1);
        free(pt2);
        return NULL;
    }
    free(pt1);
    free(pt2);
    return merged;
}

double *Merge_sort_merge(double *array_1, double *array_2, int size_1, int size_2)
{
    int merged_size = size_1 + size_2;
    double *help_array = malloc(merged_size * sizeof(double));
    if (help_array == NULL)
        return NULL;
    int i = 0, j = 0;
    while (i + j < merged_size)
    {
        if (i == size_1)
        {
            help_array[i + j] = array_2[j];
            j++;
            continue;
        }
        else if (j == size_2)
        {
            help_array[i + j] = array_1[i];
            i++;
            continue;
        }
        if (array_1[i] <= array_2[j])
        {
            help_array[i + j] = array_1[i];
            i++;
        }
        else
        {
            help_array[i + j] = array_2[j];
            j++;
        }
    }
    return help_array;
}
double *Merge_sort_func_wrapper(double *array, int size)
{
    return Merge_sort_divide(array, 0, size - 1);
}
double *Quick_sort(double *array, int start, int end)
{
    if (start >= end)
    {
        double *_array = malloc(1 * sizeof(double));
        if (_array == NULL)
            return NULL;
        _array[0] = array[start];
        return _array;
    }
    int pivot_index = Quick_sort_partition(array + start, end - start + 1);
    pivot_index += start;
    Quick_sort(array, start, pivot_index - 1);
    Quick_sort(array, pivot_index + 1, end);
    return array;
}

int Quick_sort_partition(double *array, int size)
{
    if (array == NULL || size <= 0)
        return 0;
    int pivot_index = size / 2;
    double pivot = array[pivot_index];
    for (int i = 0; i < size; i++)
    {
        if ((i < pivot_index) && (array[i] > pivot))
        {
            double tmp = array[i];
            for (int j = i; j < pivot_index; j++)
            {
                array[j] = array[j + 1];
            }
            array[pivot_index] = tmp;
            pivot_index -= 1;
            i--;
            continue;
        }
        if ((i > pivot_index) && (array[i] < pivot))
        {

            double tmp = array[i];
            for (int j = i; j > pivot_index; j--)
            {
                array[j] = array[j - 1];
            }
            array[pivot_index] = tmp;
            pivot_index += 1;
        }
    }

    return pivot_index;
}
double *Quick_sort_func_wrapper(double *array, int size)
{
    return Quick_sort(array, 0, size - 1);
}

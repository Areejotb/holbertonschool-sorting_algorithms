#include "sort.h"
/**
 * swap_ints - Swaps two integers in an array
 * @a: Pointer to the first integer
 * @b: Pointer to the second integer
 */
static void swap_ints(int *a, int *b)
{
	int tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}
/**
 * lomuto_partition - Partitions an array using the Lomuto scheme
 * @array: The whole array (used for printing)
 * @size: Size of the whole array
 * @low: Starting index of the partition
 * @high: Ending index of the partition (pivot)
 *
 * Return: Final index of the pivot
 */
static size_t lomuto_partition(int *array, size_t size, size_t low,
		size_t high)
{
	int pivot = array[high];
	size_t i = low, j;

	for (j = low; j < high; j++)
	{
		if (array[j] < pivot)
		{
			if (i != j)
			{
				swap_ints(&array[i], &array[j]);
				print_array(array, size);
			}
			i++;
		}
	}
	if (i != high && array[i] != array[high])
	{
		swap_ints(&array[i], &array[high]);
		print_array(array, size);
	}
	return (i);
}
/**
 * quick_sort_rec - Recursively sorts a partition of the array
 * @array: The whole array
 * @size: Size of the whole array
 * @low: Starting index of the partition
 * @high: Ending index of the partition
 */
static void quick_sort_rec(int *array, size_t size, size_t low, size_t high)
{
	size_t p;

	if (low >= high)
		return;
	p = lomuto_partition(array, size, low, high);
	if (p > low)
		quick_sort_rec(array, size, low, p - 1);
	quick_sort_rec(array, size, p + 1, high);
}
/**
 * quick_sort - Sorts an array of integers in ascending order
 * using the Quick sort algorithm (Lomuto partition scheme)
 * @array: The array to sort
 * @size: Number of elements in the array
 */
void quick_sort(int *array, size_t size)
{
	if (array == NULL || size < 2)
		return;
	quick_sort_rec(array, size, 0, size - 1);
}

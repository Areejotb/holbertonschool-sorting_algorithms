#include "sort.h"

/**
 * swap_ints - Swaps two integers in an array.
 * @a: First integer.
 * @b: Second integer.
 */
static void swap_ints(int *a, int *b)
{
	int tmp = *a;

	*a = *b;
	*b = tmp;
}

/**
 * hoare_partition - Partitions a subarray using the Hoare scheme.
 * @array: Full array (for printing).
 * @size: Full size of @array.
 * @low: Starting index of the partition.
 * @high: Ending index of the partition (pivot is array[high]).
 *
 * Return: Partition split index.
 */
static ssize_t hoare_partition(int *array, size_t size, ssize_t low, ssize_t high)
{
	int pivot = array[high];
	ssize_t i = low - 1, j = high + 1;

	while (1)
	{
		do {
			i++;
		} while (array[i] < pivot);

		do {
			j--;
		} while (array[j] > pivot);

		if (i >= j)
			return (j);

		swap_ints(&array[i], &array[j]);
		print_array(array, size);
	}
}

/**
 * hoare_sort - Recursively sorts subarrays using Hoare quick sort.
 * @array: Full array.
 * @size: Full size of @array.
 * @low: Starting index.
 * @high: Ending index.
 */
static void hoare_sort(int *array, size_t size, ssize_t low, ssize_t high)
{
	ssize_t pivot_idx;

	if (low < high)
	{
		pivot_idx = hoare_partition(array, size, low, high);
		hoare_sort(array, size, low, pivot_idx);
		hoare_sort(array, size, pivot_idx + 1, high);
	}
}

/**
 * quick_sort_hoare - Sorts an array of integers in ascending order using
 *                    the Quick sort algorithm (Hoare partition scheme).
 * @array: The array to be sorted.
 * @size: Number of elements in @array.
 */
void quick_sort_hoare(int *array, size_t size)
{
	if (array == NULL || size < 2)
		return;

	hoare_sort(array, size, 0, (ssize_t)size - 1);
}

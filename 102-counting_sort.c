#include <stdlib.h>
#include "sort.h"

/**
 * counting_sort - Sorts an array of integers in ascending order using
 *                 the Counting sort algorithm.
 * @array: The array to be sorted.
 * @size: Number of elements in @array.
 */
void counting_sort(int *array, size_t size)
{
	int *count, *sorted, max = 0;
	size_t i, k;

	if (array == NULL || size < 2)
		return;
	for (i = 0; i < size; i++)
		if (array[i] > max)
			max = array[i];
	k = (size_t)max + 1;
	count = malloc(sizeof(int) * k);
	sorted = malloc(sizeof(int) * size);
	if (count == NULL || sorted == NULL)
	{
		free(count), free(sorted);
		return;
	}
	for (i = 0; i < k; i++)
		count[i] = 0;
	for (i = 0; i < size; i++)
		count[array[i]]++;
	for (i = 1; i < k; i++)
		count[i] += count[i - 1];
	print_array(count, k);
	for (i = size; i > 0; i--)
		sorted[--count[array[i - 1]]] = array[i - 1];
	for (i = 0; i < size; i++)
		array[i] = sorted[i];
	free(sorted), free(count);
}

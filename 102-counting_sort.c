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
	int *count, *sorted, max;
	size_t i, k;

	if (array == NULL || size < 2)
		return;

	max = array[0];
	for (i = 1; i < size; i++)
	{
		if (array[i] > max)
			max = array[i];
	}

	k = (size_t)max + 1;
	count = malloc(sizeof(int) * k);
	if (count == NULL)
		return;

	for (i = 0; i < k; i++)
		count[i] = 0;

	for (i = 0; i < size; i++)
		count[array[i]] += 1;

	for (i = 1; i < k; i++)
		count[i] += count[i - 1];

	print_array(count, k);

	sorted = malloc(sizeof(int) * size);
	if (sorted == NULL)
	{
		free(count);
		return;
	}

	for (i = size; i > 0; i--)
	{
		count[array[i - 1]] -= 1;
		sorted[count[array[i - 1]]] = array[i - 1];
	}

	for (i = 0; i < size; i++)
		array[i] = sorted[i];

	free(sorted);
	free(count);
}

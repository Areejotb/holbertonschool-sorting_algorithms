#include <stdlib.h>
#include "sort.h"

/**
 * get_max - Finds the maximum integer in an array.
 * @array: The array to inspect.
 * @size: Number of elements in @array.
 *
 * Return: The largest integer in @array.
 */
static int get_max(int *array, size_t size)
{
	int max = array[0];
	size_t i;

	for (i = 1; i < size; i++)
	{
		if (array[i] > max)
			max = array[i];
	}
	return (max);
}

/**
 * count_sort_digit - Performs counting sort on @array based on a digit.
 * @array: The array to sort.
 * @size: Number of elements in @array.
 * @exp: Current digit exponent (1, 10, 100, ...).
 * @buffer: Temporary buffer of length @size.
 */
static void count_sort_digit(int *array, size_t size, int exp, int *buffer)
{
	int count[10] = {0};
	size_t i;

	for (i = 0; i < size; i++)
		count[(array[i] / exp) % 10]++;

	for (i = 1; i < 10; i++)
		count[i] += count[i - 1];

	for (i = size; i > 0; i--)
	{
		buffer[count[(array[i - 1] / exp) % 10] - 1] = array[i - 1];
		count[(array[i - 1] / exp) % 10]--;
	}

	for (i = 0; i < size; i++)
		array[i] = buffer[i];
}

/**
 * radix_sort - Sorts an array of integers in ascending order using
 *              the LSD Radix sort algorithm.
 * @array: The array to be sorted.
 * @size: Number of elements in @array.
 */
void radix_sort(int *array, size_t size)
{
	int *buffer, max, exp;

	if (array == NULL || size < 2)
		return;

	buffer = malloc(sizeof(int) * size);
	if (buffer == NULL)
		return;

	max = get_max(array, size);
	for (exp = 1; max / exp > 0; exp *= 10)
	{
		count_sort_digit(array, size, exp, buffer);
		print_array(array, size);
	}

	free(buffer);
}

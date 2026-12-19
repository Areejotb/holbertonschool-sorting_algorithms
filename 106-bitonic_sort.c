#include <stdio.h>
#include "sort.h"

/**
 * swap_if - Compares and swaps two elements according to sort direction.
 * @array: Full array (for printing).
 * @size: Full size of @array.
 * @a: Index of first element.
 * @b: Index of second element.
 * @dir: 1 for ascending (UP), 0 for descending (DOWN).
 */
static void swap_if(int *array, size_t size, size_t a, size_t b, int dir)
{
	int tmp;

	if ((dir == 1 && array[a] > array[b]) || (dir == 0 && array[a] < array[b]))
	{
		tmp = array[a];
		array[a] = array[b];
		array[b] = tmp;
		print_array(array, size);
	}
}

/**
 * bitonic_merge - Recursively sorts a bitonic sequence in the given direction.
 * @array: Full array.
 * @size: Full size of @array.
 * @start: Starting index of the sequence.
 * @count: Length of the sequence (power of 2).
 * @dir: 1 for UP, 0 for DOWN.
 */
static void bitonic_merge(int *array, size_t size,
			  size_t start, size_t count, int dir)
{
	size_t half, i;

	if (count < 2)
		return;

	half = count / 2;
	for (i = start; i < start + half; i++)
		swap_if(array, size, i, i + half, dir);

	bitonic_merge(array, size, start, half, dir);
	bitonic_merge(array, size, start + half, half, dir);
}

/**
 * bitonic_rec - Builds bitonic sequences and merges them.
 * @array: Full array.
 * @size: Full size of @array.
 * @start: Starting index.
 * @count: Length of subarray (power of 2).
 * @dir: 1 for UP, 0 for DOWN.
 */
static void bitonic_rec(int *array, size_t size,
			size_t start, size_t count, int dir)
{
	size_t half;
	const char *dir_str = dir ? "UP" : "DOWN";

	if (count < 2)
		return;

	half = count / 2;
	printf("Merging [%lu/%lu] (%s):\n", count, size, dir_str);
	print_array(array + start, count);

	bitonic_rec(array, size, start, half, 1);
	bitonic_rec(array, size, start + half, half, 0);
	bitonic_merge(array, size, start, count, dir);

	printf("Result [%lu/%lu] (%s):\n", count, size, dir_str);
	print_array(array + start, count);
}

/**
 * bitonic_sort - Sorts an array of integers in ascending order using
 *                the Bitonic sort algorithm.
 * @array: The array to be sorted.
 * @size: Number of elements in @array (power of 2).
 */
void bitonic_sort(int *array, size_t size)
{
	if (array == NULL || size < 2)
		return;

	bitonic_rec(array, size, 0, size, 1);
}

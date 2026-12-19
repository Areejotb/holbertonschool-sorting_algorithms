#include <stdio.h>
#include <stdlib.h>
#include "sort.h"

/**
 * merge_subarrays - Merges two sorted subarrays into a single sorted range.
 * @array: Original array.
 * @buffer: Temporary buffer of size @size.
 * @start: Starting index of the range.
 * @mid: Split index (start of right subarray).
 * @end: Ending index (exclusive) of the range.
 */
static void merge_subarrays(int *array, int *buffer,
			    size_t start, size_t mid, size_t end)
{
	size_t i = start, j = mid, k = start;

	printf("Merging...\n");
	printf("[left]: ");
	print_array(array + start, mid - start);
	printf("[right]: ");
	print_array(array + mid, end - mid);

	while (i < mid && j < end)
	{
		if (array[i] <= array[j])
			buffer[k++] = array[i++];
		else
			buffer[k++] = array[j++];
	}
	while (i < mid)
		buffer[k++] = array[i++];
	while (j < end)
		buffer[k++] = array[j++];

	for (i = start; i < end; i++)
		array[i] = buffer[i];

	printf("[Done]: ");
	print_array(array + start, end - start);
}

/**
 * merge_sort_rec - Recursively sorts subarrays using top-down merge sort.
 * @array: Original array.
 * @buffer: Temporary buffer of size @size.
 * @start: Starting index (inclusive).
 * @end: Ending index (exclusive).
 */
static void merge_sort_rec(int *array, int *buffer, size_t start, size_t end)
{
	size_t mid;

	if (end - start < 2)
		return;

	mid = start + (end - start) / 2;
	merge_sort_rec(array, buffer, start, mid);
	merge_sort_rec(array, buffer, mid, end);
	merge_subarrays(array, buffer, start, mid, end);
}

/**
 * merge_sort - Sorts an array of integers in ascending order using
 *              the Merge sort algorithm.
 * @array: The array to be sorted.
 * @size: Number of elements in @array.
 */
void merge_sort(int *array, size_t size)
{
	int *buffer;

	if (array == NULL || size < 2)
		return;

	buffer = malloc(sizeof(int) * size);
	if (buffer == NULL)
		return;

	merge_sort_rec(array, buffer, 0, size);
	free(buffer);
}

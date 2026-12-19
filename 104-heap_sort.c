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
 * sift_down - Restores the max-heap property for a subtree rooted at @root.
 * @array: Array representing the heap.
 * @size: Full size of @array (for printing).
 * @root: Root index of the subtree.
 * @end: Last index of the current heap.
 */
static void sift_down(int *array, size_t size, size_t root, size_t end)
{
	size_t left, right, swap;

	while ((left = 2 * root + 1) <= end)
	{
		right = left + 1;
		swap = root;

		if (array[swap] < array[left])
			swap = left;
		if (right <= end && array[swap] < array[right])
			swap = right;
		if (swap == root)
			return;

		swap_ints(&array[root], &array[swap]);
		print_array(array, size);
		root = swap;
	}
}

/**
 * heap_sort - Sorts an array of integers in ascending order using
 *             the sift-down Heap sort algorithm.
 * @array: The array to be sorted.
 * @size: Number of elements in @array.
 */
void heap_sort(int *array, size_t size)
{
	size_t i, end;

	if (array == NULL || size < 2)
		return;

	for (i = (size - 2) / 2; ; i--)
	{
		sift_down(array, size, i, size - 1);
		if (i == 0)
			break;
	}

	for (end = size - 1; end > 0; end--)
	{
		swap_ints(&array[0], &array[end]);
		print_array(array, size);
		sift_down(array, size, 0, end - 1);
	}
}

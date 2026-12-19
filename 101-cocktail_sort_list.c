#include "sort.h"

/**
 * swap_nodes - Swaps two adjacent nodes in a doubly linked list.
 * @list: Double pointer to the head of the list.
 * @left: First node to swap.
 * @right: Second node to swap (must be left->next).
 */
static void swap_nodes(listint_t **list, listint_t *left, listint_t *right)
{
	left->next = right->next;
	if (right->next != NULL)
		right->next->prev = left;

	right->prev = left->prev;
	right->next = left;

	if (left->prev != NULL)
		left->prev->next = right;
	else
		*list = right;

	left->prev = right;
}

/**
 * cocktail_sort_list - Sorts a doubly linked list of integers in ascending
 *                      order using the Cocktail shaker sort algorithm.
 * @list: Double pointer to the head of the list.
 */
void cocktail_sort_list(listint_t **list)
{
	listint_t *curr;
	int swapped = 1;

	if (list == NULL || *list == NULL || (*list)->next == NULL)
		return;

	while (swapped)
	{
		swapped = 0;
		for (curr = *list; curr->next != NULL; curr = curr->next)
		{
			if (curr->n > curr->next->n)
			{
				swap_nodes(list, curr, curr->next);
				print_list(*list);
				swapped = 1;
				curr = curr->prev;
			}
		}
		if (!swapped)
			break;

		swapped = 0;
		for (curr = curr->prev; curr->prev != NULL; curr = curr->prev)
		{
			if (curr->n < curr->prev->n)
			{
				swap_nodes(list, curr->prev, curr);
				print_list(*list);
				swapped = 1;
				curr = curr->next;
			}
		}
	}
}

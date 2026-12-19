#include <stdlib.h>
#include <string.h>
#include "deck.h"

/**
 * card_value - Maps a card value string to a numeric rank (1..13).
 * @value: Card value string ("Ace" to "King").
 *
 * Return: Numeric rank from 1 to 13, or 0 if invalid.
 */
static int card_value(const char *value)
{
	const char *values[13] = {
		"Ace", "2", "3", "4", "5", "6", "7",
		"8", "9", "10", "Jack", "Queen", "King"
	};
	int i;

	for (i = 0; i < 13; i++)
	{
		if (strcmp(value, values[i]) == 0)
			return (i + 1);
	}
	return (0);
}

/**
 * compare_nodes - Comparator for qsort on deck_node_t pointers.
 * @a: Pointer to first deck_node_t pointer.
 * @b: Pointer to second deck_node_t pointer.
 *
 * Return: Negative if a < b, positive if a > b, 0 if equal.
 */
static int compare_nodes(const void *a, const void *b)
{
	const deck_node_t *node_a = *(const deck_node_t *const *)a;
	const deck_node_t *node_b = *(const deck_node_t *const *)b;
	int val_a = card_value(node_a->card->value);
	int val_b = card_value(node_b->card->value);

	if (node_a->card->kind != node_b->card->kind)
		return ((int)node_a->card->kind - (int)node_b->card->kind);
	return (val_a - val_b);
}

/**
 * sort_deck - Sorts a doubly linked list deck of 52 cards.
 * @deck: Double pointer to the head of the deck.
 */
void sort_deck(deck_node_t **deck)
{
	deck_node_t *nodes[52], *curr;
	size_t i = 0;

	if (deck == NULL || *deck == NULL)
		return;

	curr = *deck;
	while (curr != NULL && i < 52)
	{
		nodes[i++] = curr;
		curr = curr->next;
	}
	if (i < 2)
		return;

	qsort(nodes, i, sizeof(deck_node_t *), compare_nodes);

	*deck = nodes[0];
	nodes[0]->prev = NULL;
	for (curr = NULL, i = 0; i < 52 && nodes[i] != NULL; i++)
	{
		nodes[i]->prev = curr;
		nodes[i]->next = (nodes[i + 1] != NULL && i + 1 < 52) ? nodes[i + 1] : NULL;
		curr = nodes[i];
	}
}

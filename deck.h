#ifndef DECK_H
#define DECK_H

#include <stddef.h>

/**
 * enum kind_e - Suit of a playing card.
 * @SPADE: Spades suit (0).
 * @HEART: Hearts suit (1).
 * @CLUB: Clubs suit (2).
 * @DIAMOND: Diamonds suit (3).
 */
typedef enum kind_e
{
	SPADE = 0,
	HEART,
	CLUB,
	DIAMOND
} kind_t;

/**
 * struct card_s - Playing card.
 * @value: Value of the card ("Ace" to "King").
 * @kind: Kind of the card.
 */
typedef struct card_s
{
	const char *value;
	const kind_t kind;
} card_t;

/**
 * struct deck_node_s - Deck of cards node.
 * @card: Pointer to the card of the node.
 * @prev: Pointer to the previous node of the list.
 * @next: Pointer to the next node of the list.
 */
typedef struct deck_node_s
{
	const card_t *card;
	struct deck_node_s *prev;
	struct deck_node_s *next;
} deck_node_t;

void sort_deck(deck_node_t **deck);

#endif /* DECK_H */

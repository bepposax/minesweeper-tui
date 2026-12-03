/**
 * @file history.h
 * @author Ivano Izzo
 */
#ifndef HISTORY_H
#define HISTORY_H

typedef struct Page *page_t;
typedef struct Book *book_t;

/**
 * @brief appends a board state (page) in the history book
 * @param text the board state as text
 */
void hist_append(const char *text);

/**
 * @brief frees the saved history book
 */
void hist_free();

/**
 * @brief prints the game history move by move, 
 * every time 'h' or arrow keys are pressed
 * @return the user's input: 'q' to quit, 'r' to restart, 'n' for a new game
 */
int hist_show();

#endif
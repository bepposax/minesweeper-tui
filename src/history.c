/**
 * @file history.c
 * @author Ivano Izzo
 */
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include "history.h"
#include "board.h"
#include "symbols.h"
#include "utils.h"

struct Page {
    page_t prev;
    char *text;
    page_t next;
};
struct Book {
    page_t first;
    page_t last;
};

static book_t history = NULL;

/**
 * @brief prints one of the last game's board states
 * @param page the state page to print
 * @return true if printable; false otherwise
 */
static bool print_page(page_t page);

/**
 * @return a new history book
 */
static book_t hist_new()
{
    book_t h = calloc(1, sizeof(struct Book));

    if (!h)
        REPORT_AND_EXIT("Failed to allocate history");

    return h;
}

void hist_append(const char *text)
{
    page_t n = malloc(sizeof *n);
    if (!n)
        REPORT_AND_EXIT("Failed to append");
    if (!history)
        history = hist_new();
    n->prev = history->last;
    n->next = NULL;
    n->text = malloc(strlen(text) + 1);
    if (!n->text)
        REPORT_AND_EXIT("Failed to append");
    strcpy(n->text, text);
    if (history->last)
        history->last->next = n;
    else
        history->first = n;
    history->last = n;
}

void hist_free()
{
    if(!history)
        return;

    page_t page = history->first, next;

    while(page)
    {
        next = page->next;
        free(page->text);
        free(page);
        page = next;
    }
    free(history);
    history = NULL;
}

int hist_show()
{
    if (!history || !history->first)
        return 'q';
    
    int ch;
    page_t page = history->first;

    print_page(page);
    while ((ch = getch()) != ERR)
    {
        if (ch >= 0 && ch < 256)
            ch = tolower(ch);
        if (ch == 'q' || ch == 'n' || ch == 'r')
            break;
        if ((ch == 'h' || ch == KEY_RIGHT) && page->next)
        {
            page = page->next;
            print_page(page);
        }
        else if (ch == KEY_LEFT && page->prev)
        {
            page = page->prev;
            print_page(page);
        }
        else if (ch == KEY_RESIZE)
            print_page(page);
    }
    hist_free();

    return ch;
}

static bool print_page(page_t page)
{
    if (!is_printable(board.height, board.width))
        return false;
    clear();
    refresh();
    printf("%s", page->text);
    fflush(stdout);
    print_results();
    attron(A_BOLD);
    if (page->prev)
        mvprintw(board.height - 1, board.width / 2 - 3, "%s%s", LEFT_H, LINE_H);
    mvprintw(board.height - 1, board.width / 2, "%s", LINE_V);
    if (page->next)
        mvprintw(board.height - 1, board.width / 2 + 2, "%s%s", LINE_H, RIGHT_H);
    attroff(A_BOLD);
    return true;
}

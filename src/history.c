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
    int number;
};
struct Book {
    page_t first;
    page_t last;
    int npages;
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
    page_t new_page = malloc(sizeof *new_page);
    if (!new_page)
        REPORT_AND_EXIT("Failed to append");
    if (!history)
        history = hist_new();
    new_page->number = history->npages++;
    new_page->prev = history->last;
    new_page->next = NULL;
    new_page->text = malloc(strlen(text) + 1);
    if (!new_page->text)
        REPORT_AND_EXIT("Failed to append");
    strcpy(new_page->text, text);
    if (history->last)
        history->last->next = new_page;
    else
        history->first = new_page;
    history->last = new_page;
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

    int len = snprintf(NULL, 0, "%d/%d", page->number, history->npages - 1);
    char *index = malloc(len + 1);
    int index_col = (board.width - len) / 2 + !(len % 2),
        border_start = index_col - 4, 
        border_end = border_start + len + 7;

    if (!index)
        REPORT_AND_EXIT("Failed to allocate memory");
    sprintf(index, "%d/%d", page->number, history->npages - 1);
    
    clear();
    refresh();
    printf("%s", page->text);
    fflush(stdout);
    print_results();

    attron(A_BOLD);
    mvprintw(board.height - 2, border_start, ARC1);
    if (page->prev)
        printw(" %s", ARROW_L);
    mvprintw(board.height - 2, index_col, "%s", index);
    if (page->next)
        printw(" %s", ARROW_R);
    mvprintw(board.height - 2, border_end, ARC0);
    mvprintw(board.height - 1, border_start, ARC2);
    for (int i = border_start; i < border_end; ++i)
        printw("%s", LINE_H);
    mvprintw(board.height - 1, border_end, ARC3);
    attroff(A_BOLD);

    free(index);

    return true;
}

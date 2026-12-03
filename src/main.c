/**
 * @file main.c
 * @author Ivano Izzo
 */
#include <ncurses.h>
#include <locale.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include "difficulty.h"
#include "board.h"
#include "minesweeper.h"

static void signals_init();
static void ncurses_init();
static void cleanup();
static void sig_handler(int signo);

int main(void)
{
    int diff, choice;

    signals_init();
    ncurses_init();
    do
    {
        choice = 0;
        if ((diff = select_diff()))
        {
            create_board(diff);
            choice = game_loop();
            free_board();
        }
    } while (choice == 'n');

    return 0;
}

static void signals_init()
{
    signal(SIGHUP, sig_handler);
    signal(SIGINT, sig_handler);
    signal(SIGQUIT, sig_handler);
    signal(SIGABRT, sig_handler);
    signal(SIGTERM, sig_handler);
    atexit(cleanup);
}

static void ncurses_init()
{
    setlocale(LC_ALL, "");
    initscr();
    raw();
    noecho();
    curs_set(0);
    nodelay(stdscr, FALSE);
    mousemask(ALL_MOUSE_EVENTS, NULL);
    mouseinterval(1);
    keypad(stdscr, TRUE);
    if(has_colors())
    {
        start_color();
        use_default_colors();
        for (int i = 1; i < 8; ++i)
            init_pair(i, i, -1);
    }
}

static void cleanup()
{
    endwin();
    printf("\033[0 q"); // reset cursor default style
    fflush(stdout);
}

static void sig_handler(int signo)
{
    cleanup();
    _exit(128 + signo);
}
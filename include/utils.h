/**
 * @file utils.h
 * @author Ivano Izzo
 */
#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>

#define REPORT_AND_EXIT(msg) do { \
    endwin(); \
    fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, (msg)); \
    exit(EXIT_FAILURE); \
} while (0)

static inline void term_send(const char *mode) {
    printf("%s", mode);
    fflush(stdout);
}

static inline void term_report_mouse_position(int r) { term_send(r ? "\033[?1003h": "\033[?1003l"); }
static inline void term_reset_cursor() { term_send("\033[0 q"); }

#endif
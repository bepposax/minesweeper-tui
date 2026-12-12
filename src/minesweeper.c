/**
 * @file minesweeper.c
 * @author Ivano Izzo
 */
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include "minesweeper.h"
#include "string-builder.h"
#include "history.h"
#include "timer.h"
#include "symbols.h"

int goal, uncovered_cells, mines_left, moves;
bool game_over, lost;

/**
 * @brief places the mines randomly on the board
 * @param row the first played cell's row
 * @param col the first played cell's column
 */
static void place_mines(int row, int col);

/**
 * @brief signals a mine to the cells surrounding it
 * @param row the mine's row
 * @param col the mine's column
 */
static void signal_mine(int row, int col);

/**
 * @brief plays a move in a cell
 * @param row the cell's row
 * @param col the cell's column
 * @return 1 if the game is over
 *         0 if the game is not over
 */
static int play(int row, int col);

/**
 * @brief flags or unflags an undiscovered cell
 * @param row the cell's row
 * @param col the cell's column
 */
static void flag(int row, int col);

/**
 * @brief marks or unmarks an undiscovered cell
 * @param row the cell's row
 * @param col the cell's column
 */
static void mark(int row, int col);

/**
 * @brief discovers the cells surrounding a cell
 * @param row the cell's row
 * @param col the cell's column
 * @return 1 if the game is over
 *         0 if the game is not over
 * @see discoverable
 */
static int discover(int row, int col);

/**
 * @brief checks if the number of flags and mines surrounding this cell match
 * @param row the cell's row
 * @param col the cell's column
 */
static bool discoverable(int row, int col);

/**
 * @brief checks if the game is over
 * @param this the cell to check
 * @return true if the game is over
 *         false if the game is not over
 * @note the game is over if the cell contains a mine or if the number of uncovered cells
 *       is equal to the number of cells on the board minus the number of mines
 *       (i.e. the user has uncovered all the cells that do not contain a mine)
 */
static inline bool is_game_over(cell_t *this)
{
    return (game_over = ((lost = this->is_mine) || (goal - uncovered_cells == 0)));
}

#ifdef TEST
/**
 * @brief sets the board's state as specified in .testing/board.txt
 */
static void init_test_board();

/**
 * @brief places a mine on the board
 * @param row the board's row
 * @param col the board's column
 */
static void place_mine(int row, int col);
#endif

int game_loop(board_t *board)
{
    if (!board) return 0;

    int ch = 0, row, col;
    bool restart = false;

    timer_reset();
    do
    {
        goal = board->rows * board->cols - (mines_left = board->mines);
        uncovered_cells = 0;
        moves = 0;
        game_over = false;

        strfree();
        hist_free();
#ifdef TEST
        init_test_board();
#endif
        print_board(false);
        while (!game_over)
        {
            if ((ch = getch()) == KEY_MOUSE)
            {
                MEVENT event;
                if (getmouse(&event) == OK)
                {
                    row = event.y - 2;
                    col = event.x - 2;
                    if (col % 2 == 0)
                        col /= 2;
                    else
                        continue;
                    if (row >= 0 && row < board->rows && col >= 0 && col < board->cols)
                        if (event.bstate & (BUTTON1_PRESSED | BUTTON2_PRESSED | BUTTON3_PRESSED))
                        {
                            // cell pressed "animation"
                            if (board->cells[row][col].state == UNDISCOVERED)
                                mvprintw(event.y, event.x, CELL_M);
                            if ((ch = getch()) == KEY_MOUSE)
                            {
                                MEVENT releasevent;
                                if (getmouse(&releasevent) == OK)
                                {
                                    if (releasevent.y != event.y || releasevent.x != event.x)
                                    {
                                        print_board(true);
                                        continue;
                                    }
                                    if (event.bstate & BUTTON1_PRESSED)
                                    {
#ifndef TEST
                                        if (!restart && moves == 0)
                                            place_mines(row, col);
#endif
                                        play(row, col);
                                    }
                                    else if (event.bstate & BUTTON2_PRESSED)
                                        mark(row, col);
                                    else if (event.bstate & BUTTON3_PRESSED)
                                        flag(row, col);
                                    if (!timer_running)
                                        timer_start();
                                }
                            }
                        }
                }
            }
            if (ch == KEY_RESIZE)
                print_board(true);
            if ((ch = tolower(ch)) == 'n' || ch == 'q')
            {
                strfree();
                hist_free();
                timer_stop();
                offset = 0;

                return ch;
            }
            else if (ch == 'r')
            {
                if (moves)
                {
                    restart = true;
                    reset_board();
                    timer_stop();
                    timer_reset();
                    uncovered_cells = moves = 0;
                    mines_left = board->mines;
                }
                strfree();
                hist_free();
#ifdef TEST
                init_test_board();
#endif
                print_board(false);
            }
        }
        // game over
        print_board(false);
        timer_stop();
        while ((ch = tolower(getch())) != 'q' && ch != 'n' && ch != 'r')
        {
            if (ch == 'h' && ((ch = hist_show()) == 'q' || ch == 'n' || ch == 'r'))
                break;
            if (ch == KEY_RESIZE)
                print_board(true);
        }
        if (ch == 'r')
        {
            restart = true;
            reset_board();
            strfree();
            hist_free();
            timer_stop();
            timer_reset();
        }
    } while (ch == 'r');
    timer_stop();
    strfree();
    hist_free();
    offset = 0;

    return ch;
}

static void place_mines(int row, int col)
{
    int mine_row, mine_col, mines_to_place = board.mines;
    cell_t *pos;

    if (mines_to_place < board.rows * board.cols)
    {
        srand(time(NULL));
        while (mines_to_place)
        {
            do
            {
                mine_row = rand() % board.rows;
                mine_col = rand() % board.cols;
            } while (mine_row == row && mine_col == col);
            if (!(pos = &(board.cells[mine_row][mine_col]))->is_mine)
            {
                pos->is_mine = true;
                signal_mine(mine_row, mine_col);
                mines_to_place--;
            }
        }
    }
    else
    {
        for (int i = 0; i < board.rows; ++i)
            for (int j = 0; j < board.cols; ++j)
                board.cells[i][j].is_mine = true;
    }
}

#ifdef TEST
static void place_mine(int row, int col)
{
    bool *is_mine = &(board.cells[row][col].is_mine);

    if (!(*is_mine))
    {
        *is_mine = true;
        signal_mine(row, col);
        board.mines++;
    }
}

static void init_test_board()
{
    FILE *f;

    if (!(f = fopen(".testing/board.txt", "r")))
    {
        fprintf(stderr, "%s:%d: Error: Can't open file\n", __FILE__, __LINE__ - 2);
        exit(EXIT_FAILURE);
    }
    for (int row = 0; row < board.rows; ++row)
        for (int col = 0; col < board.cols; ++col)
            switch (fgetc(f))
            {
            case '*':
                place_mine(row, col);
                break;
            case '.':
                board.cells[row][col].state = DISCOVERED;
                uncovered_cells++;
                break;
            case '#':
                board.cells[row][col].state = UNDISCOVERED;
                break;
            case 'f':
                flag(row, col);
                break;
            case 'm':
                mark(row, col);
                break;
            case 'F':
                place_mine(row, col);
                flag(row, col);
                break;
            case 'M':
                place_mine(row, col);
                mark(row, col);
                break;
            case ' ':
            case '\n':
                col--;
                break;
            }
    fclose(f);
    goal = board.rows * board.cols - (mines_left = board.mines);
}
#endif

static void signal_mine(int row, int col)
{
    cell_t *pos;

    for (int i = row - 1; i <= row + 1; i++)
        if (i >= 0 && i < board.rows)
            for (int j = col - 1; j <= col + 1; j++)
                if (j >= 0 && j < board.cols)
                    if (!(pos = &(board.cells[i][j]))->is_mine)
                        (pos->surrounding_mines)++;
}

static void flag(int row, int col)
{
    cell_state_t *state = &board.cells[row][col].state;

    if (*state != DISCOVERED)
    {
        *state = *state == FLAGGED ? UNDISCOVERED : FLAGGED;
        *state == FLAGGED ? mines_left-- : mines_left++;
        print_board(false);
    }
}

static void mark(int row, int col)
{
    cell_state_t *state = &board.cells[row][col].state;

    if (*state != DISCOVERED)
    {
        if (*state == FLAGGED)
            mines_left++;
        *state = *state == MARKED ? UNDISCOVERED : MARKED;
        print_board(false);
    }
}

static int play(int row, int col)
{
    cell_t *pos = &(board.cells[row][col]);

    if (pos->state == FLAGGED || pos->state == MARKED)
        return 0;
    if (pos->state == DISCOVERED)
    {
        if (!pos->surrounding_mines)
            return 0;
        if (discoverable(row, col))
        {
            moves++;
            for (int i = row - 1; i <= row + 1; i++)
                if (i >= 0 && i < board.rows)
                    for (int j = col - 1; j <= col + 1; j++)
                        if (j >= 0 && j < board.cols && board.cells[i][j].state != FLAGGED)
                        {
                            discover(i, j);
                            if (is_game_over(&board.cells[i][j]))
                                return 1;
                        }
        }
        else
            return 0;
    }
    else
    {
        moves++;
        pos->state = DISCOVERED;
        if (!pos->is_mine)
            uncovered_cells++;
        if (is_game_over(pos))
            return 1;
        discover(row, col);
    }
    print_board(false);
    return 0;
}

static int discover(int row, int col)
{
    cell_t *this = &(board.cells[row][col]);
    cell_t *neighbor;

    if (this->state != DISCOVERED)
    {
        if (this->state == FLAGGED)
            mines_left++;
        this->state = DISCOVERED;
        if (!this->is_mine)
            uncovered_cells++;
        if (is_game_over(this))
            return 1;
    }
    for (int i = row - 1; i <= row + 1; i++)
        if (i >= 0 && i < board.rows)
            for (int j = col - 1; j <= col + 1; j++)
                if (j >= 0 && j < board.cols)
                {
                    if ((neighbor = &(board.cells[i][j]))->state != DISCOVERED)
                    {
                        if (!neighbor->surrounding_mines && !neighbor->is_mine)
                            discover(i, j);
                        else if (!this->surrounding_mines)
                        {
                            neighbor->state = DISCOVERED;
                            uncovered_cells++;
                            if (is_game_over(neighbor))
                                return 1;
                        }
                    }
                }
    return 0;
}

static bool discoverable(int row, int col)
{
    int flags = 0;
    bool undiscovered_neighbors = false;
    cell_t *neighbor;

    for (int i = row - 1; i <= row + 1; i++)
        if (i >= 0 && i < board.rows)
            for (int j = col - 1; j <= col + 1; j++)
                if (j >= 0 && j < board.cols)
                {
                    if ((neighbor = &(board.cells[i][j]))->state == FLAGGED)
                        flags++;
                    else if (!undiscovered_neighbors && neighbor->state != DISCOVERED)
                        undiscovered_neighbors = true;
                }
    return (flags == board.cells[row][col].surrounding_mines) && undiscovered_neighbors;
}

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <windows.h>
#include <conio.h>
#include <time.h>

#define FIELD_SIZE 20

// field symbols
#define EMPTY_CELL ' '
#define FILLED_CELL '%'
#define HEAD '@'
#define APPLE '#'

// logic symbols
#define TURN_UP 'w'
#define TURN_LEFT 'a'
#define TURN_DOWN 's'
#define TURN_RIGHT 'd'

unsigned short field[FIELD_SIZE][FIELD_SIZE] = {0};

short head_x = FIELD_SIZE / 2;
short head_y = FIELD_SIZE / 2;

signed char direction_x = 0, direction_y = 0;

short apple_x = 0, apple_y = 0;
unsigned short tail_length = 3;

bool game_over = false;

void draw_horizontal_border()
{
    printf("-");
    for (int i = 0; i < FIELD_SIZE; ++i)
        printf("--");
    printf("\n");
}

void draw(void)
{
    system("cls");

    for (int i = 0; i < FIELD_SIZE; ++i)
    {
        // top border
        if (i == 0)
            draw_horizontal_border();

        for (int j = 0; j < FIELD_SIZE; ++j)
        {
            // left border
            if (j == 0)
                printf("|");

            // right border
            char end_symbol = ' ';
            if (j == FIELD_SIZE - 1)
                end_symbol = '|';

            if (j == head_x && i == head_y)
            {
                printf("%c%c", HEAD, end_symbol);
                continue;
            }

            if (j == apple_x && i == apple_y)
            {
                printf("%c%c", APPLE, end_symbol);
                continue;
            }

            printf("%c%c", (field[i][j] == 0 ? EMPTY_CELL : FILLED_CELL), end_symbol);
        }
        printf("\n");

        // bottom border
        if (i == FIELD_SIZE - 1)
            draw_horizontal_border();
    }
}

void update_direction()
{
    if (!_kbhit())
        return;

    char current_direction = _getch();
    switch (current_direction)
    {
    case TURN_RIGHT:
        if (direction_x != -1)
        {
            direction_x = 1;
            direction_y = 0;
        }
        break;
    case TURN_LEFT:
        if (direction_x != 1)
        {
            direction_x = -1;
            direction_y = 0;
        }
        break;
    case TURN_UP:
        if (direction_y != 1)
        {
            direction_y = -1;
            direction_x = 0;
        }
        break;
    case TURN_DOWN:
        if (direction_y != -1)
        {
            direction_y = 1;
            direction_x = 0;
        }
        break;
    }
}

void update_head_position(void)
{
    update_direction();

    head_x += direction_x;
    head_y += direction_y;

    if (head_x >= FIELD_SIZE)
        head_x = 0;
    else if (head_x < 0)
        head_x = FIELD_SIZE - 1;

    if (head_y >= FIELD_SIZE)
        head_y = 0;
    else if (head_y < 0)
        head_y = FIELD_SIZE - 1;
}

void change_field_cells_value(short value)
{
    unsigned short *ptr = &field[0][0];
    for (int i = 0; i < FIELD_SIZE * FIELD_SIZE; ++i)
    {
        if (*ptr != 0)
            *ptr += value;
        ptr++;
    }
}

void update_apple_position(void)
{
    do
    {
        apple_x = rand() % FIELD_SIZE;
        apple_y = rand() % FIELD_SIZE;
    } while (field[apple_y][apple_x] != 0 || (apple_x == head_x && apple_y == head_y));
}

void check_eat_apple(void)
{
    if (head_x == apple_x && head_y == apple_y)
    {
        tail_length++;
        change_field_cells_value(1);
        update_apple_position();
    }
}

bool check_collision_with_tail()
{
    if (field[head_y][head_x] != 0 && (direction_x != 0 || direction_y != 0))
        game_over = true;
}

void spawn_tail()
{
    field[head_y][head_x] = tail_length;
}

void update(void)
{
    change_field_cells_value(-1);

    spawn_tail();
    update_head_position();

    check_collision_with_tail();

    check_eat_apple();
}

void setup(void)
{
    srand(time(NULL));
    update_apple_position();
}

int main(void)
{
    setup();

    while (!game_over)
    {
        draw();
        update();
        Sleep(65);
    }

    printf("YOU LOSE!!! HA-HA.\n");
    printf("Your score: %d.\n", tail_length);

    return 0;
}
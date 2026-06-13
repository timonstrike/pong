#include <stdio.h>

void play_field(int field_width, int field_height, int left_racket_x, int left_racket_y, int right_racket_x,
                int right_racket_y, int ball_x, int ball_y);
void print_score(int left_score, int right_score);
void print_win(int field_width, int field_height, int winner);

int main(void) {
    int field_width = 80, field_height = 25;
    int win_score = 21, left_score = 0, right_score = 0;

    int left_racket_x = 4, left_racket_y = field_height / 2 - 1;
    int right_racket_x = field_width - 5, right_racket_y = field_height / 2 - 1;

    int ball_x = field_width / 2 - 1, ball_y = field_height / 2;
    int ball_dx = -1, ball_dy = 1;

    char command;

    print_score(left_score, right_score);
    play_field(field_width, field_height, left_racket_x, left_racket_y, right_racket_x, right_racket_y,
               ball_x, ball_y);

    while (left_score != win_score && right_score != win_score) {
        if (scanf("%c", &command) != 1) {
            break;
        }

        if (command != '\n') {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
        }

        if ((command == 'A' || command == 'a') && left_racket_y > 1)
            left_racket_y--;
        else if ((command == 'Z' || command == 'z') && left_racket_y + 3 < field_height - 1)
            left_racket_y++;
        else if ((command == 'K' || command == 'k') && right_racket_y > 1)
            right_racket_y--;
        else if ((command == 'M' || command == 'm') && right_racket_y + 3 < field_height - 1)
            right_racket_y++;

        int is_left = (ball_x + ball_dx <= left_racket_x + 1 &&
                       (ball_y >= left_racket_y && ball_y <= left_racket_y + 2));
        int is_right = (ball_x + ball_dx >= right_racket_x - 1 &&
                        (ball_y >= right_racket_y && ball_y <= right_racket_y + 2));

        if (is_left || is_right) {
            ball_dx *= -1;
        }

        if (ball_y <= 1 || ball_y >= field_height - 2) {
            ball_dy *= -1;
        }

        ball_x += ball_dx;
        ball_y += ball_dy;

        if (ball_x <= 0) {
            right_score++;
            ball_x = field_width / 2 - 1;
            ball_y = field_height / 2;
            ball_dx = 1;
        } else if (ball_x >= field_width - 1) {
            left_score++;
            ball_x = field_width / 2 - 1;
            ball_y = field_height / 2;
            ball_dx = -1;
        }

        print_score(left_score, right_score);
        play_field(field_width, field_height, left_racket_x, left_racket_y, right_racket_x, right_racket_y,
                   ball_x, ball_y);
    }

    if (left_score > right_score) {
        print_win(field_width, field_height, 1);
    } else {
        print_win(field_width, field_height, 2);
    }

    return 0;
}

void play_field(int field_width, int field_height, int left_racket_x, int left_racket_y, int right_racket_x,
                int right_racket_y, int ball_x, int ball_y) {
    for (int h = 0; h < field_height; h++) {
        for (int w = 0; w < field_width; w++) {
            if (h == 0 || h == field_height - 1) {
                printf("-");
            } else if (w == 0 || w == field_width - 1) {
                printf("|");
            } else if (w == left_racket_x &&
                       (h == left_racket_y || h == left_racket_y + 1 || h == left_racket_y + 2)) {
                printf("|");
            } else if (w == right_racket_x &&
                       (h == right_racket_y || h == right_racket_y + 1 || h == right_racket_y + 2)) {
                printf("|");
            } else if (w == ball_x && h == ball_y) {
                printf("o");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void print_score(int left_score, int right_score) {
    printf("%39d", left_score);
    printf("  ");
    printf("%-2d", right_score);
    printf("\n");
}

void print_win(int field_width, int field_height, int winner) {
    int x = field_width / 2 - 1 - 6;
    int y = field_height / 2;

    for (int h = 0; h < field_height; h++) {
        for (int w = 0; w < field_width; w++) {
            if (h == 0 || h == field_height - 1) {
                printf("-");
            } else if (w == 0 || w == field_width - 1) {
                printf("|");
            } else if (h == y) {
                if (w == x)
                    printf("P");
                else if (w == x + 1)
                    printf("L");
                else if (w == x + 2)
                    printf("A");
                else if (w == x + 3)
                    printf("Y");
                else if (w == x + 4)
                    printf("E");
                else if (w == x + 5)
                    printf("R");
                else if (w == x + 7)
                    printf("%d", winner);
                else if (w == x + 9)
                    printf("W");
                else if (w == x + 10)
                    printf("I");
                else if (w == x + 11)
                    printf("N");
                else
                    printf(" ");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

#include "test_common.h"
#include "dzen.h"
#include "util.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Expected values follow the sscanf()/atoi() based parsers of the original dzen2. */

static void fail_value(int line, const char *text) {
    fprintf(stderr, "%s:%d: unexpected result for \"%s\"\n", __FILE__, line, text);
    exit(EXIT_FAILURE);
}

static void check_int(int line, const char *text, int max_digits, int expected_consumed, int expected_value) {
    int value = 99;

    if (fast_parse_int(text, &value, max_digits) != expected_consumed || value != expected_value)
        fail_value(line, text);
}

static void check_pos(int line, char *text, int expected_kind, int expected_x, int expected_y) {
    int x = 99, y = 99;

    if (get_pos_vals(text, &x, &y) != expected_kind || x != expected_x || y != expected_y)
        fail_value(line, text);
}

static void check_rect(int line, char *text, int expected_count, int w, int h, int x, int y) {
    int actual[4] = { 99, 99, 99, 99 };

    if (get_rect_vals(text, &actual[0], &actual[1], &actual[2], &actual[3]) != expected_count || actual[0] != w ||
        actual[1] != h || actual[2] != x || actual[3] != y)
        fail_value(line, text);
}

static void check_circle(int line, char *text, int expected_count, int diameter, int angle) {
    int d = 99, a = 99;

    if (get_circle_vals(text, &d, &a) != expected_count || d != diameter || a != angle)
        fail_value(line, text);
}

static void check_area(int line, char *text, int expected_button, const char *expected_command) {
    int  button = 99;
    char command[MAX_CLICKABLE_CMD_LEN];

    get_sens_area(text, &button, command);
    if (button != expected_button || strcmp(command, expected_command) != 0)
        fail_value(line, text);
}

static void check_block(int line, char *text, int expected_count, int expected_align, int expected_width) {
    int align = 99, width = 99;

    if (get_block_align_vals(text, &align, &width) != expected_count || align != expected_align ||
        width != expected_width)
        fail_value(line, text);
}

static void test_integers(void) {
    check_int(__LINE__, "12", 5, 2, 12);
    check_int(__LINE__, "-12x", 5, 3, -12);
    check_int(__LINE__, "+12", 5, 3, 12);
    check_int(__LINE__, "123456", 5, 5, 12345);
    /* Leading whitespace is consumed but does not use up the digit limit. */
    check_int(__LINE__, " \t12345", 5, 7, 12345);
    /* The output is untouched when there is no number. */
    check_int(__LINE__, "", 5, 0, 99);
    check_int(__LINE__, "+", 5, 0, 99);
    check_int(__LINE__, "-", 5, 0, 99);
    check_int(__LINE__, " x", 5, 0, 99);
}

static void test_positions(void) {
    check_pos(__LINE__, "5", 1, 5, 0);
    check_pos(__LINE__, "-5", 1, -5, 0);
    check_pos(__LINE__, "+5", 1, 5, 0);
    check_pos(__LINE__, " 5", 1, 5, 0);
    check_pos(__LINE__, "5;", 1, 5, 0);
    check_pos(__LINE__, "5;3", 3, 5, 3);
    check_pos(__LINE__, "-5;-3", 3, -5, -3);
    check_pos(__LINE__, "0;2", 3, 0, 2);
    check_pos(__LINE__, "5; 3", 3, 5, 3);
    check_pos(__LINE__, "5 ;3", 3, 5, 3);

    /* Y only: X must stay where it is. */
    check_pos(__LINE__, ";2", 2, 0, 2);
    check_pos(__LINE__, ";+2", 2, 0, 2);
    check_pos(__LINE__, ";-2", 2, 0, -2);
    check_pos(__LINE__, "; 2", 2, 0, 2);

    check_pos(__LINE__, ";", 1, 0, 0);
    check_pos(__LINE__, "abc", 1, 0, 0);
    check_pos(__LINE__, "-", 1, 0, 0);

    check_pos(__LINE__, "_LOCK_X", 5, LOCK_X, 0);
    check_pos(__LINE__, "_UNLOCK_X", 5, UNLOCK_X, 0);
    check_pos(__LINE__, "_LEFT", 5, LEFT, 0);
    check_pos(__LINE__, "_RIGHT", 5, RIGHT, 0);
    check_pos(__LINE__, "_CENTER", 5, CENTER, 0);
    check_pos(__LINE__, "_TOP", 5, TOP, 0);
    check_pos(__LINE__, "_BOTTOM", 5, BOTTOM, 0);
}

static void test_shapes(void) {
    check_rect(__LINE__, "10x5", 2, 10, 5, 0, 0);
    check_rect(__LINE__, "10x5+1", 3, 10, 5, 1, 0);
    check_rect(__LINE__, "10x5+1-2", 4, 10, 5, 1, -2);
    check_rect(__LINE__, "10x5-0+3", 4, 10, 5, 0, 3);
    check_rect(__LINE__, "10x5}", 2, 10, 5, 0, 0);
    check_rect(__LINE__, " 10x5", 2, 10, 5, 0, 0);
    check_rect(__LINE__, "10x5 +1 -2", 4, 10, 5, 1, -2);
    check_rect(__LINE__, "10", 1, 10, 0, 0, 0);
    /* Offsets are only valid after a height. */
    check_rect(__LINE__, "10+3", 1, 10, 0, 0, 0);

    check_circle(__LINE__, "10", 1, 10, 0);
    check_circle(__LINE__, "10+90", 2, 10, 90);
    check_circle(__LINE__, "10-90", 2, 10, -90);
    check_circle(__LINE__, "10 90", 2, 10, 90);
    check_circle(__LINE__, " 10", 1, 10, 0);
    /* A sign without digits is not an angle: this stays a full circle. */
    check_circle(__LINE__, "10+", 1, 10, 0);
}

static void test_areas_and_blocks(void) {
    check_area(__LINE__, "3,echo hello", 3, "echo hello");
    check_area(__LINE__, "3, echo a,b", 3, " echo a,b");
    check_area(__LINE__, " 3, cmd", 3, " cmd");
    check_area(__LINE__, ",cmd", 1, "cmd");

    check_block(__LINE__, "100,_LEFT", 2, ALIGNLEFT, 100);
    check_block(__LINE__, "100,_CENTER", 2, ALIGNCENTER, 100);
    check_block(__LINE__, "100,_RIGHT", 2, ALIGNRIGHT, 100);
    check_block(__LINE__, "100, _RIGHT", 2, ALIGNRIGHT, 100);
    check_block(__LINE__, " 100,_RIGHT", 2, ALIGNRIGHT, 100);
    check_block(__LINE__, "100,unknown", 2, -1, 100);
    check_block(__LINE__, "100", 1, -1, 100);
    check_block(__LINE__, "100,", 1, -1, 100);
}

int main(void) {
    test_integers();
    test_positions();
    test_shapes();
    test_areas_and_blocks();

    puts("value parser tests passed");
    return EXIT_SUCCESS;
}

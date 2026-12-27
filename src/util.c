/*
 * (C)opyright MMVI-MMVII Anselm R. Garbe <garbeam at gmail dot com>
 * (C)opyright MMVII Robert Manea <rob dot manea  at gmail dot com>
 * See LICENSE file for license details.
 *
 */

#include "dzen.h"
#include "util.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define ONEMASK ((size_t)(-1) / 0xFF)

void *emalloc(unsigned int size) {
    void *res = malloc(size);

    if (!res)
        eprint("fatal: could not malloc() %u bytes\n", size);
    return res;
}

void eprint(const char *errstr, ...) {
    va_list ap;

    va_start(ap, errstr);
    vfprintf(stderr, errstr, ap);
    va_end(ap);
    exit(EXIT_FAILURE);
}

char *estrdup(const char *str) {
    void *res = strdup(str);

    if (!res)
        eprint("fatal: could not malloc() %u bytes\n", strlen(str));
    return res;
}
void spawn(const char *arg) {
    static const char *shell = NULL;

    if (!shell && !(shell = getenv("SHELL")))
        shell = "/bin/sh";
    if (!arg)
        return;
    /* The double-fork construct avoids zombie processes and keeps the code
     * clean from stupid signal handlers. */
    if (fork() == 0) {
        if (fork() == 0) {
            setsid();
            execl(shell, shell, "-c", arg, (char *)NULL);
            fprintf(stderr, "dzen: execl '%s -c %s'", shell, arg);
            perror(" failed");
        }
        exit(0);
    }
    wait(0);
}

/* Same characters as isspace() in the C locale, without the locale table lookup. */
static inline int is_blank_char(char c) {
    return c == ' ' || (c >= '\t' && c <= '\r');
}

int fast_parse_int(const char *s, int *result, int max_digits) {
    const char *begin = s;
    const char *digits;
    int         val = 0;
    int         i   = 0;
    int         neg = 0;

    /* Leading whitespace is accepted like in sscanf("%d"), it does not count as digits */
    while (is_blank_char(*s))
        s++;

    if (*s == '-' || *s == '+') {
        neg = *s == '-';
        s++;
        i++;
    }

    /* Set unlimited digits if max_digits is 0 */
    if (max_digits == 0)
        max_digits = 10; /* int can hold at most 10 digits safely */

    digits = s;
    while (i < max_digits && *s >= '0' && *s <= '9') {
        val = val * 10 + (*s - '0');
        s++;
        i++;
    }

    /* A sign alone is not a number */
    if (s == digits)
        return 0;

    *result = neg ? -val : val;
    return (int)(s - begin);
}

int get_rect_vals(char *s, int *w, int *h, int *x, int *y) {
    int consumed;

    *w = *h = *x = *y = 0;

    /* Every value requires the previous one, like sscanf("%5dx%5d%5d%5d") */
    if (!(consumed = fast_parse_int(s, w, 5)))
        return 0;
    s += consumed;

    if (*s != 'x')
        return 1;
    s++;
    if (!(consumed = fast_parse_int(s, h, 5)))
        return 1;
    s += consumed;

    if (!(consumed = fast_parse_int(s, x, 5)))
        return 2;
    s += consumed;

    return fast_parse_int(s, y, 5) ? 4 : 3;
}

int get_circle_vals(char *s, int *d, int *a) {
    int consumed;

    *d = *a = 0;

    if (!(consumed = fast_parse_int(s, d, 5)))
        return 0;

    /* Optional angle */
    return fast_parse_int(s + consumed, a, 5) ? 2 : 1;
}

int get_pos_vals(char *s, int *x, int *y) {
    const char *p = s;

    *x = *y = 0;

    if (s[0] == '_') {
        if (!strncmp(s, "_LOCK_X", 7)) {
            *x = LOCK_X;
        } else if (!strncmp(s, "_UNLOCK_X", 9)) {
            *x = UNLOCK_X;
        } else if (!strncmp(s, "_LEFT", 5)) {
            *x = LEFT;
        } else if (!strncmp(s, "_RIGHT", 6)) {
            *x = RIGHT;
        } else if (!strncmp(s, "_CENTER", 7)) {
            *x = CENTER;
        } else if (!strncmp(s, "_BOTTOM", 7)) {
            *x = BOTTOM;
        } else if (!strncmp(s, "_TOP", 4)) {
            *x = TOP;
        }

        return 5;
    }

    p += fast_parse_int(p, x, 10);
    if (*p != ';') {
        if (!*p)
            return 1;
        /* Rare: something other than a number before the semicolon, like "5 ;3" */
        p = strchr(p, ';');
        if (!p)
            return 1;
    }
    if (!p[1])
        return 1; /* Empty after semicolon */

    fast_parse_int(p + 1, y, 10);
    return p == s ? 2 : 3;
}

int get_sens_area(char *s, int *b, char *cmd) {
    int consumed;

    memset(cmd, 0, MAX_CLICKABLE_CMD_LEN);

    /* Parse button number */
    consumed = fast_parse_int(s, b, 5);
    if (consumed == 0) {
        *b = 1; /* Default button */
    } else {
        s += consumed;
    }

    /* Find comma and copy command */
    char *comma = strchr(s, ',');
    if (comma != NULL)
        strncpy(cmd, comma + 1, MAX_CLICKABLE_CMD_LEN - 1); /* Leave room for null terminator */

    return 0;
}

int get_block_align_vals(char *s, int *a, int *w) {
    char buf[32];
    int  consumed;

    *w = -1;
    *a = -1;

    /* Parse width */
    consumed = fast_parse_int(s, w, 10);
    if (consumed == 0)
        return 0;
    s += consumed;

    /* Check for comma */
    if (*s != ',')
        return 1;
    s++;
    while (is_blank_char(*s))
        s++;

    /* Copy alignment string */
    int i = 0;
    while (*s && i < 31 && *s != ')' && *s != ' ') {
        buf[i++] = *s++;
    }
    buf[i] = '\0';
    if (i == 0)
        return 1;

    /* Check alignment */
    if (!strcmp(buf, "_LEFT"))
        *a = ALIGNLEFT;
    else if (!strcmp(buf, "_RIGHT"))
        *a = ALIGNRIGHT;
    else if (!strcmp(buf, "_CENTER"))
        *a = ALIGNCENTER;
    else
        *a = -1;

    return 2;
}

static int parse_positive_width(const char *begin, const char *end, unsigned int *result) {
    unsigned long value = 0;
    const char   *cursor;

    if (begin == end)
        return 0;
    for (cursor = begin; cursor < end; cursor++)
        if (!isdigit((unsigned char)*cursor))
            return -1;

    errno = 0;
    for (cursor = begin; cursor < end; cursor++) {
        unsigned int digit = (unsigned int)(*cursor - '0');

        if (value > (UINT_MAX - digit) / 10) {
            errno = ERANGE;
            break;
        }
        value = value * 10 + digit;
    }
    if (errno == ERANGE || value == 0)
        return 0;
    *result = (unsigned int)value;
    return 1;
}

int get_decor_vals(const char *s, unsigned int *thickness, char *color, size_t color_capacity) {
    const char  *begin;
    const char  *comma;
    const char  *end;
    const char  *color_begin;
    const char  *color_end;
    size_t       color_length;
    unsigned int parsed_thickness = 0;
    int          width_status;

    if (!thickness || !color || color_capacity == 0)
        return 0;
    *thickness = 0;
    color[0]   = '\0';
    if (!s)
        return 0;

    begin = s;
    end   = s + strlen(s);
    if (begin == end)
        return 1;
    for (const char *cursor = begin; cursor < end; cursor++)
        if (isspace((unsigned char)*cursor))
            return 0;

    comma = memchr(begin, ',', (size_t)(end - begin));
    if (comma) {
        if (memchr(comma + 1, ',', (size_t)(end - comma - 1)))
            return 0;
        color_begin = comma + 1;
        color_end   = end;
        end         = comma;
        if (begin == end || color_begin == color_end || parse_positive_width(begin, end, &parsed_thickness) != 1)
            return 0;
    } else {
        width_status = parse_positive_width(begin, end, &parsed_thickness);
        if (width_status == 1) {
            *thickness = parsed_thickness;
            return 1;
        }
        if (width_status == 0)
            return 0;
        if (*begin == '+' || *begin == '-')
            return 0;
        color_begin = begin;
        color_end   = end;
    }

    color_length = (size_t)(color_end - color_begin);
    if (color_length >= color_capacity)
        return 0;
    memcpy(color, color_begin, color_length);
    color[color_length] = '\0';
    *thickness          = parsed_thickness;
    return 1;
}

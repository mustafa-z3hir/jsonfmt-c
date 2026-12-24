#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_indent(int level, int spaces) {
    for (int i = 0; i < level * spaces; ++i) {
        putchar(' ');
    }
}

static int format_json(FILE *in, bool minify, int indent_spaces) {
    int ch;
    int depth = 0;
    bool in_string = false;
    bool escaped = false;

    while ((ch = fgetc(in)) != EOF) {
        if (in_string) {
            putchar(ch);
            if (escaped) {
                escaped = false;
            } else if (ch == '\\') {
                escaped = true;
            } else if (ch == '"') {
                in_string = false;
            }
            continue;
        }

        if (isspace((unsigned char)ch)) {
            continue;
        }

        switch (ch) {
            case '"':
                in_string = true;
                putchar(ch);
                break;
            case '{':
            case '[':
                putchar(ch);
                depth++;
                if (!minify) {
                    putchar('\n');
                    print_indent(depth, indent_spaces);
                }
                break;
            case '}':
            case ']':
                if (depth == 0) {
                    fprintf(stderr, "\nError: unmatched closing bracket '%c'\n", ch);
                    return 1;
                }
                depth--;
                if (!minify) {
                    putchar('\n');
                    print_indent(depth, indent_spaces);
                }
                putchar(ch);
                break;
            case ',':
                putchar(ch);
                if (!minify) {
                    putchar('\n');
                    print_indent(depth, indent_spaces);
                }
                break;
            case ':':
                putchar(ch);
                if (!minify) {
                    putchar(' ');
                }
                break;
            default:
                putchar(ch);
                break;
        }
    }

    if (in_string || depth != 0) {
        fprintf(stderr, "\nError: malformed JSON (unclosed string or bracket)\n");
        return 1;
    }

    putchar('\n');
    return 0;
}

int main(int argc, char *argv[]) {
    bool minify = false;
    int indent = 2;
    const char *filepath = NULL;

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "-m") == 0 || strcmp(argv[i], "--minify") == 0) {
            minify = true;
        } else if (strcmp(argv[i], "-i") == 0 && i + 1 < argc) {
            indent = atoi(argv[++i]);
            if (indent < 1 || indent > 8) indent = 2;
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            printf("jsonfmt-c — Fast zero-dependency C11 JSON pretty-printer & minifier\n");
            printf("Usage: jsonfmt [-m|--minify] [-i SPACES] [file.json]\n");
            return 0;
        } else {
            filepath = argv[i];
        }
    }

    FILE *in = stdin;
    if (filepath != NULL) {
        in = fopen(filepath, "rb");
        if (!in) {
            fprintf(stderr, "Error: cannot open '%s'\n", filepath);
            return 1;
        }
    }

    int rc = format_json(in, minify, indent);
    if (filepath != NULL) {
        fclose(in);
    }
    return rc;
}

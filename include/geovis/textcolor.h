#ifndef TEXCOLOR_H
#define TEXCOLOR_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>

#define TXT_RESET	0
#define TXT_BRIGHT 	1
#define TXT_DIM		2
#define TXT_UNDERLINE 	3
#define TXT_BLINK	4
#define TXT_REVERSE	7
#define TXT_HIDDEN	8

#define TXT_BLACK 	0
#define TXT_RED		1
#define TXT_GREEN	2
#define TXT_YELLOW	3
#define TXT_BLUE	4
#define TXT_MAGENTA	5
#define TXT_CYAN	6
#define	TXT_WHITE	7

#define S_RESET_TEXT	"[0m"

#define S_RED		"[1;31m"
#define S_GREEN		"[1;32m"
#define S_YELLOW	"[1;33m"
#define S_BLUE		"[1;34m"
#define S_MAGENTA	"[1;35m"
#define S_CYAN		"[1;36m"
#define S_WHITE		"[1;37m"

void textcolor(int attr, int fg, int bg);

#ifdef __cplusplus
}
#endif

#endif


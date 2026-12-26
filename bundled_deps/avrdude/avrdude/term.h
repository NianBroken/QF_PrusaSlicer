
/* $Id$ */

#ifndef term_h
#define term_h

#include "libavrdude.h"

#ifdef __cplusplus
extern "C" {
#endif

int terminal_mode(PROGRAMMER * pgm, struct avrpart * p);
char * terminal_get_input(const char *prompt);

#ifdef __cplusplus
}
#endif

#endif

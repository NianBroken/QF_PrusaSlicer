/*
 * avrdude - A Downloader/Uploader for AVR device programmers

 * avrdude support for The Bus Pirate - universal serial interface
 */

/* $Id$ */

#ifndef buspirate_h
#define buspirate_h

extern const char buspirate_desc[];
extern const char buspirate_bb_desc[];
void buspirate_initpgm (struct programmer_t *pgm);
void buspirate_bb_initpgm (struct programmer_t *pgm);

#endif

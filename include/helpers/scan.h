/*
 * scan.h
 *
 * Copyright (C) 2026 Rishav Das (r1shavd)
 *
 * This contains defs for "STDIN" related operations
 * which are defined under "stdio.h" header.
 * Under testing phase.
 *
 * Licensed under GPL License
*/

#ifndef SCAN_HELPERS_H

#define SCAN_HELPERS_H 1

int sscan(const char* str, const char* format, ...);
int scan(const char* format, ...);

#endif    /* SCAN_HELPERS_H */

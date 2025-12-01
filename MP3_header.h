#ifndef MP3_HEADER_H
#define MP3_HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void view_mp3(char *song);
void edit_mp3(char *tag, char *filename, char *content);
void help_mp3(void);
int convert(int size);

void no_argument(void);
void no_file_name(void);
void only_two_arg(void);

#endif

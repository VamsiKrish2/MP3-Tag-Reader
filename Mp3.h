#ifndef MP3_H
#define MP3_H

#include "TagInfo.h"

int read_size(unsigned char size_bytes[4]);
int validate_mp3(const char *filename);
void view_tags(const char *filename);
void edit_tags(const char *filename, const char *tag, const char *new_value);

#endif
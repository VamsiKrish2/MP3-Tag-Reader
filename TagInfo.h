#ifndef TAGINFO_H
#define TAGINFO_H
 
typedef struct{
    char title[100];
    char artist[100];
    char album[100];
    char year[10];
    char comment[200];
    char genre[50];
} TagInfo;

#endif
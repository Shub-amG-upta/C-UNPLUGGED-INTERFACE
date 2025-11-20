#ifndef SONGS_H
#define SONGS_H

typedef struct song{
    char title[100];
    char artist[100];
    int duration;
    struct song* next;
    int id;
} song;

song* newsong(char*title,char*artist,int duration);
void printsong(song* son);
void printall();
void savesongtolibrary(song* song);
song* findbyid(song* head, int id);




#endif
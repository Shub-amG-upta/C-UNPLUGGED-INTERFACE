#ifndef ALBUM_H
#define ALBUM_H
#include "linklist.h"
#include "songs.h"

typedef struct album {
    char albumname[100];
    song* songs;          
    struct album* next;   
} album;

album* createalbum(char* albumname);
album* addalbumtolist(album* head, album* newAlbum);

void addsongtoalbum(album* album, song* newSong);
void removesongfromalbum(album* album, char* title);

void printalbum(album* album);
void printallalbum(album* head);

album* findalbum(album* head, char* name);

void saveallalbum(album* head);
album*loadallalbum();


#endif
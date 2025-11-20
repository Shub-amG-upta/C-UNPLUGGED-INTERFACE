#ifndef PLAYLIST_H
#define PLAYLIST_H
#include "linklist.h"
#include "songs.h"
#include "album.h"



void addsongtoplaylist(song**plauylist,song*songtobeadded);
void addalbumtoplaylist(song**playlistm,album*albumtobeadded);
void printplaylist(song*playlist);
// album*converttoalbum(song*playlist,album*head,char*albumname);

void currsong(song*playlist,song** curr);
void nextsong(song*playlist,song** curr);
void prevsong (song* playlist,song** curr);

#endif
#ifndef LINKLIST_H
#define LINKLIST_H
#include "songs.h"

song* addsonginlist(song* head, song* newsong);
void printallinlist(song* head);
song* findsonginlist(song* head, char* title);
song* deletesongfromlist(song* head, char* title);
void endthelist(song* head);
song*loadsongfromlibrary();
void deletesongfromlibrary(char*song);
song*showsong(song*library,char*title);
#endif




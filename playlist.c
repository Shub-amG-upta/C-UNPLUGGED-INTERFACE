#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "linklist.h"
#include "songs.h"
#include "album.h"


void addsongtoplaylist(song**playlist,song*songtobeadded){
song*buffer=newsong(songtobeadded->title,songtobeadded->artist,songtobeadded->duration);
buffer->id=songtobeadded->id;
*playlist=addsonginlist(*playlist,buffer);
}

void addalbumtoplaylist(song**playlist,album*albumtobeadded){
song*temp=albumtobeadded->songs;
while(temp!=NULL){
song*buffer=newsong(temp->title, temp->artist, temp->duration);
buffer->id=temp->id;
*playlist=addsonginlist(*playlist,buffer);
temp = temp->next;
}
}

void printplaylist(song*playlist){
printallinlist(playlist);
}

// album*converttoalbum(song*playlist,album*head,char*albumname){
// if (playlist==NULL){printf("NO SONGS IN PLAYLIST");return head;}
// album*newalbum=createalbum(albumname);
// song*temp=playlist;
// return newalbum;
// }

void currsong(song*playlist,song** curr){
if (*curr == NULL) {
printf("NO SONG IS CURRENTLY PLAYING\nGOING TO PLAY FROM START\n");
*curr=playlist;
printsong(*curr);
return;
}
printf("\n-------CURRENT SONG-------\n");
printsong(*curr);
}

void nextsong(song*playlist,song** curr){
if (*curr == NULL) {
printf("\nNO SONG IS CURRENTLY PLAYING\nGOING TO PLAY FROM START\n");
*curr=playlist;
printsong(*curr);
return;
}
if((*curr)->next==NULL){
printf("YOU ARE ON THE LAST SONG\nTHE PLAYLIST IS GOING TO REPEAT\n");
*curr=playlist;
printsong(*curr);
}
else{
*curr=(*curr)->next;
printsong(*curr);
}
}

void prevsong (song*playlist,song** curr){
if (*curr == NULL) {
printf("NO SONG IS CURRENTLY PLAYING\nGOING TO PLAY FROM START\n");
*curr=playlist;
printsong(*curr);
return;
}
if (*curr == playlist) {
printf("YOU ARE ON THE FIRST SONG\nGOING TO PLAY LAST SONG\n");
song*temp=playlist;
while(temp->next!=NULL){
temp=(temp)->next;
}
*curr=temp;
printsong(*curr);
return;
}
song* temp = playlist;
while (temp!=NULL && temp->next != *curr) {
temp = temp->next;
}
*curr = temp;
printf("\nPREVIOUS SONG:\n");
printsong(*curr);
}
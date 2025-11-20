#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "linklist.h"
#include "songs.h"
#include "album.h"

album* createalbum(char* name) {
album* newalbum = (album*)malloc(sizeof(album));

strcpy(newalbum->albumname, name);

newalbum->songs = NULL;
newalbum->next = NULL;
return newalbum;
}

album* addalbumtolist(album*head,album*newAlbum) {
if (head==NULL) return newAlbum;

album* temp = head;
while (temp->next!=NULL){
temp = temp->next;
}

temp->next = newAlbum;
return head;
}


album* findalbum(album* head, char* name) {
album* temp = head;

while (temp != NULL) {
if (strcmp(temp->albumname, name) == 0) return temp;
temp = temp->next;
}

return NULL;
}



void addsongtoalbum(album* album, song* newsong) {
album->songs = addsonginlist(album->songs, newsong);
}
void removesongfromalbum(album* album, char* title) {
    album->songs = deletesongfromlist(album->songs, title);
}
void printalbum(album* album) {
    if (!album){printf("NO ALBUM FOUND"); return;}

    printf("\n--- ALBUM: %s ---\n", album->albumname);
    printallinlist(album->songs);

}
void printallalbum(album* head) {
    album* temp = head;

    while (temp!=NULL) {
        printalbum(temp);
        temp = temp->next;
    }
}

void saveallalbum(album* head) {

FILE* fp=fopen("album.txt", "w");
if (!fp){
printf("ERROR SAVING ALBUMS\n");
return;
}

album* temp = head;

while (temp != NULL) {
fprintf(fp,"#ALBUM\n");
fprintf(fp,"%s\n", temp->albumname);

song* s=temp->songs;
while (s!=NULL) {
fprintf(fp,"%d\n%s\n%s\n%d\n",s->id,s->title,s->artist,s->duration);
s=s->next;
}

fprintf(fp,"#END\n");
temp=temp->next;
}

fclose(fp);
}


album* loadallalbum() {
FILE* fp = fopen("album.txt", "r");
if (!fp){
printf("No albums found — starting fresh.\n");
return NULL;
}

album* head = NULL;
album* curr = NULL;
char buf[120];

while (fgets(buf, sizeof(buf), fp)) {
buf[strcspn(buf, "\n")] = '\0';

if (strcmp(buf,"#ALBUM") == 0) {
fgets(buf, sizeof(buf), fp);
buf[strcspn(buf, "\n")] = '\0';

album* newalbum = createalbum(buf);

head = addalbumtolist(head, newalbum);
curr = newalbum;
}

else if (strcmp(buf, "#END") == 0) {
curr = NULL;
}
else if (curr != NULL) {
int bufferid;
char title[100], artist[100];
int duration;

bufferid=atoi(buf);

fgets(buf, sizeof(buf), fp);
buf[strcspn(buf, "\n")] = '\0';
strcpy(title, buf);

fgets(buf, sizeof(buf), fp);
buf[strcspn(buf, "\n")] = '\0';
strcpy(artist, buf);

fgets(buf, sizeof(buf), fp);
duration = atoi(buf);

song* s = newsong(title, artist, duration);
s->id=bufferid;
addsongtoalbum(curr, s);
}
}

fclose(fp);
return head;
}




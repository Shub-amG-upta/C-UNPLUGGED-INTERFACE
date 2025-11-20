#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "songs.h"

int firstid=0;

song* newsong(char*title,char*artist,int duration){
song* newson = (song*)malloc(sizeof(song));

strcpy(newson->title,title);
strcpy(newson->artist,artist);
newson->duration=duration;
newson->next=NULL;

//savesong and load for id
return newson;
}

void savesongtolibrary(song* song) {
song->id=firstid+1;
FILE* fp = fopen("library.txt", "a");
if (fp==NULL) { printf("ERROR SAVING SONG\n"); return; }

extern int firstid;
song->id=firstid++;

fprintf(fp, "%d\n%s\n%s\n%d\n",song->id, song->title, song->artist, song->duration);
fclose(fp);
}

void printsong(song* song){
    if(!song) {printf("SONG NOT FOUND");return;}
    int min= song->duration/60;
    int sec=song->duration%60;
    printf("(id:%d) %s by %s    (%d;%02d)\n",song->id,song->title,song->artist,min,sec);
}

void printall(){
    FILE* fp=fopen("library.txt","r");
    if(fp==NULL) {printf("NO SONGS FOUND\n");return;}
    printf("songs list\n");
    printf("--------------------\n");
    int bufferid;
    char buffertitle[100];
    char bufferartist[100];
    int bufferduration;

while(1){
if(fscanf(fp, "%d", &bufferid)!=1) break;
fgetc(fp);

if (fgets(buffertitle, sizeof(buffertitle), fp) == NULL) break;
if (fgets(bufferartist, sizeof(bufferartist), fp) == NULL) break;

if (fscanf(fp,"%d",&bufferduration) !=1 )  break;
fgetc(fp);

buffertitle[strcspn(buffertitle, "\n")] = '\0';
bufferartist[strcspn(bufferartist, "\n")] = '\0';
printf("[%d]Title: %s\n",bufferid, buffertitle);
printf("Artist: %s\n", bufferartist);
printf("Duration: %d sec\n\n", bufferduration);
}
fclose(fp);
}

song* findbyid(song* head, int id) {
while(head!= NULL) {
if(head->id == id) return head;
head = head->next;
}
printf("SONG WITH ID %d NOT FOUND\n", id);
return NULL;
}




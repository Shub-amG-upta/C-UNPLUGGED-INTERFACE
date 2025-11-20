#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "linklist.h"
#include "songs.h"

song* addsonginlist (song* head,song*newsongtoadd){

if(head==NULL) return newsongtoadd;
song*temp=head;
while(temp->next!=NULL){
temp=temp->next;
}
temp->next=newsongtoadd;
return head;
}

void printallinlist (song*head){
if(head==NULL){printf("NO SONGS IN LIST\nADD SONGS\n");return;}

printf("----------SONGS IN LIST-------------\n");
song* temp=head;
while(temp!=NULL){printsong(temp);
    temp=temp->next;
}
printf("------------------------------------\n");
}

song*findsonginlist(song*head,char*title){
    song*temp=head;
// int k=1;
while(temp!=NULL){
    if(strcasecmp(title,temp->title)==0) return temp;
    temp=temp->next;
}
printf("COUND NOT FOUND SONG IN LIST\n");
return NULL;
}

song* deletesongfromlist(song*head,char* title) {
if(head==NULL){
printf("NO SONGS IN LIST\n");
return NULL;
}

song* temp = head;
song* prev = NULL;

while(temp!=NULL &&strcasecmp(temp->title,title)!=0){ prev=temp; temp=temp->next; }
if(temp==NULL){ printf("%s NOT FOUND IN LIST\n", title); return head; }
if(prev==NULL){ head=head->next;free(temp); }
else{
prev->next=temp->next;
}

free(temp);

printf("SONG '%s' REMOVED FROM LIST\n", title);
return head;
}


void endthelist(song*head){
    while(head!=NULL){
        song*temp=head;
        head=head->next;
        free(temp);
    }
}

song* loadsongfromlibrary() {
song*head = NULL;
song*temp = NULL;

FILE*fp=fopen("library.txt","r");
if(fp==NULL){
printf("No library file found -- STARTING WITH A NEW FILE\n");
return NULL;
}
int bufferid;
char buffertitle[100];
char bufferartist[100];
int bufferduration;

int maxid=0;

while(1){

if(fscanf(fp,"%d\n",&bufferid)!=1) break;
if(fgets(buffertitle,sizeof(buffertitle),fp)==NULL) break;
if(fgets(bufferartist,sizeof(bufferartist), fp)== NULL) break;

if (fscanf(fp, "%d", &bufferduration) != 1) break;
int c;
while ((c =fgetc(fp))=='\r'||c ==' ') {}
if (c !='\n'&&c !=EOF)ungetc(c, fp);

buffertitle[strcspn(buffertitle, "\n")] = '\0';
bufferartist[strcspn(bufferartist, "\n")] = '\0';

song* s = newsong(buffertitle, bufferartist, bufferduration);

s->id=bufferid;
if(bufferid> maxid)maxid=bufferid;

if(head==NULL){
head=s;
temp=s;
}
else{
temp->next = s;
temp = s;
}

}
fclose(fp);
extern int firstid;
firstid=maxid +1;
return head;
}

void deletesongfromlibrary(char* song) {

FILE* fp = fopen("library.txt", "r");
FILE* fpnew = fopen("new.txt", "w");

if (fp == NULL) {
printf("UNABLE TO OPEN FILE OR NO SONGS IN FILE");
return;
}

char buffertitle[100];
char bufferartist[100];
int bufferduration;
int bufferid;
char bufferline[100];

while(1){

if(fscanf(fp,"%d",&bufferid)!= 1) break;
fgetc(fp);
if (fgets(buffertitle, sizeof(buffertitle), fp)==NULL) break;
if (fgets(bufferartist, sizeof(bufferartist), fp) == NULL) break;
if (fgets(bufferline, sizeof(bufferline), fp)==NULL) break;

buffertitle[strcspn(buffertitle, "\n")] = '\0';
bufferartist[strcspn(bufferartist, "\n")] = '\0';

bufferduration = atoi(bufferline);

if (strcasecmp(buffertitle,song) != 0) {
fprintf(fpnew, "%d\n%s\n%s\n%d\n",bufferid,buffertitle,bufferartist, bufferduration);
}
}
fclose(fp);
fclose(fpnew);
remove("library.txt");
rename("new.txt", "library.txt");
printf("%s was deleted successfully\n", song);
}

song*showsong(song*library,char*title) {
song*s=findsonginlist(library, title);
if(s!=NULL){
printf("\nSONG FOUND:\n");
printsong(s);
} 
return s;
}


















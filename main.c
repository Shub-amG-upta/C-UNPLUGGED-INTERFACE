#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"
#define YELLOW  "\033[33m"
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define MAGENTA "\033[35m"
#include "logger.h"
#include "songs.h"
#include "linklist.h"
#include "album.h"
#include "playlist.h"

void showBanner() {
    printf("\n");
        printf("\n");
            printf("\n");
printf(CYAN
" ██████╗  ██████╗   ██████╗   ██████╗  ██╗   ██╗ ███████╗\n"
"██╔════╝  ██╔══██╗ ██╔═══██╗ ██╔═══██╗ ██║   ██║ ██╔════╝\n"
"██║  ███╗ ██████╔╝ ██║   ██║ ██║   ██║ ██║   ██║ █████╗  \n"
"██║   ██║ ██╔══██╗ ██║   ██║ ██║   ██║ ╚██╗ ██╔╝ ██╔══╝  \n"
"╚██████╔╝ ██║  ██║ ╚██████╔╝ ╚██████╔╝  ╚████╔╝  ███████╗\n"
" ╚═════╝  ╚═╝  ╚═╝  ╚═════╝   ╚═════╝    ╚═══╝   ╚══════╝\n\n"
RESET
);

printf(YELLOW "                 --- by Gupta ---\n" RESET);

printf(MAGENTA "       Your Music • Your Mood • Your Groove\n\n" RESET);

fflush(stdout);

}

void lowercase(char *s){
for(int i=0;s[i];i++) s[i]=tolower(s[i]);
}

int readint() {
char buffer[100];
if (!fgets(buffer,sizeof(buffer),stdin)) return -1;
return atoi(buffer);
}

void readline(char *buffer, int size) {
if(fgets(buffer,size,stdin)) buffer[strcspn(buffer, "\n")] = 0;
else buffer[0] = 0;
}

int confirm(char *pop) {
char io[10];
printf("%s (y/n): ",pop);
fgets(io,sizeof(io), stdin);
if(io[0]=='n'||io[0]=='N') return 1;
else return 0;
return 0;
}


int main() {

    setvbuf(stdout, NULL, _IONBF, 0);
    showBanner();

    song* library = loadsongfromlibrary();
    album* albums = loadallalbum();
    song* playlist = NULL;
    song* curr = NULL;

    int choice = -1;
    char buffer[150];

    while (1) {

printf(
CYAN
"\n======= MAIN MENU =======\n"
"1.  view library\n"
"2.  add song to library\n"
"3.  delete song from library\n"
"4.  view song from library\n\n"
"5.  create album\n"
"6.  add song to a album\n"
"7.  view all albums\n"
"8.  view a single album\n\n"
"9.  show playlist\n"
"10. add album to playlist\n"
"11. add song to playlist\n"
"12. play current song\n"
"13. play next song\n"
"14. play previous song\n\n"
"15. EXIT\n\n"
"16. show banner\n"
"17. view log file\n"

"==========================\n"
"Enter choice:\n"
RESET
);

        choice = readint();

    
        if (choice== 1) {
            logger("USER SELECTED: VIEW LIBRARY");
            printall();
            printf("\nPRESS ENTER TO RETURN TO MENU...");
            fgets(buffer, sizeof(buffer), stdin);
        }

       
        else if (choice==2) {
            logger("USER SELECTED: ADD SONG TO LIBRARY");
            char title[100], artist[100];
            int duration;

            printf("ENTER SONG TITLE: ");
            readline(title, sizeof(title));
            lowercase(title);

            printf("ENTER ARTIST NAME: ");
            readline(artist, sizeof(artist));
            lowercase(artist);

            printf("ENTER DURATION (in seconds): ");
            duration = readint();

            song* s = newsong(title, artist, duration);
            savesongtolibrary(s);
            library = addsonginlist(library, s);

            printf("SONG ADDED...\n");
            printf("\nPRESS ENTER TO RETURN TO MENU...");
            fgets(buffer, sizeof(buffer), stdin);
        }

             else if (choice== 5) {
               logger("USER SELECTED: CREATE ALBUM");
            char name[100];

            printf("ENTER ALBUM NAME: ");
            readline(name, sizeof(name));
            lowercase(name);

            album* a = createalbum(name);
            albums = addalbumtolist(albums, a);
            printf("ALBUM CREATED..\n");
            printf("\nPRESS ENTER TO RETURN TO MENU...");
            fgets(buffer, sizeof(buffer), stdin);
        }

     
        else if (choice ==7) {
            logger("USER SELECTED: VIEW ALL ALBUM");
            printallalbum(albums);
            printf("\nPRESS ENTER TO RETURN TO MENU...");
            fgets(buffer, sizeof(buffer), stdin);
        }

      
        else if (choice== 6) {
            logger("USER SELECTED: ADD SONG TO ALBUM");
            char albumname[100], songtitle[100];

            printf("ENTER ALBUM NAME: ");
            readline(albumname, sizeof(albumname));
            lowercase(albumname);

            album* a = findalbum(albums, albumname);
            if (!a) {
                printf("ALBUM NOT FOUND:\n");
                continue;
                printf("\nPRESS ENTER TO RETURN TO MENU...");
            fgets(buffer, sizeof(buffer), stdin);
            }

char idtitleinput[100];
            printf("ENTER SONG TITLE (OR ID) TO ADD: ");
            readline(idtitleinput, sizeof(idtitleinput));
            lowercase(songtitle);
    song*s=NULL;
if(isdigit(idtitleinput[0])){s=findbyid(library,atoi(idtitleinput));}
else {s = findsonginlist(library,idtitleinput);}

if (!s) {
                printf("SONG NOT FOUND...\n");
                continue;
                printf("\nPRESS ENTER TO RETURN TO MENU...");
            fgets(buffer, sizeof(buffer), stdin);
            }
            song*buffer=newsong(s->title, s->artist, s->duration);
            buffer->id = s->id;
            addsongtoalbum(a,buffer);
            printf("SONG ADDED TO ALBUM...\n");
        }

      
        else if (choice==10) {
            logger("USER SELECTED: ADD ALBUM TO PLAYLIST");
            char albumname[100];
            printf("ENTER ALBUM NAME: ");
            readline(albumname, sizeof(albumname));
            lowercase(albumname);

            album* a = findalbum(albums, albumname);
            if (!a) {
                printf("ALBUM NOT FOUND ..\n");
                continue;
            printf("\nPRESS ENTER TO RETURN TO MENU...");
            fgets(buffer, sizeof(buffer), stdin);
            }

            addalbumtoplaylist(&playlist, a);
            printf("ALBUM ADDED TO PLAYLIST..\n");
            printf("\nPRESS ENTER TO RETURN TO MENU...");
            fgets(buffer, sizeof(buffer), stdin);
        }

        
        else if (choice ==11) {
            logger("USER SELECTED: ADD SONG TO PLAYLIST");
            char title[100];
            printf("ENTER SONG TITLE(OR ID): ");
            readline(title, sizeof(title));
            lowercase(title);
            song*s=NULL;
if(isdigit(title[0])) s=findbyid(library,atoi(title));
       else     s = findsonginlist(library, title);
            if (!s) {printf("SONG NOT FOUND...\n");
               
                printf("\nPRESS ENTER TO RETURN TO MENU...");
            fgets(buffer, sizeof(buffer), stdin);
             continue;}

            addsongtoplaylist(&playlist, s);
            printf("SONG ADDED TO THE PLAYLIST...\n");
            printf("\nPRESS ENTER TO RETURN TO MENU...");
            fgets(buffer, sizeof(buffer), stdin);
            continue;
        }

        
        else if (choice==9) {
            logger("USER SELECTED: VIEW PLAYLIST");
            printplaylist(playlist);
            printf("\nPRESS ENTER TO RETURN TO MENU...");
            fgets(buffer, sizeof(buffer), stdin);
        }

  
        else if (choice==12) {
            logger("USER SELECTED: PLAY CURR SONG IN PLAYLIST");
            currsong(playlist, &curr);
            printf("\nPRESS ENTER TO RETURN TO MENU...");
            fgets(buffer, sizeof(buffer), stdin);
        }

   
        else if (choice== 13) {
            logger("USER SELECTED: PLAY NEXT SONG IN PLAYLIST");
            nextsong(playlist, &curr);
            printf("\nPRESS ENTER TO RETURN TO MENU...");
            fgets(buffer, sizeof(buffer), stdin);
        }


        else if (choice==14) {
            logger("USER SELECTED: PLAY PREV SONG IN PLAYLIST");
            prevsong(playlist, &curr);
            printf("\nPRESS ENTER TO RETURN TO MENU...");
            fgets(buffer, sizeof(buffer), stdin);
        }

       
        else if (choice== 15) {
            printf("SAVING ALBUMS...\n");
            saveallalbum(albums);
            if (remove("logger.txt") == 0) printf("logger file deleted successfully.\n");
else perror("Error deleting file");
printf("CLEANING UP MEMORY...\n");
endthelist(library);    
endthelist(playlist);   
album*a=albums;
while(a!=NULL){
album*next=a->next;

if(a->songs!= NULL) endthelist(a->songs);
free(a);
a=next;
}
printf("EXITING PROGRAM...\n");
break;
}

        else if(choice==16){
            logger("USER SELECTED: SHOW BANNER");
            showBanner();
            printf("\nPRESS ENTER TO RETURN TO MENU...");
            fgets(buffer, sizeof(buffer), stdin);
        }

else if (choice==8) {
logger("USER SELECTED: VIEW A SINGLE ALBUM");
char name[100];
printf("ENTER ALBUM NAME: ");
readline(name, sizeof(name));
lowercase(name);

album *a = findalbum(albums, name);

if (a==NULL)  printf("ALBUM NOT FOUND.\n");
else printalbum(a);

printf("\nPRESS ENTER TO RETURN TO MENU...");
fgets(buffer, sizeof(buffer), stdin);
}

else if(choice==17){
FILE*fp=fopen("logger.txt","r");
if(fp==NULL) printf("NO LOG FILE FOUND...\n");
else{
char line[300];

printf("\n===== LOG FILE =====\n");
while (fgets(line, sizeof(line), fp)) printf("%s", line);

fclose(fp);
printf("\n=====================\n");
}

printf("\nPRESS ENTER TO RETURN TO MENU...");
fgets(buffer, sizeof(buffer), stdin); 
}

else if(choice==3){
logger("USER SELECTED: DELETE SONG FROM LIBRARY");
char songnameff[100];
printf("ENTER SONG TITLE TO DELETE: ");

readline(songnameff, sizeof(songnameff));
lowercase(songnameff);
song*s=NULL;
if(isdigit(songnameff[0])) s=findbyid(library,atoi(songnameff));
else     s = findsonginlist(library, songnameff);
showsong(library,songnameff);
if(!s){
printf("SONG NOT FOUND IN LIBRARY.\n");
printf("\nPRESS ENTER TO RETURN TO MENU...");
fgets(buffer, sizeof(buffer), stdin);
continue; 
}

if (confirm("ARE YOU SURE YOU WANT TO DELETE THIS SONG?")!=0) {
printf("COMMAND CANCELLED, SONG WAS NOT DELETED.\n");
printf("\nPRESS ENTER TO RETURN TO MENU...");
fgets(buffer, sizeof(buffer), stdin);
continue;
}

library=deletesongfromlist(library,songnameff);
deletesongfromlibrary(songnameff);

printf("PRESS ENTER TO RETURN TO MENU...");
fgets(buffer, sizeof(buffer), stdin);
}

else if(choice==4){
logger("USER SELECTED: VIEW SONG FROM LIBRARY");
char songnameff[100];
printf("ENTER SONG TITLE(OR ID) TO VIEW: ");
readline(songnameff, sizeof(songnameff));
lowercase(songnameff);
song*s=NULL;
if(isdigit(songnameff[0])) s=findbyid(library,atoi(songnameff));
else s = findsonginlist(library, songnameff);
printsong(s);
printf("\nPRESS ENTER TO RETURN TO MENU...");
fgets(buffer, sizeof(buffer), stdin);
}

else {
printf("INVALID CHOICE...\n");
printf("\nPRESS ENTER TO RETURN TO MENU...");
fgets(buffer, sizeof(buffer), stdin);
}

}



    return 0;
}
//df
#include <stdio.h>
#include <time.h>
#include <string.h>
#include"logger.h"

void logger(char *p) {
FILE*fp=fopen("logger.txt", "a");
if(fp==NULL) return;

time_t now = time(NULL);
struct tm *t = localtime(&now);

char timestamp[100];
strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", t);
fprintf(fp, "[%s] %s\n", timestamp, p);
fclose(fp);
}

#ifndef MP3_H
#define MP3_H
typedef struct{
    char tag[5];
    char size[4];
    char flag[10];
    char tagcontent[100];
}MP;
void view(MP* tagreader,const char[]);
int edit(MP*tagreader,const char[],char*,char*);

#endif
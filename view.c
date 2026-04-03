#include<stdio.h>
#include<string.h>
#include "mp3.h"
unsigned int be_to_int(unsigned char b[4])  // endianness conversion function
{
    return ((unsigned int)b[0] << 24) |
           ((unsigned int)b[1] << 16) |
           ((unsigned int)b[2] << 8 ) |
           ((unsigned int)b[3]);
}
const char* tag_name(const char *fileid)
{
    if(strcmp(fileid,"TIT2")==0) return "Title";
    if(strcmp(fileid,"TPE1")==0) return "Artist";
    if(strcmp(fileid,"TALB")==0) return "Album";
    if(strcmp(fileid,"TYER")==0) return "Year";
    if(strcmp(fileid,"TCON")==0) return "Genre";
    if(strcmp(fileid,"COMM")==0) return "Comment";

    return fileid;   // fallback (unknown tag)
}


void view(MP* tagreader,const char *filename)
{
   FILE *fp;
   fp=fopen(filename,"r");  // opening mp3 file
    if(fp==NULL)
   {
     fprintf(stderr,"file not found\n");
     return;
   }
   fseek(fp,10,SEEK_SET);   // skipping header which of 100 bytes
 //for(int i=0;i<20;i++)  
  printf("-----------------------------------------------\n");
  printf("           MP3 Tag Reader and Editor           \n");
  printf("-----------------------------------------------\n");
 while(1)          // Reading mpe tag,size,flag and file content
    {
        unsigned int sizet;

        fread(tagreader->tag,1,4,fp);
        tagreader->tag[4]='\0';

        if(tagreader->tag[0]==0)
            break;

        fread(tagreader->size,1,4,fp);
        sizet = be_to_int(tagreader->size);

        fseek(fp,2,SEEK_CUR);      // flags

        if(strcmp(tagreader->tag,"TIT2") &&
   strcmp(tagreader->tag,"TPE1") &&
   strcmp(tagreader->tag,"TALB") &&
   strcmp(tagreader->tag,"TYER") &&
   strcmp(tagreader->tag,"TDRC") &&
   strcmp(tagreader->tag,"TCON") &&
   strcmp(tagreader->tag,"COMM") )

{
    fseek(fp,sizet,SEEK_CUR);
    continue;
}


       
       fread(tagreader->flag,1,1,fp);   // encoding byte

        // READ ACTUAL TAG CONTENT INTO STRUCT
        fread(tagreader->tagcontent,1,sizet-1,fp);
        tagreader->tagcontent[sizet-1]='\0';
       
       printf("\033[34m%s : %s\n\033[0m", tag_name(tagreader->tag), tagreader->tagcontent);// printing tags and tagcontent

       
    }
  printf("-----------------------------------------------\n");
    fclose(fp);
}
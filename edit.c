#include<stdio.h>
#include<string.h>
#include "mp3.h"
int endiancon(int num)     // endianness conversion function
{
    unsigned char *p = (unsigned char*)&num;
    unsigned char temp;

    temp = p[0];
    p[0] = p[3];
    p[3] = temp;

    temp = p[1];
    p[1] = p[2];
    p[2] = temp;

    return num;
}
void copydetails(FILE*fp,FILE*fp1)
{
    char ch;
    while(fread(&ch,1,1,fp)>0)
    {
        fwrite(&ch,1,1,fp1);
    }
}

int edit(MP*tagreader,const char*filename,char* choice,char *newdata)
{
    FILE *fp,*fp1;
    if((fp=fopen(filename,"r"))==NULL)     //opening the sample.mp3 file in read mode
    {
        fprintf(stderr,"File not found\n");
        return 0;
    }   
    if((fp1=fopen("temp.mp3","w"))==NULL)   // opening the temp.mp3 file in read mode
    {
        fprintf(stderr,"File not found\n");
        return 0;
    }  
    unsigned char ch[10];
    
    int index=-1;
    unsigned int size_t,size_b;
     int newsize = strlen(newdata)+1;
     fread(ch,1,10,fp);
     fwrite(ch, 1, 10, fp1);           // Copy header into temp file

    char tag[6][5]={"TIT2","TPE1","TALB","TYER","TCON","COMM"};
    char types[6][3]={"-t","-a","-A","-y","-g","-c"};

    for(int i=0;i<6;i++)
    {
        if(strcmp(choice,types[i])==0)
        {
        index = i;
        break;
        }
    }
    if(index == -1)
    {                                           // printing invalid choice
        printf("Invalid choice\n");
        return 0;
    }
    while(1){
            if(fread(tagreader->tag,1,4,fp)!=4)// Readong 4 bytes of tag
             break;
             tagreader->tag[4]='\0';
        

             if(tagreader->tag[0]==0)
            break;
       
    if(strcmp(tagreader->tag,tag[index])==0)
    {
        fwrite(tagreader->tag,1,4,fp1);
        
        fread(tagreader->size,1,4,fp); // reading size of the tag
        size_t= endiancon(*(int *)tagreader->size);

        size_b = endiancon(newsize);

        fwrite(&size_b,1,4,fp1);

        fread(tagreader->flag,1,3,fp);
        fwrite(tagreader->flag,1,3,fp1);
         

        fwrite(newdata,1,newsize-1,fp1);
        fseek(fp,size_t-1,SEEK_CUR);
        copydetails(fp,fp1);
        break;
    }
    else{
         fwrite(tagreader->tag,1,4,fp1);
         fread(tagreader->size,1,4,fp); // reading size of the tag
         size_t= endiancon(*(int*)tagreader->size);
         size_b = endiancon(size_t);
         fwrite(&size_b,1,4,fp1); 
        
         fread(tagreader->flag,1,3,fp);
         fwrite(tagreader->flag,1,3,fp1);
          
          fread(tagreader->tagcontent,1,size_t-1,fp);
          tagreader->tagcontent[size_t-1]='\0';

        fwrite(tagreader->tagcontent,1,size_t-1,fp1);
    }
    }
    fclose(fp);
    fclose(fp1);

       remove(filename);
      rename("temp.mp3", filename);

    printf("Edit completed successfully!\n");

    return 1;
}
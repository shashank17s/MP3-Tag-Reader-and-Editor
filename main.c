#include<stdio.h>
#include<string.h>
#include "mp3.h"

int validation(char * filename)    // validating the filename
{
    int length = strlen(filename);

    if(strcmp(filename + length-4,".mp3")!=0)
    {
        printf("Invalid file input,try again!\n");
        return 0;
    }
    else
        return 1;
}

int main(int argc, char *argv[])
{
    MP tagreader;

    if((argc < 3) || (strcmp(argv[1],"-h")==0))  // printing help menu
    {
        printf("Usage:\n");
        printf ("options:\n\033[34m1.View : -v\n2.Edit : -e\n\033[0m");
        printf("\nEnter ./a.out -v filename.mp3 to View mp3 file\n");
        printf("Enter ./a.out -e ,<tag> \"newdata\" filename.mp3 to Edit mp3 file\n");
        printf("-----------------------------------------------------------");
        printf("\033[31m\n-t  Modifies a Title tag\n-T  Modifies a Track tag\n-a  Modifies a Artist tag\n-A  Modifies a Album tag\n-y  Modifies a Year tag\n-c  Modifies a Comment tag\n-g  Modifies a Genre tag\n-h  Displays this help info\n\033[0m");
        printf("-----------------------------------------------------------\n");
        return 0;
    }

    if(strcmp(argv[1],"-v")==0) // Executing view function using command line argumnet
    {
        char *filename = argv[2];

        if(validation(filename)==1)
        {
            view(&tagreader ,filename);
        }
    }

    else if(strcmp(argv[1],"-e")==0)   // Ececuting edit function using command line argument
    {
        if(argc < 5)
        {
            printf("Invalid arguments\n");
            return 0;
        }

        char *choice = argv[2];
        char *newdata = argv[3];
        char *filename = argv[4];

        if(validation(filename)==1)
        {
            edit(&tagreader,filename,choice,newdata);
        }
    }

    else
    {
        printf("invalid choice selction\n");
    }

    return 0;
}
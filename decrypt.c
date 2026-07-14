#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
void readFile(int, char[20]);
// size of file
long sizeFile(int fd)
{
    return lseek(fd, 0, SEEK_END);
}
int main()
{
    // select the file
    char fileName[20];
    printf("enter you pathe: ");
    scanf("%s", &fileName);
    int fd = open(fileName, O_RDWR);
    if (fd == -1)
    {
        perror("file not found");
        exit(0);
    }
    readFile(fd, fileName);
    return 0;
}
// read the file
void readFile(int fd, char fileName[20])
{
    long size = sizeFile(fd);
    lseek(fd, 0, SEEK_SET);
    char dataString[size];
    read(fd, dataString, size);
    dataString[size] = '\0';

    // Extraction the kye

    int key = atoi(dataString);

    char *dataPtr = dataString;
    char c;
    lseek(fd, 3, SEEK_SET);
    char string[size];

    read(fd, string, size);
close(fd);
    char *stringPtr = string;
    char dataDecrypt = 0;
    int fd_clean = open(fileName,O_WRONLY|O_TRUNC);
    FILE *fd_cleanPtr = fdopen(fd_clean, "w");
       
//  write new data
    while ((c = *stringPtr) != '\0')
    {
       
        dataDecrypt = ((c- ' ' - key + 95) % 95) + ' ';
        fprintf(fd_cleanPtr, "%c", dataDecrypt, size);
        printf("%c", dataDecrypt);
        stringPtr++;
    }
    dataDecrypt = 0;
    printf("\n");
    fclose(fd_cleanPtr);
    printf("The information was successfully decrypte\n")
}


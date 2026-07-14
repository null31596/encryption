#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
void read_file(int, char[20]);
void encryption(char[], char[20], long);
long size_of_file(int);
void write_key(char[],int);
// size of the file
long size_of_file(int fd)
{
    long sizeFile = 0;
    sizeFile = lseek(fd, 0, SEEK_END);
    return sizeFile;
}
// import the file
int main()
{
    char file_name[20];
    puts("enter file path");
    scanf("%s", &file_name);
    int fd = open(file_name, O_RDONLY);

    if (fd == -1)
    {
        perror("file not found");
        exit(0);
    }
    read_file(fd, file_name);
}
// read the file
void read_file(int fd, char file_name[20])
{
    long size_file = size_of_file(fd);
    lseek(fd, 0, SEEK_SET);
    char dataString[size_file + 1];
    read(fd, dataString, size_file);
    dataString[size_file] = '\0';
    close(fd);
    encryption(dataString, file_name, size_file);
}

// encryption function
void encryption(char dataString[], char file_name[20], long size_file)
{
    dataString[size_file];
    srand(time(NULL));
    int key = rand() % 100;
    FILE *fd_write = fopen(file_name, "w");
    char *dataPtr = dataString;
    char c;
    char char_encrypted;

    while ((c = *dataPtr) != '\0')
    {
        // write the convert 
        char_encrypted = ((c - ' ' + key) % 95) + ' ';
        fprintf(fd_write, "%c", char_encrypted, size_file);
        
        dataPtr++;
    }
    fclose(fd_write);
    write_key(file_name,key);
}
// write the key
void write_key(char file_name[],int kye)
{
    int fd = open(file_name, O_RDWR);
    long sizeFileEncrypted = size_of_file(fd);
    lseek(fd, 0, SEEK_SET);
    char dataStringEncrypted[sizeFileEncrypted+1];
    dataStringEncrypted[sizeFileEncrypted] ='\0';
   read(fd, dataStringEncrypted, sizeFileEncrypted);
   char finale_data[sizeFileEncrypted+1];
    snprintf(finale_data,sizeFileEncrypted+10,"%d:%s",kye,dataStringEncrypted);
   
    close(fd);
    int fd2 = open(file_name,O_WRONLY|O_TRUNC);
    write(fd2,finale_data,sizeof(finale_data)+2);
    close(fd2);
    printf("The data was successfully encrypted\n");
}
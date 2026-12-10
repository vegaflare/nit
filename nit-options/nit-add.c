#include "../nit-idx.h"
#include<dirent.h>

// Adds all files in the provided path into the index
int nit_add(const char *path){
    DIR *handle = opendir(path);
    struct dirent *object;
    if(handle == NULL){
        perror("Cannot open file");
        return -2;
    }

    while((object = readdir(handle)) != NULL){
        if(object->d_type == DT_REG){
            
        }

    }
}
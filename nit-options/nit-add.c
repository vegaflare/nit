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
    // for now implementing only for current dir
    while((object = readdir(handle)) != NULL){
        if(object->d_type == DT_REG){
            printf("Name: %s\n", object->d_name);
            int ret;
            if((ret = update_index(object->d_name, 10001))){
                return ret;
            }
        }
        
    }
    return 0;
}
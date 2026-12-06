#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <errno.h>
#include <sys/stat.h>
#include "../include/file_ops.h"

// Check whether an error is permission-related
static int is_permission_error(int error_number){
    return error_number == EACCES || error_number == EPERM;
}

error_codes_t create_file(const char *filename){

    FILE *file = fopen(filename,"wx");  // Exclusive write: do not overwrite existing file

    if(file == NULL){   // Check if file creation failed
        if(errno == EEXIST){    // File already exists
            return FS_ERR_FILE_EXISTS;
        }
        else if(is_permission_error(errno)){ // Permission denied
            return FS_ERR_PERMISSION_DENIED;
        }
        return FS_ERR_FILE_OPEN;
    }
    
    if(fclose(file) == EOF){ // Check for file closing errors
        return FS_ERR_FILE_CLOSE;
    }
    return FS_SUCCESS;
}


error_codes_t delete_file(const char *filename){

    struct stat file_info;
    if(stat(filename, &file_info) != 0){    // Check if file information could not be retrieved
        if(errno == ENOENT){    // File or directory not found
            return FS_ERR_FILE_NOT_FOUND;
        }
        else if(errno == EACCES){   // Permission denied
            return FS_ERR_PERMISSION_DENIED;
        }
        else{   // Unhandled error
            return FS_ERR_UNKNOWN;
        }
    }

    if(S_ISDIR(file_info.st_mode) != 0){    // Prevent directory deletion
        return FS_ERR_IS_DIRECTORY;
    }

    int result = remove(filename);

    if(result != 0){ // Check if deletion failed 

        if(errno == ENOENT){ // File or directory not found
            return FS_ERR_FILE_NOT_FOUND;
        }
        else if(is_permission_error(errno)){ // Permission denied
            return FS_ERR_PERMISSION_DENIED;
        }
        else{ // Unhandled error
            return FS_ERR_UNKNOWN;
        }
    }

        return FS_SUCCESS;
}


error_codes_t write_file(const char *filename, const char *content){

    struct stat file_info;
    
    if(stat(filename, &file_info) == 0){    // Check if file information was retrieved successfully
        
        if(S_ISDIR(file_info.st_mode)){ // Prevent writing to directories
            return FS_ERR_IS_DIRECTORY;
        }
    }
    else if(errno != ENOENT){ // Handle errors other than a missing file - Allow ENOENT because fopen() can create the file
        if(is_permission_error(errno)){
            return FS_ERR_PERMISSION_DENIED;
        } else {
            return FS_ERR_UNKNOWN;
        }
    }    

    FILE *file = fopen(filename,"a");

    if(file == NULL){   // Check if the file could not be opened
        if(errno==ENOENT){   // File or directory not found  
            return FS_ERR_FILE_NOT_FOUND;
        }
        else if(is_permission_error(errno)){   // Permission denied
            return FS_ERR_PERMISSION_DENIED;
        }
        else{    // Unhandled error
            return FS_ERR_FILE_OPEN;
        }
    }

    if(fprintf(file, "%s\n", content) < 0){     // Check for file writing errors
        fclose(file);
        return FS_ERR_FILE_WRITE;
    }
    if(fclose(file) == EOF){     // Check for file closing errors
        return FS_ERR_FILE_CLOSE;
    }
    return FS_SUCCESS;
}

error_codes_t read_file(const char *filename){

    struct stat file_info;
    if(stat(filename, &file_info) != 0){    // Check if file information could not be retrieved
        if(errno == ENOENT){ // File or directory not found
            return FS_ERR_FILE_NOT_FOUND;
        }
        else if(is_permission_error(errno)){ // Permission denied
            return FS_ERR_PERMISSION_DENIED;
        }
        else{ // Unhandled error
            return FS_ERR_UNKNOWN;
        }
    }

    if(S_ISDIR(file_info.st_mode)){ // Prevent reading directories as files
        return FS_ERR_IS_DIRECTORY;
    }

    FILE *file = fopen(filename,"r");

    if(file == NULL){   // Check if the file could not be opened
        if(errno == ENOENT){    // File or directory not found            
            return FS_ERR_FILE_NOT_FOUND;
        }
        else if(is_permission_error(errno)){ // Permission denied
            return FS_ERR_PERMISSION_DENIED;
        }
        else{   // Unhandled error
            return FS_ERR_FILE_OPEN;
        }
    }

    // Read the file character by character until EOF
    while(1){
        int ch = fgetc(file);

        if(ch == EOF){
            break;
        }
        printf("%c",ch);
    }

    if(ferror(file)){ // Check for file reading errors
        fclose(file);
        return FS_ERR_FILE_READ;
    }

    if(fclose(file) == EOF){    // Check if file closing failed
        return FS_ERR_FILE_CLOSE;
    }
    return FS_SUCCESS;
}


error_codes_t list_files(const char *path){
    DIR *dir = opendir(path);
    

    if(dir == NULL){    // Check if the directory could not be opened
        if(errno == ENOENT){    // File or directory not found
            return FS_ERR_FILE_NOT_FOUND;
        }
        else if(is_permission_error(errno)){     // Permission denied
            return FS_ERR_PERMISSION_DENIED;
        }
        else if(errno == ENOTDIR){  // Path is not a directory
            return FS_ERR_NOT_DIRECTORY;
        }
        else{   // Other directory opening errors
            return FS_ERR_DIR_OPEN;
        }
    }
    
    // Read directory entries until there are no more entries
    while(1){
        struct dirent *entry;
        errno = 0 ;  // Reset errno before reading a directory entry
        entry = readdir(dir);
        
        if(entry == NULL){
            if(errno != 0){ // Check for directory reading errors
                closedir(dir);
                return FS_ERR_DIR_READ;
            }
            break;
        }

        printf("%s\n",entry->d_name);
    }
    if(closedir(dir) == -1){        // Check for directory closing errors
        return FS_ERR_DIR_CLOSE;
    }
    return FS_SUCCESS;
}


error_codes_t search_file(const char *filename,const char *keyword){
    struct stat file_info;
    if(stat(filename,&file_info) != 0){
       if(errno == ENOENT){ // File or directory not found
            return FS_ERR_FILE_NOT_FOUND;
        }
        else if(is_permission_error(errno)){ // Permission denied
            return FS_ERR_PERMISSION_DENIED;
        }
        else{ // Unhandled error
            return FS_ERR_UNKNOWN;
        }
    }
    if(S_ISDIR(file_info.st_mode)){ // Prevent searching directories as files
        return FS_ERR_IS_DIRECTORY;
    }

    FILE *file = fopen(filename, "r");

    if(file == NULL){   // Check if the file could not be opened
        if(errno == ENOENT){ // File or directory not found
            return FS_ERR_FILE_NOT_FOUND;
        }
        else if(is_permission_error(errno)){ // Permission denied
            return FS_ERR_PERMISSION_DENIED;
        }
        else{ // Unhandled error
            return FS_ERR_FILE_OPEN;
        }    
    }

    char line[256];
    int line_num = 1;
    int found = 0;

    // Search for the keyword in each line
    while(fgets(line,sizeof(line),file) != NULL){
        if(strstr(line,keyword) != NULL){
            printf("Found (Line %d): %s", line_num, line);
            found = 1;
        }
        line_num++;
    }

    if(ferror(file)){   // Check for file reading errors
        fclose(file);
        return FS_ERR_FILE_READ;
    }
    
    if(fclose(file) == EOF){    // Check if file closing failed
        return FS_ERR_FILE_CLOSE;
    }

    if(found == 0){
        printf("The searched word was not found\n");
    }
    
    return FS_SUCCESS;
}
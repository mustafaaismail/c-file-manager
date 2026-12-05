#include "../include/file_ops.h"
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "../include/logger.h"


int main(){
    char log_buf[256];
    char input[256];
    char *command;
    char *param;
    char *content;
    char *keyword;

    log_message(LOG_INFO, "Program started");

    while(1){
        printf("file-manager> ");  
        
        if(fgets(input, sizeof(input), stdin) == NULL){// Check for potentially oversized input
                if(ferror(stdin)){  // Check for input reading errors
                    fprintf(stderr, "Error: Failed to read input\n");
                    log_message(LOG_ERROR, "Failed to read input");
                } else {
                     log_message(LOG_INFO, "Input terminated");
                }
                break;
        }
        if(strchr(input, '\n') == NULL && !feof(stdin)){    // Check for potentially oversized input
            int c = getchar();
            if(c == EOF && ferror(stdin)){ // Check for input reading errors
            fprintf(stderr, "Error: Failed to read input\n");
            log_message(LOG_ERROR, "Failed to read input");
            break;
        }
            if(c != '\n' && c != EOF){  // Detect and reject oversized input

                while(c != '\n' && c != EOF){   // Discard remaining input characters
                    c = getchar();               
                }
                if(c == EOF && ferror(stdin)){ // Check for errors while discarding input
                    fprintf(stderr, "Error: Failed to read input\n");
                    log_message(LOG_ERROR, "Failed to read input");
                    break;
                }                    
                printf("Error: Input too long\n");
                log_message(LOG_ERROR, "Input too long");
                continue;   // Return to the main loop
            }
        }
        input[strcspn(input,"\n")] = 0;         // Removing \n using by strcspn

        command = strtok(input," ");            // Separating commands and parameters 
        param = strtok(NULL," ");               

        if(command == NULL){
            continue;
        }

        // Quits the program
        if(strcmp(command, "exit") == 0){
            log_message(LOG_INFO,"Program terminated");
            break;
        }

        // Creates a file
        else if(strcmp(command, "create") ==0){
            if(param != NULL){
                error_codes_t result = create_file(param);
                if(result ==FS_SUCCESS){    // Successful creation
                    printf("File created successfully\n");
                    snprintf(log_buf,sizeof(log_buf), "File created successfully: %s", param);
                    log_message(LOG_INFO,log_buf);
                }

                else if(result == FS_ERR_FILE_EXISTS){  // File already exists
                    printf("File already exists\n");
                    snprintf(log_buf,sizeof(log_buf), "File already exists: %s", param);    
                    log_message(LOG_ERROR, log_buf);
                }
                else if(result == FS_ERR_FILE_CLOSE){ // File closing error
                    printf("Failed to close file\n");
                    snprintf(log_buf, sizeof(log_buf), "Failed to close file: %s", param);
                    log_message(LOG_ERROR, log_buf);
                }
                else if(result == FS_ERR_PERMISSION_DENIED){ // Permission denied
                    printf("Permission denied\n");
                    snprintf(log_buf, sizeof(log_buf), "Permission denied: %s", param);
                    log_message(LOG_ERROR, log_buf);
                }
                else{   // Other creation errors
                    int saved_errno = errno;
                    printf("Failed to create file: %s\n", strerror(saved_errno));
                    snprintf(log_buf, sizeof(log_buf), "Failed to create file: %s - %s", param, strerror(saved_errno));
                    log_message(LOG_ERROR, log_buf);
                }
            }else { // Missing filename
                printf("error: NO filename specified!\n");
                log_message(LOG_ERROR, "No filename specified");
            }
        } 

        // Deletes a file
        else if(strcmp(command, "delete") ==0){
            if(param != NULL){
                error_codes_t result =delete_file(param);
                   if(result ==FS_SUCCESS){ // Successful deletion
                        printf("File deleted successfully\n");
                        snprintf(log_buf,sizeof(log_buf),"File deleted successfully: %s", param);
                        log_message(LOG_INFO,log_buf);
                    }
                    else if(result == FS_ERR_FILE_NOT_FOUND){   // File not found
                        printf("File not found\n");
                        snprintf(log_buf, sizeof(log_buf), "File not found: %s", param);
                        log_message(LOG_ERROR, log_buf);    
                    }
                    else if(result == FS_ERR_PERMISSION_DENIED){    //Access denied
                        printf("Permission denied\n");
                        snprintf(log_buf, sizeof(log_buf), "Permission denied: %s", param);
                        log_message(LOG_ERROR, log_buf);        
                    }
                    else if(result == FS_ERR_IS_DIRECTORY){
                        printf("Cannot delete a directory\n");
                        snprintf(log_buf,sizeof(log_buf),"Cannot delete a directory: %s",param);
                        log_message(LOG_ERROR,log_buf);    
                    }
                    else{  // Other deletion errors
                         int saved_errno = errno;
                        printf("Failed to delete file: %s\n",strerror(saved_errno));
                        snprintf(log_buf,sizeof(log_buf),"Failed to delete file: %s - %s", param,strerror(saved_errno));
                        log_message(LOG_ERROR, log_buf);
                    }  
            } else {    // Missing filename
                 printf("error: NO filename specified!\n");
                 log_message(LOG_ERROR, "No filename specified");
            }
        }

        // // Lists directory contents
        else if(strcmp(command, "list") ==0){
            error_codes_t result = list_files(param != NULL ? param : ".");// list_files(".") lists the contents of the current directory

            if(result == FS_SUCCESS){   // Successful directory listing
                printf("Directory listed successfully\n");
                snprintf(log_buf, sizeof(log_buf), "Directory listed successfully: %s", param != NULL ? param : ".");
                log_message(LOG_INFO,log_buf);
            }
            else if(result == FS_ERR_FILE_NOT_FOUND){    // File or directory not found
                printf("File or directory not found\n");
                snprintf(log_buf,sizeof(log_buf),"File or directory not found: %s", param != NULL ? param : ".");
                log_message(LOG_ERROR,log_buf);
            }
            else if(result == FS_ERR_PERMISSION_DENIED){     // Access denied
                printf("Permission denied\n");
                snprintf(log_buf,sizeof(log_buf),"Permission denied: %s", param != NULL ? param : ".");
                log_message(LOG_ERROR,log_buf);
            }
            else if(result ==FS_ERR_NOT_DIRECTORY){      // Path is not a directory
                printf("Path is not a directory\n");
                snprintf(log_buf,sizeof(log_buf),"Path is not a directory: %s", param != NULL ? param : ".");
                log_message(LOG_ERROR,log_buf);
            }
            else if(result == FS_ERR_DIR_READ){    // Directory reading error
                printf("Failed to read directory\n");
               snprintf(log_buf,sizeof(log_buf),"Failed to read directory: %s", param != NULL ? param : ".");
                log_message(LOG_ERROR,log_buf);
           }
            else if(result ==FS_ERR_DIR_CLOSE){    // Directory closing error
                printf("Failed to close directory\n");
                snprintf(log_buf,sizeof(log_buf),"Failed to close directory: %s", param != NULL ? param : ".");
                log_message(LOG_ERROR,log_buf);
            }
            else{   // Other directory listing errors
                printf("Failed to list directory\n");
                snprintf(log_buf, sizeof(log_buf), "Failed to list directory: %s", param != NULL ? param : "."); 
                log_message(LOG_ERROR,log_buf);     
            }
        }
        
        // Writes text to a file
        else if(strcmp(command,"write") == 0){
            content = strtok(NULL,"");              // separating content
            if(param != NULL && content != NULL){
                   error_codes_t result = write_file(param, content);
                   if(result == FS_SUCCESS){    // Successful write
                        printf("Content written successfully\n");
                        snprintf(log_buf,sizeof(log_buf),"Content written successfully: %s", param);
                        log_message(LOG_INFO,log_buf);
                   } 
                   else if(result == FS_ERR_FILE_NOT_FOUND){    // File or directory not found
                        printf("File or directory not found\n");
                        snprintf(log_buf,sizeof(log_buf),"File or directory not found: %s",param);
                        log_message(LOG_ERROR,log_buf);
                   }
                   else if(result == FS_ERR_PERMISSION_DENIED){     // Access denied
                        printf("Permission denied\n");
                        snprintf(log_buf,sizeof(log_buf),"Permission denied: %s",param);
                        log_message(LOG_ERROR,log_buf);
                   }
                   else if(result == FS_ERR_IS_DIRECTORY){      // Directory writing not allowed
                        printf("Cannot write to a directory\n");
                        snprintf(log_buf,sizeof(log_buf),"Cannot write to a directory: %s",param);
                        log_message(LOG_ERROR,log_buf);
                   }
                   else if(result == FS_ERR_FILE_WRITE){    // File writing error
                        printf("Failed to write to file\n");
                       snprintf(log_buf,sizeof(log_buf),"Failed to write to file: %s",param);
                        log_message(LOG_ERROR,log_buf);
                   }
                   else if(result == FS_ERR_FILE_CLOSE){    // File closing error
                        printf("Failed to close file\n");
                        snprintf(log_buf,sizeof(log_buf),"Failed to close file: %s",param);
                        log_message(LOG_ERROR,log_buf);
                   }   
                   else{    // Other write errors
                    printf("Failed to write to file\n");
                    snprintf(log_buf,sizeof(log_buf),"Failed to write to file: %s", param);
                    log_message(LOG_ERROR,log_buf);
                   }
            } else {
                    if(param == NULL){
                        printf("error: No filename specified\n");
                        log_message(LOG_ERROR,"No filename specified");
                    } else {
                        printf("error: No content specified\n");
                        log_message(LOG_ERROR,"No content specified");
                    }                    
            }
        }

        // Reads file content
       else if(strcmp(command,"read") == 0){
            if(param != NULL){
              error_codes_t result = read_file(param);
                if(result == FS_SUCCESS){
                    printf("File read successfully\n");
                    snprintf(log_buf,sizeof(log_buf),"File read successfully: %s", param);
                    log_message(LOG_INFO,log_buf);               
                }
                else if(result == FS_ERR_FILE_NOT_FOUND){
                    printf("File not found\n");
                    snprintf(log_buf,sizeof(log_buf),"File not found: %s",param);
                    log_message(LOG_ERROR,log_buf);
                }
                else if(result == FS_ERR_PERMISSION_DENIED){
                    printf("Permission denied\n");
                    snprintf(log_buf,sizeof(log_buf),"Permission denied: %s",param);
                    log_message(LOG_ERROR,log_buf);
                }
                else if(result == FS_ERR_IS_DIRECTORY){     // Directory reading not allowed
                    printf("Cannot read a directory\n");
                    snprintf(log_buf,sizeof(log_buf),"Cannot read a directory: %s",param);
                    log_message(LOG_ERROR,log_buf);
                }
                else if(result == FS_ERR_FILE_READ){    // File reading error
                    printf("Failed to read file\n");
                    snprintf(log_buf,sizeof(log_buf),"Failed to read file: %s",param);
                    log_message(LOG_ERROR,log_buf);
                }   
                else if(result == FS_ERR_FILE_CLOSE){   // File closing error
                    printf("Failed to close file\n");
                    snprintf(log_buf,sizeof(log_buf),"Failed to close file: %s",param);
                    log_message(LOG_ERROR,log_buf);
                }   
                else{       // Other file reading errors
                    printf("Failed to read file\n");
                    snprintf(log_buf,sizeof(log_buf),"Failed to read file: %s", param);
                    log_message(LOG_ERROR,log_buf);
                }        
            } else {
                printf("error: NO filename specified!\n");
                log_message(LOG_ERROR,"No filename specified");
            }
        }
        
        // Searches for a keyword in the specified file
        else if(strcmp(command,"search") == 0){
            keyword = strtok(NULL," ");
            if(param != NULL && keyword != NULL){
                error_codes_t result = search_file(param,keyword);
                if(result == FS_SUCCESS){   // Successful search
                    printf("Search completed successfully\n");
                    snprintf(log_buf,sizeof(log_buf),"Search completed successfully: '%s' for keyword '%s'", param , keyword);
                    log_message(LOG_INFO,log_buf);
                }
                else if(result == FS_ERR_FILE_NOT_FOUND){   // File not found
                    printf("File not found\n");
                    snprintf(log_buf,sizeof(log_buf),"File not found: %s",param);
                    log_message(LOG_ERROR,log_buf);
                }
                else if(result == FS_ERR_PERMISSION_DENIED){    // Access denied
                    printf("Permission denied\n");
                    snprintf(log_buf,sizeof(log_buf),"Permission denied: %s",param);
                    log_message(LOG_ERROR,log_buf);
                }
                else if(result == FS_ERR_IS_DIRECTORY){     // Directory searching not allowed
                    printf("Cannot search a directory\n");
                    snprintf(log_buf,sizeof(log_buf),"Cannot search a directory: %s",param);
                    log_message(LOG_ERROR,log_buf);
                }
                else if(result == FS_ERR_FILE_READ){    // File reading error
                    printf("Failed to read file\n");
                    snprintf(log_buf,sizeof(log_buf),"Failed to read file: %s",param);
                    log_message(LOG_ERROR,log_buf);
                }
                else if(result == FS_ERR_FILE_CLOSE){   // File closing error
                    printf("Failed to close file\n");
                    snprintf(log_buf,sizeof(log_buf),"Failed to close file: %s",param);
                    log_message(LOG_ERROR,log_buf);
                } 
                else {      // Other search errors
                    printf("Failed to search file\n");
                    snprintf(log_buf,sizeof(log_buf),"Failed to search file: '%s' for keyword '%s'", param, keyword);
                    log_message(LOG_ERROR,log_buf);
                }
            } else {
                if(param == NULL){
                    printf("error: filename missing!\n");
                    log_message(LOG_ERROR,"No filename specified");
                } else {
                    printf("error: keyword missing!\n");
                    log_message(LOG_ERROR,"No keyword specified");
                }
            }
        }
        else{
            printf("Unknown command: %s\n",command);
            snprintf(log_buf,sizeof(log_buf),"Unknown command: %s",command);
            log_message(LOG_ERROR,log_buf);
        }
    }
    return 0;
}


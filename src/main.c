#include "../include/file_ops.h"
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "../include/logger.h"

// Report and log operation results
static void report_message(log_level_t level, const char *message, const char *detail){
    char log_buf[256];
    printf("%s\n", message);
    if(detail != NULL){ // Include additional details when available
        snprintf(log_buf,sizeof(log_buf),"%s: %s",message,detail);
        log_message(level, log_buf);
    } else{
        log_message(level, message);
    }
}

// Report and log system errors
static void report_system_error(const char *message, const char *detail, int error_number){
    char log_buf[256];
    const char *error_text = strerror(error_number);
    printf("%s: %s\n", message, error_text);
    if(detail != NULL){
        snprintf(log_buf, sizeof(log_buf), "%s: %s - %s", message, detail, error_text);
    }
    else{
        snprintf(log_buf, sizeof(log_buf), "%s: %s", message, error_text);
    }
    log_message(LOG_ERROR, log_buf);
}

// Report and log input reading errors
static void report_input_error(void){
    fprintf(stderr, "Error: Failed to read input\n");
    log_message(LOG_ERROR, "Failed to read input");
}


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
                    report_input_error();
                } else {
                     log_message(LOG_INFO, "Input terminated");
                }
                break;
        }
        if(strchr(input, '\n') == NULL && !feof(stdin)){    // Check for potentially oversized input
            int c = getchar();
            if(c == EOF && ferror(stdin)){ // Check for input reading errors
            report_input_error();
            break;
        }
            if(c != '\n' && c != EOF){  // Detect and reject oversized input

                while(c != '\n' && c != EOF){   // Discard remaining input characters
                    c = getchar();               
                }
                if(c == EOF && ferror(stdin)){ // Check for errors while discarding input
                    report_input_error();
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
                    report_message(LOG_INFO,"File created successfully", param);
                }

                else if(result == FS_ERR_FILE_EXISTS){  // File already exists
                    report_message(LOG_ERROR,"File already exists", param);
                }
                else if(result == FS_ERR_FILE_CLOSE){ // File closing error
                    report_message(LOG_ERROR,"Failed to close file", param);
                }
                else if(result == FS_ERR_PERMISSION_DENIED){ // Permission denied
                    report_message(LOG_ERROR,"Permission denied", param);
                }
                else{   // Other creation errors
                    report_system_error("Failed to create file", param, errno);
                }
            }else { // Missing filename
                report_message(LOG_ERROR,"No filename specified", NULL);
            }
        } 

        // Deletes a file
        else if(strcmp(command, "delete") ==0){
            if(param != NULL){
                error_codes_t result =delete_file(param);
                   if(result ==FS_SUCCESS){ // Successful deletion
                        report_message(LOG_INFO,"File deleted successfully", param);
                    }
                    else if(result == FS_ERR_FILE_NOT_FOUND){   // File not found
                    	report_message(LOG_ERROR,"File not found", param);    
                    }
                    else if(result == FS_ERR_PERMISSION_DENIED){    //Access denied
                        report_message(LOG_ERROR,"Permission denied", param);       
                    }
                    else if(result == FS_ERR_IS_DIRECTORY){
                        report_message(LOG_ERROR,"Cannot delete a directory", param);    
                    }
                    else{  // Other deletion errors
                        report_system_error("Failed to delete file", param, errno);
                    }  
            } else {    // Missing filename
                report_message(LOG_ERROR,"No filename specified", NULL);
            }
        }
        // // Lists directory contents
        else if(strcmp(command, "list") ==0){
            error_codes_t result = list_files(param != NULL ? param : ".");// list_files(".") lists the contents of the current directory

            if(result == FS_SUCCESS){   // Successful directory listing
                report_message(LOG_INFO,"Directory listed successfully", param != NULL ? param : ".");
            }
            else if(result == FS_ERR_FILE_NOT_FOUND){    // File or directory not found
                report_message(LOG_ERROR,"File or directory not found", param != NULL ? param : ".");
            }
            else if(result == FS_ERR_PERMISSION_DENIED){     // Access denied
                report_message(LOG_ERROR,"Permission denied", param != NULL ? param : ".");
            }
            else if(result ==FS_ERR_NOT_DIRECTORY){      // Path is not a directory
                report_message(LOG_ERROR,"Path is not a directory", param != NULL ? param : ".");
            }
            else if(result == FS_ERR_DIR_READ){    // Directory reading error
                report_message(LOG_ERROR,"Failed to read directory", param != NULL ? param : ".");
           }
            else if(result ==FS_ERR_DIR_CLOSE){    // Directory closing error
                report_message(LOG_ERROR,"Failed to close directory", param != NULL ? param : ".");
            }
            else{   // Other directory listing errors
                report_message(LOG_ERROR,"Failed to list directory", param != NULL ? param : ".");  
            }
        }
        
        // Writes text to a file
        else if(strcmp(command,"write") == 0){
            content = strtok(NULL,"");              // separating content
            if(param != NULL && content != NULL){
                   error_codes_t result = write_file(param, content);
                   if(result == FS_SUCCESS){    // Successful write
                        report_message(LOG_INFO,"Content written successfully", param);
                   } 
                   else if(result == FS_ERR_FILE_NOT_FOUND){    // File or directory not found
                        report_message(LOG_ERROR,"File or directory not found", param);     
                   }
                   else if(result == FS_ERR_PERMISSION_DENIED){     // Access denied
                        report_message(LOG_ERROR,"Permission denied", param);
                   }
                   else if(result == FS_ERR_IS_DIRECTORY){      // Directory writing not allowed
                        report_message(LOG_ERROR,"Cannot write to a directory", param);    
                   }
                   else if(result == FS_ERR_FILE_WRITE){    // File writing error
                        report_message(LOG_ERROR,"Failed to write to file", param);    
                   }
                   else if(result == FS_ERR_FILE_CLOSE){    // File closing error
                        report_message(LOG_ERROR,"Failed to close file", param);   
                   }   
                   else{    // Other write errors
                        report_message(LOG_ERROR,"Failed to write to file", param);
                   }
            } else {
                    if(param == NULL){
                        report_message(LOG_ERROR,"No filename specified", NULL);
                    } else {
                        report_message(LOG_ERROR,"No content specified", NULL);
                    }                    
            }
        }

        // Reads file content
       else if(strcmp(command,"read") == 0){
            if(param != NULL){
              error_codes_t result = read_file(param);
                if(result == FS_SUCCESS){
                    report_message(LOG_INFO, "File read successfully", param);
                }
                else if(result == FS_ERR_FILE_NOT_FOUND){
                    report_message(LOG_ERROR,"File not found", param);
                }
                else if(result == FS_ERR_PERMISSION_DENIED){
                    report_message(LOG_ERROR,"Permission denied", param);
                }
                else if(result == FS_ERR_IS_DIRECTORY){     // Directory reading not allowed
                    report_message(LOG_ERROR,"Cannot read a directory", param);
                }
                else if(result == FS_ERR_FILE_READ){    // File reading error
                    	report_message(LOG_ERROR,"Failed to read file", param);
                }   
                else if(result == FS_ERR_FILE_CLOSE){   // File closing error
                    report_message(LOG_ERROR,"Failed to close file", param);
                }   
                else{       // Other file reading errors
                    report_message(LOG_ERROR,"Failed to read file", param);
                }        
            } else {
                report_message(LOG_ERROR,"No filename specified", NULL);
            }
        }
        
        // Searches for a keyword in the specified file
        else if(strcmp(command,"search") == 0){
            keyword = strtok(NULL," ");
            if(param != NULL && keyword != NULL){
                error_codes_t result = search_file(param,keyword);
                if(result == FS_SUCCESS){   // Successful search
                    snprintf(log_buf, sizeof(log_buf), "'%s' for keyword '%s'", param, keyword);
                    report_message(LOG_INFO, "Search completed successfully", log_buf);
                }
                else if(result == FS_ERR_FILE_NOT_FOUND){   // File not found
                    report_message(LOG_ERROR,"File not found", param);
                }
                else if(result == FS_ERR_PERMISSION_DENIED){    // Access denied
                    report_message(LOG_ERROR,"Permission denied", param);
                }
                else if(result == FS_ERR_IS_DIRECTORY){     // Directory searching not allowed
                    report_message(LOG_ERROR,"Cannot search a directory", param);
                }
                else if(result == FS_ERR_FILE_READ){    // File reading error
                    report_message(LOG_ERROR,"Failed to read file", param);
                }
                else if(result == FS_ERR_FILE_CLOSE){   // File closing error
                   report_message(LOG_ERROR,"Failed to close file", param);
                } 
                else {      // Other search errors
                    snprintf(log_buf, sizeof(log_buf), "'%s' for keyword '%s'", param, keyword);
                    report_message(LOG_ERROR, "Failed to search file", log_buf);
                }
            } else {
                if(param == NULL){
                    report_message(LOG_ERROR,"No filename specified", NULL);
                } else {
                    report_message(LOG_ERROR,"No keyword specified", NULL);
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
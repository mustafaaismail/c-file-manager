#include <stdio.h>
#include <time.h>
#include "../include/logger.h"

void log_message(log_level_t level, const char *message)
{
    FILE *file = fopen("logs/system.log","a");

    if(file == NULL){   // Check if the log file could not be opened
        fprintf(stderr, "Logger error: Failed to open log file\n");
        return;
    }

    time_t now = time(NULL);
    if(now == (time_t)-1){   // Check if system time could not be retrieved
        fprintf(stderr,"Logger error: Failed to retrieve system time\n");
        fclose(file);
        return;
    }
    struct tm *t = localtime(&now);
    if(t == NULL){              // Check if local time conversion failed
        fprintf(stderr, "Logger error: Failed to convert local time\n");
        fclose(file);
        return;
    }
    char time_str[20];
    if(strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", t) == 0){  // Check for time formatting errors
        fprintf(stderr, "Logger error: Failed to format time\n");
        fclose(file);
        return;
    }
    
    const char *level_str;
    if(level == LOG_INFO){
        level_str = "INFO";
    } else {
        level_str = "ERROR";
    }

    if(fprintf(file, "[%s] [%s] %s\n", time_str, level_str, message) < 0){  // Check for log writing errors
        fprintf(stderr, "Logger error: Failed to write to log file\n");
        fclose(file);
        return;
    }
    if(fclose(file) == EOF){ // Check for log file closing errors
        fprintf(stderr, "Logger error: Failed to close log file\n");
    }
}
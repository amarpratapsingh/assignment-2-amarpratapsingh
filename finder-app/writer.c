#include <stdio.h>
#include <stdlib.h>
#include <syslog.h>
#include <string.h>

int main(int argc, char *argv[]) 
{
    openlog("writer-c", LOG_PID, LOG_USER);

    if (argc < 3) {
        syslog(LOG_ERR, "Error: Missing arguments. Usage: %s <file> <string>", argv[0]);
        closelog();
        return 1;
    }

    char *writefile = argv[1];
    char *writestr = argv[2];

    FILE *file = fopen(writefile, "w");
    if (file == NULL) {
        syslog(LOG_ERR, "Error: Could not open or create file '%s'", writefile);
        closelog();
        return 1;
    }

    syslog(LOG_DEBUG, "Writing %s to %s", writestr, writefile);

    if (fputs(writestr, file) == EOF) {
        syslog(LOG_ERR, "Error: Writing string to file failed");
        fclose(file);
        closelog();
        return 1;
    }

    fclose(file);
    closelog();
    return 0;
}

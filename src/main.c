#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Additional includes
#include "includes/tools.h"

// Pre declaration
void start_tool();
char* get_cmd();
char** tokenize(char* line);
int execute_cmd(char** argus);

// Starter function
void start_tool(){
    int status;
    char* line;
    char** argus;
    do{
        printf(">");
        line = get_cmd();
        if (strcmp(line, "EXIT") == 0)
        {
            free(line);
            return;
        }
        argus = tokenize(line);
        status = execute_cmd(argus);
        printf("\n");
        free(line);
        free(argus);
    } while(status);

}

// Reads input
#define LINE_BUFFER 1024
char* get_cmd(){
    int position = 0;
    char *line = (char *)malloc(LINE_BUFFER * sizeof(char));
    int line_size = LINE_BUFFER;
    int c;

    if (!line)
    {
        fprintf(stderr, "Shell : Allocation Error\n");
        exit(EXIT_FAILURE);
    }

    while (true)
    {
        c = getchar();
        
        if (c == EOF && position == 0)
        {
            free(line);
            exit(EXIT_SUCCESS);
        }

        if (c == '\n' || c == EOF)
        {
            line[position++] = '\0';
            break;
        }

        line[position++] = (char)c;

        if (position == line_size)
        {
            line_size += LINE_BUFFER;
            line = realloc(line, line_size);

            if (!line)
            {
                fprintf(stderr, "Shell : Allocation Error\n");
                exit(EXIT_FAILURE);
            }
        }
    }
    return line;
}

// Parsing
#define TOK_BUFSIZE 64
#define TOK_DELIM " \t\r\n\a"
char **tokenize(char *line)
{
    int position = 0, buffer_size = TOK_BUFSIZE;
    char **tokens = malloc(buffer_size * sizeof(char *));
    char *token;

    if (!tokens)
    {
        fprintf(stderr, "Shell: allocation error\n");
        exit(EXIT_FAILURE);
    }

    token = strtok(line, TOK_DELIM);

    while (token)
    {
        tokens[position++] = token;

        if (position >= buffer_size)
        {
            buffer_size += TOK_BUFSIZE;
            tokens = realloc(tokens, buffer_size * sizeof(char *));

            if (!tokens)
            {
                fprintf(stderr, "Shell : Allocation Error\n");
                exit(EXIT_FAILURE);
            }
        }

        token = strtok(NULL, TOK_DELIM);
    }

    tokens[position++] = NULL;
    return tokens;
}

// Checks and runs the command
int execute_cmd(char** argus){
    if(argus[0] == NULL){
        return 1;
    }
    else if(strcmp(argus[0], "calc") == 0){
        if(argus[1] == NULL){
            fprintf(stderr, "Shell : calc : missing arguments (try calc --help)\n");
            return 1;
        }
        if(strcmp(argus[1], "--help") == 0){
            calc_help();
        }
        else if(argus[2] != NULL && argus[3] != NULL){
            calculate(argus);
        }
    }
    else{
        fprintf(stderr, "Shell : %s : command not found\n", argus[0]);
    }
    return 1;
}


int main(){
    printf("========================================================================================\n");
    printf("                                Basic Command Line Tool\n");
    printf("========================================================================================\n");
    printf("Features : \n");
    printf("    > Calculator\n");
    printf("For help, enter : <cmd> --help\n");
    printf("\nTo end the CLI, enter \"EXIT\"\n");
    printf("-----------------------------------------------------------------------------------------\n");
    start_tool();
    return 0;
}
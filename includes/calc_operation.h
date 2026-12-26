#ifndef CALC_OPERATION_H
#define CALC_OPERATION_H

#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>

void calculate(char** argus){

    if(argus[4] != NULL){
        fprintf(stderr, "Shell : Invalid command : %s\n", argus[4]);
        return;
    }

    char *end;
    errno = 0;
    float a = strtof(argus[2], &end);

    if (end == argus[2] || *end != '\0' || errno == ERANGE)
    {
        fprintf(stderr, "Invalid float\n");
        return;
    }

    errno = 0;
    float b = strtof(argus[3], &end);

    if (end == argus[3] || *end != '\0' || errno == ERANGE)
    {
        fprintf(stderr, "Invalid float\n");
        return;
    }

    if(strcmp(argus[1], "add") == 0){
        printf("Summation: %f\n", a+b);
    }
    else if(strcmp(argus[1], "sub") == 0){
        printf("Subtraction: %f\n", a-b);
    }
    else if(strcmp(argus[1], "mul") == 0){
        printf("Multiplication: %f\n", a*b);
    }
    else if(strcmp(argus[1], "div") == 0){
        if(b == 0){
            fprintf(stderr, "Shell : Enter valid divisor\n");
            return ;
        }
        printf("Division: %f\n", a/b);
    }
    else{
        fprintf(stderr, "Shell: invalid operation %s\n", argus[1]);
    }
}

#endif
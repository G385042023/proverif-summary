#define _POSIX_C_SOURCE 200809L

#include<stdlib.h>
#include<stdio.h>
#include <string.h>

int main(int argc, char *argv[]){

	if (argc != 2) {
		fprintf(stderr, "Usage: %s FILE\n", argv[0]);
		return 1;
	}

FILE*file = fopen(argv[1], "r");
if (file == NULL){
	perror(argv[1]);
	return 1;
}

char *line = NULL;
size_t capacity = 0;

int count = 0;
int result_count = 0;
int true_count = 0;
int false_count = 0;
int unproved_count = 0;
int supplementary_count = 0;

const char unproved_suffix[] = " cannot be proved.";
size_t unproved_len = strlen(unproved_suffix);

while(getline(&line, &capacity, file) != -1){
	count++;
	if (strncmp(line, "RESULT (even ", strlen("RESULT (even ")) == 0) {
		supplementary_count++;
		continue;
	}
	if(strncmp(line, "RESULT ", 7) == 0){
		result_count++;
	line[strcspn(line, "\r\n")] = '\0';
	size_t len = strlen(line);
		if(len >= 9 && strcmp(line + len - 9, " is true.") == 0){
			true_count++;
		}else if(len >= 10 && strcmp(line + len - 10, " is false.") == 0){
				false_count++;
		}else if(len >= unproved_len && strcmp(line + len - unproved_len, unproved_suffix) == 0){
				unproved_count++;
		}		
	}
}

printf("Lines: %d\n", count);
printf("Result lines: %d\n", result_count);
printf("True lines: %d\n", true_count);
printf("False lines: %d\n", false_count);
printf("Cannot be proved lines: %d\n", unproved_count);
printf("Supplementary lines: %d\n", supplementary_count);

free(line);
fclose(file);
return 0;

}

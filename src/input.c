#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <readline/readline.h>
#include "chess.h"

void input_init()
{
	return;
}

int input_await()
{
	int continue_flag = 0;
	char *input_line = readline("");
	if (input_line != NULL) {
		continue_flag = (strcmp(input_line, "quit") != 0);
		free(input_line);
	}
	return continue_flag;
}


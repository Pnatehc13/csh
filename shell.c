#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>




char** tokenizer(char* cmd,int* len)
{
	// to divide into stings 
	// to be used for execution later
	char* temp = strdup(cmd);
	char *token = strtok(temp," \n");		
	char **tokenList = NULL;
	int count = 0;
	while(token!=NULL)
	{
		tokenList = realloc(tokenList, sizeof(char *)*(count+1));
		tokenList[count++] = token;
		token = strtok(NULL," \n");
	}
	tokenList = realloc(tokenList, sizeof(char *)*(count+1));
	tokenList[count] = NULL;
	*len = count;
	return tokenList;	
}

void execCmd(char** tL, int len)
{
// take and check first word -> in a switch case -> then we can continue 
// using if-else -> simpler implementation (later comes headache)
	if(strcmp(tL[0],"echo") == 0)
	{
		for(int i =1; i < len ;i++)printf("%s ",tL[i]);
	}
	else if(strcmp(tL[0], "help" ) == 0)
	{
		printf("Commands:\n1.echo - can be used to print to screen!\n2.cd - Change Directory");
	}
	else if(strcmp(tL[0],"cd")==0)
	{
		if(len < 2)fprintf(stderr,"Expected arguments!");
		else
		{
			if(chdir(tL[1])!=0)
				perror("cd Failed!");
		}
	}
	else 
	{
		pid_t pid = fork();
		if(pid<0)printf("Fork failed!");
		else if(pid == 0)
		{
			execvp(tL[0],tL);
			perror("Execution Failed!");
			exit(1);
		}
		else wait(NULL);
	}
}

int main()
{	 
	do
	{
		char *cmd = NULL;
		size_t size = 0;
		ssize_t chars;
		printf("$> ");
		chars = getline(&cmd,&size,stdin);
		if(chars == -1)printf("Error");
		int len;
		char **tokenList = tokenizer(cmd,&len);
		execCmd(tokenList,len);
		free(tokenList);
		free(cmd);
	}while(1);

}



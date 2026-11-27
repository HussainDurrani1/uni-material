#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(){
	int fd[2];
	char buffer[100];
	//char *buffer[100];
	
	if (pipe(fd) == -1){
		perror("fd");
		exit(1);
	}

	pid_t pid = fork();

	if (pid < 0){
		perror("fork");
		exit(1);
	}

	if (pid == 0){
		// Child Process writes:
		close(fd[0]);
		write(fd[1], "I love Operating Systems.\n", 26);
		close(fd[1]);
	}
	else {
		// Parent Process reads:
		close(fd[1]);
		wait(NULL);
		int n = read(fd[0], buffer, sizeof(buffer));
		close(fd[0]);
		if (n > 0){
			buffer[n] = '\0';
			printf("The Output is: %s", buffer);
			//write(1, buffer, n);
		}
		//exit(0);
	}

	return 0;
}

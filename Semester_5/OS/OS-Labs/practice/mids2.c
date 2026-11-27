#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <fcntl.h>
#include <string.h>
#include <pthread.h>

// ls /home/hussaindurrani617/Documents/uni-material/Semester_5/OS/OS-Labs/practice| wc -l
int main(){
        int fd[2];
        char buffer[100];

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
		dup2(fd[1], 1);
                close(fd[1]);
		
		execlp("ls", "ls", "/home/hussaindurrani617/Documents/uni-material/Semester_5/OS/OS-Labs/practice", NULL);

		perror("exec ls");
		exit(1);
        }
        else {
                // Parent Process reads:
                close(fd[1]);
                wait(NULL);
		dup2(fd[0], 0);
                close(fd[0]);

		execlp("wc", "wc", "-l", NULL);
        	
		perror("exec wc");
		exit(1);
	}

        return 0;
}

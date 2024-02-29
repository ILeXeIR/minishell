

#include <unistd.h>
#include <stdio.h>
#include <signal.h>
#include <string.h>
#include "../../gnl/get_next_line.h"
#include "../minishell.h"
#include <sys/types.h>
#include <sys/wait.h>

int	g_signal;

void handler(int signum)
{
    // printf("Signal %d received in  %d\n", signum, getpid());
	// write(0, "\0", 1);
	// printf("\nminishell>");
	g_signal = signum;
	char eof = -1;
}

int main(int argc, char *argv[], char *envp[])
{
	struct sigaction	ctrl_c;

	// pid_t parent = fork();
	memset(&ctrl_c, 0, sizeof(ctrl_c));
	ctrl_c.sa_handler = handler;

	if (sigaction(SIGINT, &ctrl_c, NULL) == -1)
	{
		perror("sigaction");
		return 1;
	}

	// if (parent)
	// {
		// printf("parent %d",  getpid());
		char *buf;
		while (1)
		{
			buf = get_next_line(0);
			if (buf == NULL)
				continue;
			if (ft_strncmp(buf, "exit", 4) == 0)
				return (printf("exit"), 1);
		}
	// 	wait(NULL);
	// }
	// else
	// {
	// 	while (1);
	// }

}

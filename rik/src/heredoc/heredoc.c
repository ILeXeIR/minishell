

#include <unistd.h>
#include <stdio.h>
#include <signal.h>
#include <string.h>
#include "gnl_minishell.h"
#include <sys/types.h>
#include <sys/wait.h>

int	g_signal;

void handler(int signum)
{
    // printf("Signal %d received in  %d\n", signum, getpid());
	// write(0, "\0", 1);
	// printf("\nminishell>");
	g_signal = signum;
}


/*
*/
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

	char *buf;
	char *total_buf;

	buf = malloc(sizeof(char));
	total_buf = malloc(sizeof(char));
	total_buf[0] = '\0';
	buf[0] = '\0';
	while (1)
	{
		buf = gnl_minishell(0);
		total_buf = ft_realloc(total_buf, ft_strlen(total_buf) + ft_strlen(buf) + 1);
		if (buf == NULL || total_buf == NULL)
			return (1);
		if (ft_strncmp(buf, "exit", 4) == 0)
			return (printf("exit"), 1);
		ft_strcat(total_buf, buf);
		// printf("totalbuf = %s", total_buf);
	}
}

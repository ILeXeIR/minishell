

#include <unistd.h>
#include <stdio.h>
#include <signal.h>
#include <string.h>

int	g_signal;

void handler(int signum)
{
    // printf("Signal %d received.\n", signum);
	g_signal = signum;
	char eof = -1;
}

int main(int argc, char *argv[], char *envp[])
{
	struct sigaction	ctrl_c;

	memset(&ctrl_c, 0, sizeof(ctrl_c));
	ctrl_c.sa_handler = handler;
	if (sigaction(SIGINT, &ctrl_c, NULL) == -1)
	{
		perror("sigaction");
		return 1;
	}
	

	while (1)
	{
		char retchr = getchar();
		if (retchr < 0)
		{
			break;
		}
		write(1, &retchr, 1);
	}

}




#include <sys/types.h>
#include <dirent.h>
#include <unistd.h>
#include <stdio.h>
#include <linux/limits.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/stat.h>
/*
	rl_replace_line, rl_redisplay, add_history,
	printf, malloc, free, write, access, open, read,

	close, fork, wait, waitpid, wait3, wait4, signal,
	sigaction, sigemptyset, sigaddset, kill, exit,

	getcwd, chdir, stat, lstat, fstat, unlink, execve,
	dup, dup2, pipe, opendir, readdir, closedir,
	strerror, perror, isatty, ttyname, ttyslot, ioctl,
	getenv, tcsetattr, tcgetattr, tgetent, tgetflag,
	tgetnum, tgetstr, tgoto, tputs
*/
int	main(int argc, char **argv)
{
	char			*current_dir_of_process;
	struct dirent	*dir_data;

	current_dir_of_process = (char *)malloc(sizeof(char) * PATH_MAX);
	if (!current_dir_of_process)
		return (1);
	printf("%s\n", getcwd(current_dir_of_process, PATH_MAX));
	if (!current_dir_of_process)
		return (printf("new exitcode = %s\n", strerror(errno)), 1);

	DIR *dir_stream = opendir(current_dir_of_process);
	chmod(current_dir_of_process, 0);
	dir_data = readdir(dir_stream);
	while (dir_data)
	{
		printf("%s %c\n", dir_data->d_name, dir_data->d_type);
		dir_data = readdir(dir_stream);
	}
	closedir(dir_stream);
	return (0);
}
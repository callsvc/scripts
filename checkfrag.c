#include <stdio.h>
#include <unistd.h>
int main(int argc, char **argv, char **envp) {
	if (argc < 2)
		return -1;

	char shell[200];
	snprintf(shell, 200, "find %s -type f -execdir sudo filefrag {} + | sort -k 2 -n", argv[1]);

	char * const check_args[] = {shell, NULL};
	execve("/bin/sh", check_args, envp);

}

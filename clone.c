#include <unistd.h>
int main(int argc, char **argv, char **envp) {
	if (argc < 2)
		return -1;

	char * const git_args[] = {"git", "clone", argv[1], NULL};
	execve("/bin/git", git_args, envp);

}

#include <unistd.h>
int main(int argc, char **argv, char **envp) {
	if (argc < 2)
		return -1;

	char * const val_args[] = {"valgrind", "-s", "--leak-check=full", "--vgdb-stop-at=startup", argv[1], NULL};
	execve("/bin/valgrind", val_args, envp);

}

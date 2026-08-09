#include <string.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main(int argc, char **argv) {
	if (argc < 2)
		return -1;

	if (access(argv[1], F_OK))
		return -1;


	int fd = open(argv[1], O_RDWR);

	struct stat file_stat;
	fstat(fd, &file_stat);

	int buffer[1024];
	memset(buffer, 0, 4096);

	for (size_t count = 0; count < 16; count++) {
		for (size_t i = 0; i < file_stat.st_size; i += 4096)
			pwrite(fd, buffer, 4096, i);
		memset(buffer, 0xFF, 4096);
	
		for (size_t i = 0; i < file_stat.st_size; i += 4096)
			pwrite(fd, buffer, 4096, i);


		int rngfd = open("/dev/urandom", O_RDONLY);
		read(rngfd, buffer, 4096);
		close(rngfd);

		for (size_t i = 0; i < count * 2; i++)
			for (size_t j = 0; j < file_stat.st_size; j += 4096)
				pwrite(fd, buffer, 4096, j);
		fdatasync(fd);
	}
	
	close(fd);
	unlink(argv[1]);
}

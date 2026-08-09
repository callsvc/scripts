#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <stdlib.h>

#include <ctype.h>
#include <dirent.h>
#include <fcntl.h>

const char * getprocname(const char * pid) {
	char buffer[100];
	static char name[100];
	sprintf(buffer, "/proc/%s/exe", pid);
	readlink(buffer, name, 100);
	return name;
}

int main(int argc, char **argv) {
	if (argc < 2)
		return -1;

	int fd = open(argv[1], O_RDONLY);
	if (!fd)
		return -1;

	char realpath[100];
	readlink("/proc/self/fd/3", realpath, sizeof(realpath));

	bool delete = true;
	DIR *procfs = opendir("/proc");
	for (struct dirent *rp = NULL; (rp = readdir(procfs)) && delete; ) {
		if (*rp->d_name == '.')
			continue;
		if (!isdigit(*rp->d_name))
			continue;
		if (strtoul(rp->d_name, NULL, 10) == getpid())
			continue;

		char fddir[100];
		sprintf(fddir, "/proc/%s/fd/", rp->d_name);
	
		DIR *rpdir = opendir(fddir);
		if (!rpdir)
			continue;
		for (struct dirent *fdrp = NULL; (fdrp = readdir(rpdir)); ) {
			if (*fdrp->d_name == '.')
				continue;
			const char * stdfiles[] = {"0", "1", "2"};

			size_t i;
			for (i = 0; i < 3; i++)
				if (strcmp(fdrp->d_name, stdfiles[i]) == 0)
					break;
			if (i != 3)
				continue;
			char filename[100];
			strcat(fddir, fdrp->d_name);

			size_t count;
			if ((count = readlink(fddir, filename, sizeof(filename))) == -1)
				fprintf(stderr, "%s\n", strerror(errno));
			filename[count] = '\0';
#if 0
			if (strtoul(rp->d_name, NULL, 10) > 28000)
				printf("%s ", fddir);			
#endif
			delete = strcmp(realpath, filename) != 0;
			if (!delete)
				fprintf(stderr, "file %s is still open by process %s, deletion canceled\n", realpath, getprocname(rp->d_name));
			
			*(strrchr(fddir, '/') + 1) = '\0';
		}
		closedir(rpdir);
	}
	closedir(procfs);
	puts("");

	close(fd);
	if (!delete)
		return -1;

	
	char * const eraser_list[] = {"eraser", realpath, NULL};
	execve("/usr/local/bin/eraser", eraser_list, NULL);
	puts("Done");
}

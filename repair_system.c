#include <stdio.h>
#include <stdlib.h>
void exec(const char * cmd_) {
	char buffer[4096];
	FILE *process_handle = popen(cmd_, "r");
	if (!process_handle)
		return;
	while (fgets(buffer, sizeof(buffer), process_handle) != NULL) {
		printf("%s", buffer);
	}
	pclose(process_handle);
}

int main() {
	exec("flatpak repair");
	exec("sudo pacman -Syu");
	exec("sudo pacman -Rns $(pacman -Qdtq)");
	exec("sudo rm /var/cache/pacman/pkg/*");
}

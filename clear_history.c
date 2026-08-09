#include <unistd.h>
int main() {
	unlink(".local/share/fish/fish_history");
}

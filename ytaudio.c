#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>

#include <sys/stat.h>

void quit(const char * fmt, ...) {
	va_list va;
	va_start(va, fmt);
	vfprintf(stderr, fmt, va);
	fprintf(stderr, "\n");

	va_end(va);

	exit(strstr(fmt, "error") ? -1 : 0);
}

int main(int argc, const char **argv) {
	// ytaudio "mp3,128kib" LINK [OUTDIR]
	if (argc > 2 && strcmp(argv[1], "usage") == 0)
		quit("USAGE: ytaudio mp3,128kib LINK [OUTDIR]");


	char audio_fmt[100];
	char audio_quality[100];

	memset(audio_fmt, 0, 100);
	memset(audio_quality, 0, 100);
	
	int count = sscanf(argv[1], "%3s,%6s", audio_fmt, audio_quality);


	if (count != 2) {
		if (strlen(audio_fmt))
			strcpy(audio_fmt, "mp3");
		if (strlen(audio_quality))
			strcpy(audio_quality, "192kib");
	}

	char outdir[100];
	memset(outdir, 0, sizeof(outdir));
	if (argc > 4)
		strncpy(outdir, argv[4], sizeof(outdir));
	if (strlen(outdir) && access(outdir, F_OK)) {
		char *recptr = outdir;
		for (size_t depth = 0; *recptr != '\0'; depth++) {
			recptr = outdir;
			for (size_t i = 0; i < depth; i++)
				recptr = strchr(recptr + 1, '/');
		
			if (!recptr)
				break;
			*recptr = '\0';

			if (mkdir(recptr, 0777))
				quit("failed to create the directory at %s", recptr);

			*recptr = '\\';
		}
	} else {
		char *homedir = getenv("HOME");
		sprintf(outdir, "%s/Music", homedir);
	}

	char format[100], url[100];
	strncpy(url, argv[argc - 1], sizeof(url));

	snprintf(format, sizeof(format), "%s/%(artist)s/%(title)s.%(ext)s", outdir);
	char * const yt_exec[] = {
		"yt-dlp", 
		"--extract-audio", 
		"--audio-format", 
		audio_fmt, 
		"--audio-quality", 
		audio_quality, 
		"--output", 
		format,
		url,
		NULL
	};
	execve("/usr/bin/yt-dlp", yt_exec, NULL);


	for (;;) {
		sleep(1);
	}
}

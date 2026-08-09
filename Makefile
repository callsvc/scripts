all: arm64_disas rm_file ytaudio clone valgrind_gdb safe_rm clear_history repair_system checkfrag

arm64_disas: arm64_disas.c
	gcc -O3 -lcapstone -o $@ $^

rm_file: rm_file.c
	gcc -O3 -o $@ $^

ytaudio: ytaudio.c
	gcc -O3 -o $@ $^

clone: clone.c
	gcc -O3 -o $@ $^

valgrind_gdb: valgrind_gdb.c
	gcc -O3 -o $@ $^

safe_rm: safe_rm.c
	gcc -O3 -o $@ $^

clear_history: clear_history.c
	gcc -O3 -o $@ $^

repair_system: repair_system.c
	gcc -O3 -o $@ $^

checkfrag: checkfrag.c
	gcc -O3 -o $@ $^

install: arm64_disas rm_file ytaudio clone valgrind_gdb safe_rm clear_history repair_system checkfrag
	cp arm64_disas /usr/local/bin
	cp rm_file /usr/local/bin
	cp ytaudio /usr/local/bin
	cp clone /usr/local/bin
	cp valgrind_gdb /usr/local/bin
	cp safe_rm /usr/local/bin
	cp clear_history /usr/local/bin
	cp repair_system /usr/local/bin
	cp checkfrag /usr/local/bin

clean:
	rm arm64_disas rm_file ytaudio clone valgrind_gdb safe_rm clear_history repair_system checkfrag

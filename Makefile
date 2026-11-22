program.exe: output.o runtime.o
	gcc output.o runtime.o -o program.exe

output.o: output.ll
	llc -filetype=obj output.ll -o output.o

runtime.o: runtime.c
	gcc -c runtime.c -o runtime.o

clean:
	rm -f output.o runtime.o program.exe
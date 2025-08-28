observe: observer.c prog
	clang observer.c -o observer

prog: prog.c
	clang prog.c -o prog

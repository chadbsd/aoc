all: d1 d2

d1: d1.p1 d1.p2
d1.p1: d1.c helper.c
	cc -o $@ -DPART1 d1.c helper.c
d1.p2: d1.c helper.c
	cc -o $@ -DPART2 d1.c helper.c
d2: d2.p1 d2.p2
d2.p1: d2.c helper.c
	cc -o $@ -O3 -march=native -DPART1 d2.c helper.c
d2.p2: d2.c helper.c
	cc -o $@ -O3 -march=native -DPART2 d2.c helper.c

clean:
	rm -f d1.p1 d1.p2 d2.p1 d2.p2

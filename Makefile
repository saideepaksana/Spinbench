CC = g++
CFLAGS = -g
TARGETS = Assgn2Src-cs23btech11055TAS Assgn2Src-cs23btech11055CAS Assgn2Src-cs23btech11055boundedCAS Assgn2Src-cs23btech11055sequential

all: $(TARGETS)

Assgn2Src-cs23btech11055TAS: Assgn2Src-cs23btech11055TAS.cpp
	$(CC) $(CFLAGS) Assgn2Src-cs23btech11055TAS.cpp -o Assgn2Src-cs23btech11055TAS

Assgn2Src-cs23btech11055CAS: Assgn2Src-cs23btech11055CAS.cpp
	$(CC) $(CFLAGS) Assgn2Src-cs23btech11055CAS.cpp -o Assgn2Src-cs23btech11055CAS

Assgn2Src-cs23btech11055boundedCAS: Assgn2Src-cs23btech11055boundedCAS.cpp
	$(CC) $(CFLAGS) Assgn2Src-cs23btech11055boundedCAS.cpp -o Assgn2Src-cs23btech11055boundedCAS

Assgn2Src-cs23btech11055sequential: Assgn2Src-cs23btech11055sequential.cpp
	$(CC) $(CFLAGS) Assgn2Src-cs23btech11055sequential.cpp -o Assgn2Src-cs23btech11055sequential

clean:
	rm -f $(TARGETS)
bin/testTableEntry: 
	testTableEntry.cpp TableEntry.h
	if not exist bin mkdir bin
	g++ -o bin/testTableEntry testTableEntry.cpp

clean:
	del /Q *.o *.gch 2>NUL
	if exist bin rmdir /S /Q bin
	if exist -p rmdir /S /Q -p

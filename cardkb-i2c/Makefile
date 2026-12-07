CC = gcc
CFLAGS = -Wall -O2 -g -I../include
LFLAGS =

all:	cardkb

../lib/i2c_lib.o:	../lib/i2c_lib.c ../include/i2c_lib.h
	cd ../lib && make

../lib/graphics_lib.o:	../lib/i2c_lib.c ../include/graphics_lib.h
	cd ../lib && make

####

cardkb:	cardkb.o ../lib/i2c_lib.o ../lib/graphics_lib.o
	$(CC) $(LFLASG) -o cardkb cardkb.o \
			../lib/i2c_lib.o ../lib/graphics_lib.o -lm

cardkb.o:	cardkb.c cardkb.h ../include/i2c_lib.h ../include/graphics_lib.h
	$(CC) $(CFLAGS) -c cardkb.c


####

clean:	
	rm -f *~ *.o \
		cardkb 


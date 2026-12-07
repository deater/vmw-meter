CC = gcc
CFLAGS = -Wall -O2 -g -I../include
LFLAGS =

all:	htu21df

../lib/i2c_lib.o:	../lib/i2c_lib.c ../include/i2c_lib.h
	cd ../lib && make

../lib/graphics_lib.o:	../lib/i2c_lib.c ../include/graphics_lib.h
	cd ../lib && make

####

htu21df:	htu21df.o ../lib/i2c_lib.o ../lib/graphics_lib.o
	$(CC) $(LFLASG) -o htu21df htu21df.o \
			../lib/i2c_lib.o ../lib/graphics_lib.o -lm

htu21df.o:	htu21df.c ../include/i2c_lib.h ../include/graphics_lib.h
	$(CC) $(CFLAGS) -c htu21df.c


####

clean:	
	rm -f *~ *.o \
		htu21df 


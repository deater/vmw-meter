/* Code to read the i2c htu21df Temperature/Humidity sensor */

/* Based loosely on the adafruit code */

#define HTU21DF_I2CADDR		0x40	// HTU21DF I2C address

#define HTU21DF_READTEMP	0xE3	// Read Temperature
#define HTU21DF_READHUM		0xE5	// Read Humidity
#define HTU21DF_WRITEREG	0xE6	// Write Register
#define HTU21DF_READREG		0xE7	// Read Register
#define HTU21DF_RESET		0xFE	// Reset

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>
#include <errno.h>
#include <string.h>

#include <math.h>

#include <sys/time.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>

#include "i2c_lib.h"

static double c_to_f(double c) {

	return ((9.0/5.0)*c)+32;

}

static float read_temperature(int i2c_fd) {

	uint8_t buffer[17];
	float temperature;
	uint16_t temp;

	buffer[0] = HTU21DF_READTEMP;
	if ( (write(i2c_fd, &buffer, 1)) !=1) {
		fprintf(stderr,"Error setting temp reg!\n");
		return NAN;
	}

	/* wait 50ms */
	usleep(50000);

	if ( (read(i2c_fd, &buffer, 3)) !=3) {
		fprintf(stderr,"Error reading temp!\n");
		return NAN;
       	}

	/* 16-bits of data, last two are status bits */

	temp = buffer[0];
	temp<<=8;
	temp|=buffer[1]&(0xfc);

	/* third byte is the CRC, which we ignore? */

	temperature=temp;
	temperature*=175.72f;
	temperature/= 65536.0f;
	temperature-=46.85f;

	return temperature;
}

/* returns in % */
static float read_humidity(int i2c_fd) {

	uint8_t buffer[17];
	float humidity;
	uint16_t temp;

	buffer[0] = HTU21DF_READHUM;
	if ( (write(i2c_fd, &buffer, 1)) !=1) {
		fprintf(stderr,"Error setting humidity reg!\n");
		return NAN;
	}

	/* wait 50ms */
	usleep(50000);

	if ( (read(i2c_fd, &buffer, 3)) !=3) {
		fprintf(stderr,"Error reading humidity!\n");
		return NAN;
       	}

	/* 16-bits of data, last two are status bits */

	temp = buffer[0];
	temp<<=8;
	temp|=buffer[1]&(0xfc);

	/* third byte is the CRC, which we ignore? */

	humidity=temp;
	humidity*=125.0f;
	humidity/= 65536.0f;
	humidity-=6.0f;

	return humidity;
}



int main(int argc, char **argv) {

	signed int result;

	float humidity,temperature;


	int i2c_fd;
	unsigned char buffer[16];

	struct timeval start_time; // now_time;

	gettimeofday(&start_time, NULL);

	i2c_fd=init_i2c("/dev/i2c-1");
	if (i2c_fd < 0) {
		fprintf(stderr,"Error opening device!\n");
		return -1;
	}

	/****************/
	/* Init HTU21DF */
	/****************/
	if (ioctl(i2c_fd, I2C_SLAVE, HTU21DF_I2CADDR) < 0) {
		fprintf(stderr,"Error setting i2c address %x\n",
			HTU21DF_I2CADDR);
		return -1;
	}

	/* reset */
	buffer[0] = HTU21DF_RESET;
	result=write(i2c_fd, &buffer, 1);
	if ( result !=1) {
		fprintf(stderr,"Error writing: %d! (%s)\n",
			result,strerror(errno));
		return -1;
	}

	usleep(15000); // 15ms delay

	/* read status */

	buffer[0] = HTU21DF_READREG;
	if ( (write(i2c_fd, &buffer, 1)) !=1) {
		fprintf(stderr,"Error writing!\n");
//		return -1;
	}

	/* read a byte, should be 2 */
        if ( (read(i2c_fd, &buffer, 1)) !=1) {
       	        fprintf(stderr,"Error reading\n");
               	return -1;
       	}

	if (buffer[0]!=2) {
		fprintf(stderr,"Error!  After reset should read 2! "
				"got %d instead!\n",buffer[0]);
		return -1;
	}

	while(1) {

		temperature=read_temperature(i2c_fd);
		humidity=read_humidity(i2c_fd);

		printf("Temperature: %.2lfC, %.2lfF\n",
			temperature,c_to_f(temperature));

		printf("Humidity: %f%%\n",humidity);
		printf("\n");

		sleep(1);
	}

	return result;
}


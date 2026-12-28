/* An event is a change of state, and not a "roll"
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sys/time.h>

#define SETSEED 5 /*  if -DUNPREDRA is not fed in */
#define MX 20
#define NLOOPS 20

int main(int argc, char *argv[])
{
	if(argc!=3) {
		printf("Error. Pls supply 2 arguments 1) Fraction of total rools to be 1's. 2) totoal number of rolls.\n");
		exit(EXIT_FAILURE);
	}

    float frac=atof(argv[1]); // fraction of total rolls for which 1 wil occur. 0 otherwise.
    unsigned trolls=atoi(argv[2]); // fraction of total rolls for which 1 will occur. 0 otherwise.

    // REPROSEQ stands for reproducible sequence. If 1, hen same sequence is always used.
    unsigned tseed;
#ifndef REPROSEQ
    struct timeval tnow;
    gettimeofday(&tnow, NULL);
    /*  use the five last digits of the current microsecond reading to generate a seed */
    tseed=(unsigned)((tnow.tv_usec/100000.0 - tnow.tv_usec/100000)*RAND_MAX);
#else
    tseed=REPROSEQ;
#endif
    srand(tseed);

    printf("tseed=%u\n",tseed);

//    float lam = 1./40;
    /* 13000 earthquakes are recorded per year on average, let's work in minutes. 1440 minutes per day, 365 days in the year */
    float lam = 1./(365.*1440/13000);
    printf("lambda = %3.4f\n", lam); 
    int i=0;
    float ura; /*  variable to hold one uniform random variable 0-1 */
    float nxtime /* next time for event, starting from zero */;
    float twt=.0; /* total waiting time .. cumulative on the "next times" */

    while(1) { /* infinite loop to be broken out of */
        ura= 1. - (float)random()/(RAND_MAX+1L); /* because we don't want to have zero, ever, for the log function */
        nxtime= -logf(ura)/lam;
        twt += nxtime;
//        printf("wt=%.3f\n", wt); 
        i++;
// if(i >= NLOOPS)
        if(twt >= 365.*1440)
            break;
    }
    printf("total num earthquakes in this replicate year is %i\n", i); 
    return 0;
}

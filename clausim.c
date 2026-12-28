/* Loaded Die Casino - Hidden State Sequence Generator
 * Generates sequence of 0s (fair die) and 1s (loaded die)
 * State switches: 0->1 at rate lam01, 1->0 at rate lam10
 * Terminates when actual ratio converges to target ratio
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sys/time.h>

#define SETSEED 5
#define MAXROLLS 100000

int main(int argc, char *argv[])
{
#ifndef UNPREDRA
    struct timeval tnow;
    gettimeofday(&tnow, NULL);
    unsigned int tseed = (unsigned int)(tnow.tv_usec % RAND_MAX);
    srand(tseed);
#else
    srand(SETSEED);
#endif

    if(argc != 2) {
        printf("Usage: %s <target_pct_loaded>\n", argv[0]);
        printf("  target_pct_loaded: target percentage of loaded die (0-100)\n");
        exit(EXIT_FAILURE);
    }

    float tgt = atof(argv[1]);  /* tgt: target percentage for state 1 */
    
    if(tgt < 0 || tgt > 100) {
        printf("Error: target_pct must be in [0,100]\n");
        exit(EXIT_FAILURE);
    }

    /* Steady-state: p1 = lam01/(lam01+lam10) = tgt/100
     * Set lam01+lam10 = k (overall switch rate), solve for lam01, lam10
     * lam01 = k*tgt/100, lam10 = k*(100-tgt)/100 */
    float k = 0.05;  /* k: total switching rate (tune for desired run length) */
    float lam01 = k * tgt / 100.0;  /* lam01: rate for 0->1 transition */
    float lam10 = k * (100.0 - tgt) / 100.0;  /* lam10: rate for 1->0 transition */

    float tol = 0.5;  /* tol: convergence tolerance in percentage points */
    int minrolls = 200;  /* minrolls: minimum rolls before checking convergence */

    int *seq = malloc(MAXROLLS * sizeof(int));
    if(!seq) {
        printf("Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    int s = (rand() < RAND_MAX * tgt / 100) ? 1 : 0;  /* s: current state */
    int cnt1 = s;  /* cnt1: count of loaded die rolls */
    int n = 1;  /* n: current roll count */
    float u;  /* u: uniform random variable */
    int wt;  /* wt: waiting time to next switch */
    int nxt;  /* nxt: roll index of next switch */

    seq[0] = s;

    /* Generate initial waiting time based on current state */
    u = (float)rand() / RAND_MAX;
    wt = (int)(-log(u) / (s ? lam10 : lam01));
    if(wt < 1) wt = 1;  /* ensure at least 1 roll before switch */
    nxt = wt;

    while(n < MAXROLLS) {
        if(n >= nxt) {
            s = 1 - s;
            u = (float)rand() / RAND_MAX;
            wt = (int)(-log(u) / (s ? lam10 : lam01));
            if(wt < 1) wt = 1;
            nxt = n + wt;
        }
        seq[n] = s;
        cnt1 += s;
        n++;

        if(n >= minrolls) {
            float pct = 100.0 * cnt1 / n;
            if(fabs(pct - tgt) < tol)
                break;
        }
    }

    /* Output sequence */
    for(int i = 0; i < n; i++) {
        printf("%d", seq[i]);
        if((i + 1) % 80 == 0)
            printf("\n");
    }
    if(n % 80 != 0)
        printf("\n");

    float pct = 100.0 * cnt1 / n;
    printf("\nTarget: %.1f%%, Actual: %.1f%% (%d/%d loaded), Rolls: %d\n", 
           tgt, pct, cnt1, n, n);

    free(seq);
    return 0;
}

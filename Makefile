CC=gcc
DBGCFLAGS=-g -Wall
CFLAGS=-O2
EXES=durbx sim0 sim1 esim sim1a sim3 clausim clausimu
LIBS=-lm

durbx: durbx.c
	${CC} ${DBGCFLAGS} -o $@ $^

# simple state change simulator
sim0: sim0.c
	${CC} ${DBGCFLAGS} -o $@ $^ ${LIBS}

sim1: sim1.c
	${CC} ${DBGCFLAGS} -DUNPREDRA -o $@ $^ ${LIBS}

# pls get the sim prog sorted!
# r "for reproduce same sequence"
sim3r: sim3.c
	${CC} ${DBGCFLAGS} -DREPROSEQ -o $@ $^ ${LIBS}
sim3: sim3.c
	${CC} ${DBGCFLAGS} -o $@ $^ ${LIBS}
clausim: clausim.c
	${CC} ${DBGCFLAGS} -o $@ $^ ${LIBS}
# unpredictable ....
clausimu: clausim.c
	${CC} ${DBGCFLAGS} -DUNPREDRA -o $@ $^ ${LIBS}

# Generate loaded dice training/unknown symbols and states
genhmmda: genhmmda.c
	${CC} ${DBGCFLAGS} -DUNPREDRA -o $@ $^ ${LIBS}

# le's look at how functions behave shall we?
esim: esim.c
	${CC} ${DBGCFLAGS} -o $@ $^ ${LIBS}

.PHONY: clean

clean:
	rm -f ${EXES} vgcore.* core*

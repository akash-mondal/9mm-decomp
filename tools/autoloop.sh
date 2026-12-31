#!/bin/bash
# rounds of the translator, one after the other; every round reads the tools and headers of then. Only one loop at a time.
# auto.py: the queue; offq.py + bank.py: constructors, destructors and templates outside the queue; extra.py: counts what the source files produce besides; link.py; perm.py: search on near misses
exec 9>/dev/shm/9mm/autoloop.lock; flock -n 9 || { echo "runs already"; exit 1; }
cd ~/9mm-private/tools; L=/dev/shm/9mm/auto.log; P=~/9mm-private/venv/bin/python; X=/dev/shm/9mm/x1; mkdir -p $X
while [ ! -e ~/9mm-private/NOAUTO ]; do
 # first and with enough time: a run that is cut off writes no linked.json, and every header change starts it anew (31 December)
 LINKP=9 timeout 6000 $P link.py all 99999 > /dev/shm/9mm/linkall.new 2>&1 9>&-; mv /dev/shm/9mm/linkall.new /dev/shm/9mm/linkall.log
 $P auto.py round ${1:-100000} >> $L 2>&1 9>&-
 rm -f $X/offq.pkl; { timeout 1500 $P offq.py | tail -1; timeout 900 $P bank.py; } >> $L 2>&1 9>&-
 N=8 timeout 5400 $P extra.py > $X/extra.log 2>&1 9>&-; tail -2 $X/extra.log >> $L
 timeout 900 $P link.py commit >> $L 2>&1 9>&-; timeout 900 $P perm.py 300 >> $L 2>&1 9>&-; for i in $(seq 240); do [ -e ~/9mm-private/NOAUTO ] && break; sleep 10; done # pause: the worker needs the cores
done

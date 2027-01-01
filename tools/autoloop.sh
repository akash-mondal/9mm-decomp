#!/bin/bash
# rounds of the tools without AI. The full link run (hours of processor time, needed for publishing only) runs when ~/9mm-private/LINKRUN exists. perm.py has its own loop: grind.sh
exec 9>/dev/shm/9mm/autoloop.lock; flock -n 9 || { echo "runs already"; exit 1; }
cd ~/9mm-private/tools; L=/dev/shm/9mm/auto.log; P=~/9mm-private/venv/bin/python; X=/dev/shm/9mm/x1; mkdir -p $X
while [ ! -e ~/9mm-private/NOAUTO ]; do
 if [ -e ~/9mm-private/LINKRUN ]; then LINKP=9 timeout 6000 $P link.py all 99999 > /dev/shm/9mm/linkall.new 2>&1 9>&- && rm -f ~/9mm-private/LINKRUN; mv /dev/shm/9mm/linkall.new /dev/shm/9mm/linkall.log; timeout 900 $P link.py commit >> $L 2>&1 9>&-; fi
 $P auto.py round ${1:-100000} >> $L 2>&1 9>&-
 rm -f $X/offq.pkl; { timeout 1500 $P offq.py | tail -1; timeout 900 $P bank.py; } >> $L 2>&1 9>&-
 N=6 timeout 5400 $P extra.py > $X/extra.log 2>&1 9>&-; tail -2 $X/extra.log >> $L
 for i in $(seq 90); do [ -e ~/9mm-private/NOAUTO ] && break; sleep 10; done
done

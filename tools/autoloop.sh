#!/bin/bash
# rounds of the translator, one after the other; every round reads the tools and headers of then. Only one loop at a time.
exec 9>/dev/shm/9mm/autoloop.lock; flock -n 9 || { echo "runs already"; exit 1; }
cd ~/9mm-private/tools; L=/dev/shm/9mm/auto.log; P=~/9mm-private/venv/bin/python
while [ ! -e ~/9mm-private/NOAUTO ]; do $P auto.py round ${1:-100000} >> $L 2>&1 9>&-; timeout 1500 $P link.py all 99999 > /dev/shm/9mm/linkall.new 2>&1 9>&-; mv /dev/shm/9mm/linkall.new /dev/shm/9mm/linkall.log; timeout 900 $P link.py commit >> $L 2>&1 9>&-; timeout 900 $P perm.py 300 >> $L 2>&1 9>&-; sleep 2; done

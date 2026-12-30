#!/bin/bash
# keeper.sh: runs on the server beside the workers. Re-tests everything stored every 20 minutes.
cd ~/9mm-private/tools; L=/dev/shm/9mm/keeper.log; n=0
exec 8>/dev/shm/9mm/keeper.lock; flock -n 8 || exit 0
while [ ! -e ../STOP ]; do
  sleep 1200 8>&-
  echo "== audit $(date -u +%H:%M)" >>$L; nice -n 5 timeout 1500 python3 nine.py audit 2>&1 | cut -c1-400 >>$L
done

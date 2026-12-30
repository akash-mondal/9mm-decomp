#!/bin/bash
# keeper.sh: runs on the server beside the workers. Re-tests everything stored every 20 minutes, spends spare CPU on better test inputs.
cd ~/9mm-private/tools; L=/dev/shm/9mm/keeper.log; n=0
exec 8>/dev/shm/9mm/keeper.lock; flock -n 8 || exit 0
while [ ! -e ../STOP ]; do
  sleep 1200 8>&-
  echo "== audit $(date -u +%H:%M)" >>$L; nice -n 5 timeout 1500 python3 nine.py audit 2>&1 | cut -c1-400 >>$L
  if ! pgrep -f "^python3 pregen.py" >/dev/null; then n=$((n+1)); [ $n -le 6 ] && (nohup python3 pregen.py again $((3*n)) > /dev/shm/9mm/pregen.log 2>&1 8>&- &); fi
done

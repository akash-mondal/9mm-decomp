cd ~/9mm-private/tools && F="-m32 -static -no-pie -fno-pie -O2 -g -w"
gcc $F -o h h.c -lm & gcc $F -DOBJ=0x10000u -o h64 h.c -lm & gcc $F -DOBJ=0x80000u -DNOBJ=12 -DTSH=10 -o h512 h.c -lm & wait

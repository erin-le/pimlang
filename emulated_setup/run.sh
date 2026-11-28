
# PIM Emulation setup
numactl --cpunodebind=0 --membind=1 "./$1"

# local regular setup (fastest possible)
# numactl --cpunodebind=0 --membind=0 "./$1"

# remote PIM setup (node 1)
# numactl --cpunodebind=1 --membind=1 "./$1"



# kernel module playground

explore and play with linux kernel modules

## setup

use a virtual machine to not break your system.

install packages:
``` bash
ssh user@virtual-machine
sudo apt install rsync build-essential
sudo apt install linux-headers-$(uname -r)
```

## quick start

1. set `env.sh` acording to [`template-env.sh`](template-env.sh):

2. compile:
``` bash
./build.sh
```

3. monitor logs:
``` bash
tmux
    ctrl+x %
    ctrl+x o
sudo dmesg -W
    ctrl+x o
sudo insmod hello.ko
sudo rmmod hello
```

# References
- https://tldp.org/LDP/lkmpg/2.6/html/lkmpg.html#AEN567

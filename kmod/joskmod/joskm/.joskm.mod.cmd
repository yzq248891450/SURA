cmd_/home/dpdk/SDK/kmod/joskmod/joskm/joskm.mod := printf '%s\n'   joskm.o | awk '!x[$$0]++ { print("/home/dpdk/SDK/kmod/joskmod/joskm/"$$0) }' > /home/dpdk/SDK/kmod/joskmod/joskm/joskm.mod

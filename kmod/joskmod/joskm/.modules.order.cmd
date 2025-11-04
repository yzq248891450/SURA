cmd_/home/dpdk/SDK/kmod/joskmod/joskm/modules.order := {   echo /home/dpdk/SDK/kmod/joskmod/joskm/joskm.ko; :; } | awk '!x[$$0]++' - > /home/dpdk/SDK/kmod/joskmod/joskm/modules.order

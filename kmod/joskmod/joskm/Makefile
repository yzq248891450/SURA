CONFIG_JOSNETIF = m
TARGET := joskm
PWD = $(shell pwd)
UNAME = $(shell uname -r)
SRCBASE := $(PWD)
TOOLS_CC := gcc

include $(KCONFIG)
KERNELDIR = /lib/modules/$(UNAME)/build
#KERNELDIR = /lib/modules/5.4.55-generic/build

#EXTRA_CFLAGS += -Wall -Werror -DDBG_TEST
obj-$(CONFIG_JOSNETIF) += $(TARGET).o

ifneq ($(KERNELRELEASE),)
obj-$(CONFIG_JOSNETIF) += $(TARGET).o
else
default:tools
	$(MAKE) -C $(KERNELDIR) M=$(PWD) modules

clean:
	find . -name "*.o" -exec rm -f {} \;
	find . -name "*.cmd" -exec rm -f {} \;
	rm -rf .tmp_versions Module.symvers modules.order $(TARGET).ko $(TARGET).mod.c
	rm -rf joskmc
endif

tools:
	$(TOOLS_CC) -o joskmc joskmc.c

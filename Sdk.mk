#create by yuanzhq

include $(SG_PROJECT_AUTO_MK)

ifeq ($(RTE_SDK),)
$(error "Please define RTE_SDK environment variable")
endif

include $(RTE_SDK)/mk/rte.vars.mk

##########################################################
# lib info
LIB=$(SG_TARGET)
LIBABIVER := 1

SRCS-y := $(SG_CSRCS)
CFLAGS += $(SG_CFLAGS)
##########################################################

include $(RTE_SDK)/mk/rte.extlib.mk
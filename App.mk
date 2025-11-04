# create by yuanzhq at 2025-07-09

include $(SG_PROJECT_AUTO_MK)

APP= $(SG_TARGET)
SRCS-y := $(SG_CSRCS)

PKGCONF ?= pkg-config

ifneq ($(RTE_ENABLE),)
	export PKG_CONFIG_PATH=$(RTE_SDK)
	ifneq ($(shell $(PKGCONF) --exists libdpdk && echo 0),0)
	$(error "no installation of DPDK found")
	endif
endif

all: static
.PHONY: static
static: $(SG_BUILD_PATH)/$(APP)
	ln -sf $(SG_BUILD_PATH)/$(APP) $(SG_BUILD_PATH)/$(APP)-static

ifneq ($(RTE_ENABLE),)
	PC_FILE := $(shell $(PKGCONF) --path libdpdk 2>/dev/null)
	CFLAGS += -g $(shell $(PKGCONF) --cflags libdpdk)
endif

CFLAGS += $(SG_CFLAGS)

ifneq ($(RTE_ENABLE),)
	LDFLAGS_STATIC += $(shell $(PKGCONF) --static --libs libdpdk)
endif
LDFLAGS_STATIC += $(SG_LDLIBS)

ifeq ($(MAKECMDGOALS),static)
	# check for broken pkg-config
	ifeq ($(shell echo $(LDFLAGS_STATIC) | grep 'whole-archive.*l:lib.*no-whole-archive'),)
		$(warning "pkg-config output list does not contain drivers between 'whole-archive'/'no-whole-archive' flags.")
		$(error "Cannot generate statically-linked binaries with this version of pkg-config")
	endif
endif

CFLAGS += -DALLOW_EXPERIMENTAL_API

$(SG_BUILD_PATH)/$(APP): $(SRCS-y) Makefile $(PC_FILE) | $(SG_BUILD_PATH)
	$(CC) $(CFLAGS) $(SRCS-y) -o $@ $(LDFLAGS) $(LDFLAGS_STATIC)

$(SG_BUILD_PATH):
	$(info SG_BUILD_PATH = $(SG_BUILD_PATH))
	@mkdir -p "$(SG_BUILD_PATH)" 
	$(info SG_BUILD_PATH = $(SG_BUILD_PATH))

.PHONY: clean
clean:
	rm -f $(SG_BUILD_PATH)/$(APP) $(SG_BUILD_PATH)/$(APP)
	test -d $(SG_BUILD_PATH) && rm -rf $(SG_BUILD_PATH) || true

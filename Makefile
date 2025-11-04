#create by guozhilong

CC=gcc
RM=rm
MV=mv
CD=cd
CP=cp
AR=ar rcs

MAKE=make

ifeq ("$(SG_MK_ROOT)","")
	SG_MK_ROOT=$(shell pwd)
endif

SG_PROJECTS_NAME	= projects
SG_LIBS_NAME		= libs
SG_MODULES_NAME		= modules
SG_SCRIPTS_NAME		= scripts

SG_PROJECTS_PATH	= $(SG_MK_ROOT)/$(SG_PROJECTS_NAME)
SG_LIBS_PATH		= $(SG_MK_ROOT)/$(SG_LIBS_NAME)
SG_MODULES_PATH		= $(SG_MK_ROOT)/$(SG_MODULES_NAME)
SG_SCRIPTS_PATH		= $(SG_MK_ROOT)/$(SG_SCRIPTS_NAME)

SG_SDK_MKFILE		= $(SG_MK_ROOT)/Sdk.mk
SG_APP_MKFILE		= $(SG_MK_ROOT)/App.mk
SG_MKFILE			= $(SG_MK_ROOT)/Makefile

ifeq ($(svnno),)
	#获取SVN版本号
	SG_SVNVER=0
	SVNVER=$(shell svnversion -n | sed 's/M//')
	#T=$(shell echo $(SVNVER)|sed -e 's/[0-9]//g')
	ifeq ("$(shell echo $(SVNVER)|sed -e 's/[0-9]//g')","")
		SG_SVNVER=$(SVNVER)
	endif
else
	SG_SVNVER=$(svnno)
endif
#SG_CFLAGS+= -DSG_SVNVER=$(SG_SVNVER)

#获取CPU厂商
CPU_VENDOR=$(shell cat /proc/cpuinfo | grep vendor_id | head -1 | awk -F':' '{print $$2}' | sed 's/^[ \t]*//g' | sed 's/Genuine//g')
ifeq ($(CPU_VENDOR), Intel)
	SG_CPU_VENDOR="intel"
	SG_CFLAGS+= -DSG_CPU_INTEL
else ifeq ($(CPU_VENDOR), AuthenticAMD)
	SG_CPU_VENDOR="hygon"
	SG_CFLAGS+= -DSG_CPU_HYGON
else ifeq ($(CPU_VENDOR), Hygon)
	SG_CPU_VENDOR="hygon"
	SG_CFLAGS+= -DSG_CPU_HYGON
else
	$(error Unknown CPU vendor $(CPU_VENDOR))
endif

SG_CFLAGS+= -DSG_CPU_VENDOR=\"$(SG_CPU_VENDOR)\"

#判断编译类型
ifeq ($(ver), debug)
	SG_CFLAGS+= -W -Wall -O0 -ggdb3 -DSG_COMPILE_DEBUG -fopenmp
else ifeq ($(ver), odebug)
	SG_CFLAGS+= -W -Wall -O2 -ggdb3 -DSG_COMPILE_ODEBUG -fopenmp
else ifeq ($(ver), release)
	SG_CFLAGS+= -W -Wall -O2 -DNDEBUG -DSG_COMPILE_RELEASE -fopenmp
else ifeq ($(ver),)
	$(error No compile mode)
else
	$(error Unknown compile mode $(ver))
endif

#设置编译宏定义
SG_COMPILE_MODE	=$(ver)
SG_CFLAGS		+= -DSG_COMPILE_MODE=\"$(SG_COMPILE_MODE)\"

#设置工程相关变量
ifeq ($(p),)
	$(error No project)
endif

SG_PROJECT_NAME			= $(p)
SG_PROJECT_ROOT			= $(SG_PROJECTS_PATH)/$(SG_PROJECT_NAME)

SG_PROJECT_BASE_MK_NAME = base.mk
SG_PROJECT_DPDK_MK_NAME = dpdk.mk
SG_PROJECT_LIBS_MK_NAME	= libs.mk
SG_PROJECT_MODS_MK_NAME	= mods.mk
SG_PROJECT_AUTO_NAME	= auto
SG_PROJECT_BUILD_NAME	= build
SG_PROJECT_INSTALL_NAME	= install

SG_LIB_MK_NAME			= lib.mk
SG_MOD_MK_NAME			= mod.mk

SG_PROJECT_INSTALL_PATH	= $(SG_PROJECT_ROOT)/$(SG_PROJECT_INSTALL_NAME)
SG_PROJECT_BUILD_PATH	= $(SG_PROJECT_ROOT)/$(SG_PROJECT_BUILD_NAME)
SG_PROJECT_AUTO_PATH	= $(SG_PROJECT_ROOT)/$(SG_PROJECT_AUTO_NAME)
SG_PROJECT_BASE_MK		= $(SG_PROJECT_ROOT)/$(SG_PROJECT_BASE_MK_NAME)
SG_PROJECT_DPDK_MK		= $(SG_PROJECT_ROOT)/$(SG_PROJECT_DPDK_MK_NAME)
SG_PROJECT_LIBS_MK		= $(SG_PROJECT_ROOT)/$(SG_PROJECT_LIBS_MK_NAME)
SG_PROJECT_MODS_MK		= $(SG_PROJECT_ROOT)/$(SG_PROJECT_MODS_MK_NAME)

#私有的头文件目录列表
SG_PRIV_H_DIRS			=

#库的头文件目录列表
SG_LIB_H_DIRS			=

#模块的头文件目录列表
SG_MOD_H_DIRS			=

#C文件源码目录列表
SG_MOD_C_DIRS			=

#需要在Makefile中包含的H文件列表
SG_HSRCS				=

#链接参数
SG_LDLIBS				=

#目标名称
SG_TARGET_NAME			=

#编译生成的目标文件
SG_TARGET				=

#用于自动生成.h头文件的文件列表
SG_PROJECT_MACRO		=

#项目包含的库列表
SG_PROJECT_LIBS			=

#项目包含的模块列表
SG_PROJECT_MODS			=

#项目版本号
SG_VERSION				=

#引入标准名称的makefile
include $(SG_PROJECT_BASE_MK)
include $(SG_PROJECT_DPDK_MK)
include $(SG_PROJECT_LIBS_MK)
include $(SG_PROJECT_MODS_MK)

#检查SG_TARGET_NAME是否被设置
ifeq ($(SG_TARGET_NAME),)
	$(error No target name)
endif

#检查SG_MAKE_MODE的设置
ifeq ($(SG_MAKE_MODE),SDK)
	SG_MAKEFILE = $(SG_SDK_MKFILE)
	SG_TARGET=$(SG_TARGET_NAME)-$(SG_CPU_VENDOR)-$(SG_COMPILE_MODE).a
else ifeq ($(SG_MAKE_MODE),APP)
	SG_MAKEFILE = $(SG_APP_MKFILE)
	SG_TARGET=$(SG_TARGET_NAME)-$(SG_CPU_VENDOR)-$(SG_COMPILE_MODE)
else
	$(error Unknown make mode [$(SG_MAKE_MODE)])
endif

ifeq ($(SG_VERSION),)
	SG_CFLAGS+= -DSG_VERSION=\"$(SG_VERSION)\"
endif

#设置SG_MAKE_MODE相关的宏定义
SG_CFLAGS+= -DSG_MAKE_$(SG_MAKE_MODE)
SG_CFLAGS+= -DSG_MAKE_MODE=\"$(SG_MAKE_MODE)\"

#设置自动生成的Makefile和.h头文件信息
SG_PROJECT_AUTO_H_NAME	= $(SG_TARGET_NAME)_$(SG_CPU_VENDOR)_$(SG_COMPILE_MODE).h
SG_PROJECT_AUTO_MK_NAME	= $(SG_TARGET_NAME)_$(SG_CPU_VENDOR)_$(SG_COMPILE_MODE).mk

#自动生成的.h头文件
SG_PROJECT_AUTO_H		= $(SG_PROJECT_AUTO_PATH)/$(SG_PROJECT_AUTO_H_NAME)
#自动生成的Makefile文件
SG_PROJECT_AUTO_MK		= $(SG_PROJECT_AUTO_PATH)/$(SG_PROJECT_AUTO_MK_NAME)

#包含自动生成的.h头文件
SG_CFLAGS+= -include $(SG_PROJECT_AUTO_H)

#引入所有库描述信息
SG_LIB_MKS=$(foreach LIB,$(SG_PROJECT_LIBS),$(LIB)/$(SG_LIB_MK_NAME))
include $(SG_LIB_MKS)

#引入所有模块描述信息
SG_MOD_MKS=$(foreach MODULE,$(SG_PROJECT_MODS),$(MODULE)/$(SG_MOD_MK_NAME))
include $(SG_MOD_MKS)

#包含库描述信息和模块描述信息中指定的.h头文件
SG_CFLAGS		+= $(foreach FILE,$(SG_HSRCS),-include $(FILE))

#设置私有头文件目录
SG_CFLAGS		+= $(foreach DIR,$(SG_PRIV_H_DIRS),-I$(DIR))

#设置库头文件目录
SG_CFLAGS		+= $(foreach DIR,$(SG_LIB_H_DIRS),-I$(DIR))

#设置模块头文件目录
SG_CFLAGS		+= $(foreach DIR,$(SG_MOD_H_DIRS),-I$(DIR))

#搜索DPDK编译过程中生成的中间文件
OFILE=$(shell for DIR in $(SG_MOD_C_DIRS); do files+=`find $$DIR -name ".*.d"`; files+=" "; done; echo $$files;)
CFILE=$(shell for DIR in $(SG_MOD_C_DIRS); do files+=`find $$DIR -name ".*.cmd"`; files+=" "; done; echo $$files;)

#搜索指定模块的C代码目录，获取所有的.c文件
SG_CSRCS=$(shell for DIR in $(SG_MOD_C_DIRS); do files+=`find $$DIR -name "*.c"`; files+=" "; done; echo $$files;)
#将.c文件列表转换为.o文件列表
SG_COBJS=$(patsubst %.c,%.o,$(SG_CSRCS))

define CREATE_AUTO_MK
	@install -d $(SG_PROJECT_AUTO_PATH)
	@echo -ne "" > $(SG_PROJECT_AUTO_MK);
	@echo RTE_ENABLE="$(RTE_ENABLE)" >> $(SG_PROJECT_AUTO_MK)
	@echo RTE_SDK="$(RTE_SDK)" >> $(SG_PROJECT_AUTO_MK)
	@echo RTE_TARGET="$(RTE_TARGET)" >> $(SG_PROJECT_AUTO_MK)
	@echo SG_CSRCS="$(SG_CSRCS)" >> $(SG_PROJECT_AUTO_MK)
	@echo SG_CFLAGS="$(SG_CFLAGS)" >> $(SG_PROJECT_AUTO_MK)
	@echo SG_LDLIBS="$(SG_LDLIBS)" >> $(SG_PROJECT_AUTO_MK)
	@echo SG_TARGET="$(SG_TARGET)" >> $(SG_PROJECT_AUTO_MK)
	@echo SG_BUILD_PATH="$(SG_PROJECT_BUILD_PATH)" >> $(SG_PROJECT_AUTO_MK)
endef

define CREATE_AUTO_H
	@install -d $(SG_PROJECT_AUTO_PATH);
	@echo "#ifndef __SG_$(SG_TARGET_NAME)_AUTO_H__" > $(SG_PROJECT_AUTO_H);
	@echo "#define __SG_$(SG_TARGET_NAME)_AUTO_H__" >> $(SG_PROJECT_AUTO_H);
	@echo "#define SG_SVNVER \"$(SG_SVNVER)\"" >> $(SG_PROJECT_AUTO_H);
	@for file in $(SG_PROJECT_MACRO); do awk 'BEGIN{RS="\n";FS="=";}{if(!match($$1,"#")) print "#define "$$1" "$$2}' $$file >> $(SG_PROJECT_AUTO_H); done;
	@echo -e "#endif" >> $(SG_PROJECT_AUTO_H);
endef

define INSTALL
	@install -d $(SG_PROJECT_INSTALL_PATH);
	@if [ "$(SG_MAKE_MODE)" == "SDK" ]; then \
		$(CP) $(SG_SDK_MKFILE)	$(SG_PROJECT_INSTALL_PATH);\
		$(CP) $(SG_APP_MKFILE)	$(SG_PROJECT_INSTALL_PATH);\
		$(CP) $(SG_MKFILE)		$(SG_PROJECT_INSTALL_PATH);\
		INSTALL_LIBS_PATH=$(SG_PROJECT_INSTALL_PATH)/$(SG_LIBS_NAME);\
		INSTALL_MODS_PATH=$(SG_PROJECT_INSTALL_PATH)/$(SG_MODULES_NAME);\
		INSTALL_PROJ_PATH=$(SG_PROJECT_INSTALL_PATH)/$(SG_PROJECTS_NAME);\
		INSTALL_PROJ_NAME=app_templ;\
		INSTALL_MOD_NAME=mod_templ;\
		INSTALL_PROJ_LIBS_MK=$$INSTALL_PROJ_PATH/$$INSTALL_PROJ_NAME/$(SG_PROJECT_LIBS_MK_NAME);\
		install -d $$INSTALL_LIBS_PATH;\
		install -d $$INSTALL_MODS_PATH;\
		install -d $$INSTALL_PROJ_PATH;\
		$(CP) $(SG_MODULES_PATH)/$$INSTALL_MOD_NAME $$INSTALL_MODS_PATH -arP;\
		$(CP) $(SG_PROJECTS_PATH)/$$INSTALL_PROJ_NAME $$INSTALL_PROJ_PATH -arP;\
		echo 'SG_PROJECT_LIBS += $$(SG_LIBS_PATH)/$(SG_TARGET_NAME)' > $$INSTALL_PROJ_LIBS_MK;\
		cat $(SG_PROJECT_LIBS_MK) >> $$INSTALL_PROJ_LIBS_MK;\
		for LIB in $(SG_PROJECT_LIBS); \
		do \
			$(CP) -arP $$LIB $$INSTALL_LIBS_PATH;\
		done;\
		INSTALL_SDK_PATH=$$INSTALL_LIBS_PATH/$(SG_TARGET_NAME);\
		INSTALL_SDK_LIB_MK=$$INSTALL_SDK_PATH/$(SG_LIB_MK_NAME);\
		INSTALL_SDK_AUTO_PATH=$$INSTALL_SDK_PATH/$(SG_PROJECT_AUTO_NAME);\
		install -d $$INSTALL_SDK_PATH;\
		$(CP) $(SG_PROJECT_BUILD_PATH)/$(SG_TARGET) $$INSTALL_SDK_PATH/$(SG_TARGET) -a;\
		echo 'SG_LDLIBS+= --whole-archive $$(SG_LIBS_PATH)/$(SG_TARGET_NAME)/$(SG_TARGET_NAME)-$$(SG_CPU_VENDOR)-$$(SG_COMPILE_MODE).a --no-whole-archive' > $$INSTALL_SDK_LIB_MK;\
		for DIR in $(SG_MOD_H_DIRS);\
		do \
			NAME=`basename $$DIR`;\
			$(CP) -arP $$DIR $$INSTALL_SDK_PATH/;\
			echo 'SG_LIB_H_DIRS += $$(SG_LIBS_PATH)/$(SG_TARGET_NAME)/'"$$NAME" >> $$INSTALL_SDK_LIB_MK;\
		done; \
		install -d $$INSTALL_SDK_AUTO_PATH;\
		$(CP) $(SG_PROJECT_AUTO_H) $$INSTALL_SDK_AUTO_PATH -arP;\
		echo 'SG_HSRCS += $$(SG_LIBS_PATH)/$(SG_TARGET_NAME)/$(SG_PROJECT_AUTO_NAME)/$(SG_TARGET_NAME)_$$(SG_CPU_VENDOR)_$$(SG_COMPILE_MODE).h' >> $$INSTALL_SDK_LIB_MK;\
	elif [ "$(SG_MAKE_MODE)" == "APP" ]; then \
		$(CP) $(SG_PROJECT_BUILD_PATH)/$(SG_TARGET) $(SG_PROJECT_INSTALL_PATH);\
	fi;
endef

.PHONY:clean mclean clean_objs clean_install auto_create build install

all: build install

auto_create:
	@$(call CREATE_AUTO_H)
	@$(call CREATE_AUTO_MK)

build: auto_create
	@$(MAKE) -f $(SG_MAKEFILE)  all SG_PROJECT_AUTO_MK="$(SG_PROJECT_AUTO_MK)" O="$(SG_PROJECT_BUILD_PATH)"

install:
	@$(call INSTALL)

clean: mclean clean_objs clean_install

mclean:
	@$(call CREATE_AUTO_MK)
	@$(MAKE) -f $(SG_MAKEFILE) clean SG_PROJECT_AUTO_MK="$(SG_PROJECT_AUTO_MK)" O="$(SG_PROJECT_BUILD_PATH)"

oclean: mclean clean_objs

clean_objs:
	@$(RM) -f  $(SG_COBJS)
	@$(RM) -f  $(CFILE)
	@$(RM) -f  $(OFILE)
	@$(RM) -rf $(SG_PROJECT_AUTO_PATH)
	@$(RM) -rf $(SG_PROJECT_BUILD_PATH)

clean_install:
	@$(RM) -rf $(SG_PROJECT_INSTALL_PATH)

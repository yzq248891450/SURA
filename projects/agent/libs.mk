SG_PROJECT_LIBS += $(SG_LIBS_PATH)/libcurl
SG_PROJECT_LIBS += $(SG_LIBS_PATH)/libxml2

SG_LDLIBS += -L/usr/lib64 -lm -lstdc++ -lpthread -lz -lpcap -lsasl2

LAB ?= /mnt/d/CupheadProyecto/LabME
TARGET = BenchCPU
OBJS = cpu.o
LIBS = -llz4 -lpsppower -lpspdebug -lpspdisplay -lpspge
ifneq ($(filter 1 AV Wake,$(ME)),)
TARGET = BenchME
OBJS = dual.o mapper.o me-mist.o me-mist-kcall.o me-mist-utils.o
LIBS += -lpspkubridge
INCDIR = $(LAB)/include $(LAB)/mist
ifneq ($(filter AV Wake,$(ME)),)
TARGET = Bench$(ME)
OBJS := $(subst dual.o,$(ME).o,$(OBJS))
LIBS := -lpspgu -lpspaudio -lpspctrl $(LIBS)
endif
endif
CFLAGS = -O2 -G0 -Wall -fno-pic -ffunction-sections -fdata-sections
CXXFLAGS = -std=gnu++17 -fno-exceptions -fno-rtti
BUILD_PRX = 1
PSP_FW_VERSION = 660
PSPSDK := $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak
cpu.o: $(SRC)/main.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@
dual.o: $(SRC)/main.cpp
	$(CXX) $(CXXFLAGS) -DWITH_ME -c $< -o $@
AV.o Wake.o: $(SRC)/main.cpp $(SRC)/av.h
	$(CXX) $(CXXFLAGS) -DWITH_ME -DAV_TEST $(if $(filter Wake.o,$@),-DWAKE_TEST) -c $< -o $@
mapper.o: $(LAB)/core/me-core-mapping.c
	$(CC) $(CFLAGS) -c $< -o $@
me-mist%.o: $(LAB)/mist/me-mist%.c
	$(CC) $(CFLAGS) -DPRX_FREE=1 -c $< -o $@
me-mist.o: $(LAB)/mist/me-mist.c
	$(CC) $(CFLAGS) -DPRX_FREE=1 -c $< -o $@

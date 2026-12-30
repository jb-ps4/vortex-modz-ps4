DEBUG_FLAGS = -D__FINAL__=1
LOG_TYPE = -D__USE_PRINTF__
BUILD_TYPE = _final

ifeq ($(DEBUG),1)
    DEBUG_FLAGS = -D__FINAL__=0
    BUILD_TYPE = _debug
endif

TYPE := $(BUILD_TYPE)
FINAL := $(DEBUG_FLAGS)
REPO_ROOT := $(abspath ../..)
BUILD_FOLDER := $(REPO_ROOT)/bin/plugins
OUTPUT_PRX := $(notdir $(CURDIR))
TARGET := $(BUILD_FOLDER)/prx$(TYPE)/$(OUTPUT_PRX)
TARGET_ELF := $(BUILD_FOLDER)/elf$(TYPE)/$(OUTPUT_PRX)

LIBS := -lSceLibcInternal -lGoldHEN_Hook -lSceGnmDriver -lkernel -lSceSysmodule -lScePad
EXTRAFLAGS := $(DEBUG_FLAGS) $(LOG_TYPE) -fcolor-diagnostics -Wall -Wextra

TOOLCHAIN := $(OO_PS4_TOOLCHAIN)
GH_SDK := $(GOLDHEN_SDK)
PROJDIR := ./source
INTDIR := ./build
INCLUDEDIR := ./source/include

CFILES := $(wildcard $(PROJDIR)/*.c)
CPPFILES := $(wildcard $(PROJDIR)/*.cpp)
COBJS := $(patsubst $(PROJDIR)/%.c,$(INTDIR)/%.o,$(CFILES))
CPPOBJS := $(patsubst $(PROJDIR)/%.cpp,$(INTDIR)/%.o,$(CPPFILES))
OBJS := $(COBJS) $(CPPOBJS)

CFLAGS := $(FINAL) --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -c $(EXTRAFLAGS) -isysroot $(TOOLCHAIN) -isystem $(TOOLCHAIN)/include -I$(GH_SDK)/include -I$(INCLUDEDIR)
LDFLAGS := -m elf_x86_64 -pie --script $(TOOLCHAIN)/link.x -e _init --eh-frame-hdr -L$(TOOLCHAIN)/lib -L$(GH_SDK) $(LIBS)

CC := clang
CXX := clang++
LD := ld.lld

.PHONY: all clean
.DEFAULT_GOAL := all

all: $(TARGET)

$(INTDIR):
	mkdir -p $(INTDIR)

$(TARGET): $(INTDIR) $(OBJS)
	mkdir -p $(dir $(TARGET))
	mkdir -p $(dir $(TARGET_ELF))
	$(LD) $(GH_SDK)/build/crtprx.o $(OBJS) -o $(TARGET_ELF).elf $(LDFLAGS)
	$(TOOLCHAIN)/bin/linux/create-fself -in=$(TARGET_ELF).elf -out=$(TARGET_ELF).oelf --lib=$(TARGET).prx --paid 0x3800000000000011

$(INTDIR)/%.o: $(PROJDIR)/%.c | $(INTDIR)
	$(CC) $(CFLAGS) -I$(INCLUDEDIR) -o $@ $<

$(INTDIR)/%.o: $(PROJDIR)/%.cpp | $(INTDIR)
	$(CXX) $(FINAL) --target=x86_64-pc-freebsd12-elf -std=c++17 -fno-exceptions -fno-rtti -fno-threadsafe-statics -fPIC -funwind-tables -c $(EXTRAFLAGS) -isysroot $(TOOLCHAIN) -isystem $(TOOLCHAIN)/include -I$(GH_SDK)/include -I$(INCLUDEDIR) -o $@ $<

clean:
	rm -rf $(INTDIR) $(TARGET).prx $(TARGET_ELF).elf $(TARGET_ELF).oelf

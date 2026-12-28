JO_ENGINE_SRC_DIR = /tmp/joengine/jo_engine
COMPILER_DIR = /usr
CC = sh4-linux-gnu-gcc
LD = sh4-linux-gnu-ld
OBJCOPY = sh4-linux-gnu-objcopy
CFLAGS += -m2 -mb -O2 -Wall
LDFLAGS += -m shelf

SRCS = src/main.c

include $(JO_ENGINE_SRC_DIR)/jo_engine.mk

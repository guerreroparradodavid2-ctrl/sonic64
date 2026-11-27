BUILD_DIR=build
include $(N64_INST)/include/n64.mk

CFLAGS += -Wno-error
SRC = src/main.c
OBJS = $(SRC:%.c=$(BUILD_DIR)/%.o)

all: sonic64.z64

$(BUILD_DIR)/sonic64.elf: $(OBJS)

sonic64.z64: N64_ROM_TITLE = "SONIC64"

clean:
	rm -rf $(BUILD_DIR) *.z64

-include $(wildcard $(BUILD_DIR)/*.d)

.PHONY: all clean

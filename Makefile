CC = arm-none-eabi-gcc
BUILD_DIR = output
NWLINK = npx --yes -- nwlink@0.0.16
src = src/main.c src/geometry.c
CFLAGS = -std=c99 $(shell $(NWLINK) eadk-cflags) -Os -Wall -Wextra -fdata-sections -ffunction-sections
LDFLAGS = -Wl,--relocatable -nostartfiles --specs=nano.specs -Wl,-e,main -Wl,-u,eadk_app_name -Wl,-u,eadk_app_icon -Wl,-u,eadk_api_level -Wl,--gc-sections
.PHONY: all build clean
all: build
build: $(BUILD_DIR)/MATHS_PRO.nwa
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)
$(BUILD_DIR)/main.o: src/main.c src/geometry.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@
$(BUILD_DIR)/geometry.o: src/geometry.c src/geometry.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@
$(BUILD_DIR)/icon.o: src/icon.png | $(BUILD_DIR)
	$(NWLINK) png-icon-o $< $@
$(BUILD_DIR)/MATHS_PRO.nwa: $(BUILD_DIR)/main.o $(BUILD_DIR)/geometry.o $(BUILD_DIR)/icon.o
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -lm -o $@
clean:
	rm -rf $(BUILD_DIR)

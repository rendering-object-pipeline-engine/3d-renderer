CC       := gcc
CFLAGS   := -Wall -Werror -std=c17 -Iinclude
LIBS     := -lm -lSDL3

SRC_DIR := src
BUILD_DIR := build
BIN_DIR := bin

# Got some of this from here
# https://oneuptime.com/blog/post/2026-07-28-gnu-make-c-cpp-header-dependencies/view

MAINS = $(SRC_DIR)/main.c $(SRC_DIR)/matrix_main.c $(SRC_DIR)/sdl_main.c
MAIN_BINS = $(patsubst $(SRC_DIR)/%.c, $(BIN_DIR)/%, $(MAINS))
SOURCES := $(filter-out $(MAINS), $(wildcard $(SRC_DIR)/*.c))
OBJECTS := $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SOURCES))
DEPFILES := $(OBJECTS:.o=.d)


.PHONY: all
all: $(MAIN_BINS)

.PHONY: bear
bear: clean
	bear -- $(MAKE)

.PHONY: debug
debug:
	@echo "SOURCES"
	@echo $(SOURCES)
	@echo ""
	@echo "OBJECTS"
	@echo $(OBJECTS)
	@echo ""
	@echo "BINS"
	@echo $(MAIN_BINS)
	@echo ""
	@echo "DEPFILES"
	@echo $(DEPFILES)
	@echo ""

$(BIN_DIR)/%: $(BUILD_DIR)/%.o $(OBJECTS) | $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR) $(BIN_DIR)
	$(CC) $(CFLAGS) -MMD -MP -MF $(@:.o=.d) -MT $@ -c $< -o $@

-include $(DEPFILES)


$(BUILD_DIR):
	mkdir -p $@

$(BIN_DIR):
	mkdir -p $@

.PHONY: clean
clean:
	rm -rf $(BUILD_DIR) $(MAIN_BINS)

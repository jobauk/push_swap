CC := cc

NAME := push_swap
NAME_STEM := $(basename $(NAME))

SRC_DIR := ./src
BUILD_DIR := ./build
OUT_DIR := ./bin
LIB_DIR := ./lib

SRCS := $(shell find $(SRC_DIR) -name '*.c')
OBJS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))
DEBUG_OBJS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/debug/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)
DEBUG_DEPS := $(DEBUG_OBJS:.o=.d)

INC_DIRS := $(shell find $(SRC_DIR) -type d) $(wildcard $(LIB_DIR)/*/include) $(LIB_DIR)/libft
INC_FLAGS := $(addprefix -I,$(INC_DIRS))

LIBS := lib/libft/libft.a

CFLAGS := -Wall -Wextra -Werror -Wpedantic -MMD -MP $(INC_FLAGS)
LD_FLAGS := -fsanitize=address,undefined
DEBUG_CFLAGS := $(CFLAGS) \
	-g3 -O0 -fno-omit-frame-pointer \
	-fstrict-aliasing -Wcast-align \
	-Wconversion -Wsign-conversion \
	-Wshadow -Wundef \
	$(LD_FLAGS)

BIN := $(OUT_DIR)/$(NAME)
DEBUG_BIN := $(OUT_DIR)/$(NAME).dbg
	
UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S), Darwin)
	DEBUGGER := lldb
else
	DEBUGGER := gdb
endif

all: $(BIN)

run: $(BIN)
	$(BIN)
	
debug: $(DEBUG_BIN)

run-debug: $(DEBUG_BIN)
	$(DEBUGGER) $(DEBUG_BIN)

norm:
	@norminette $(SRCS)

$(BIN): $(OBJS) $(LIBS)
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LIBS)

$(DEBUG_BIN): $(DEBUG_OBJS) $(LIBS)
	mkdir -p $(dir $@)
	$(CC) $(DEBUG_CFLAGS) -o $@ $(DEBUG_OBJS) $(LIBS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/debug/%.o: $(SRC_DIR)/%.c
	mkdir -p $(dir $@)
	$(CC) $(DEBUG_CFLAGS) -c $< -o $@

$(LIBS):
	$(MAKE) -C $(dir $@)

clean:
	rm -rf $(BUILD_DIR)
	$(MAKE) -C ./$(dir $(LIBS)) clean

fclean: clean
	rm -rf $(OUT_DIR)
	rm -f ./$(LIBS)

re: fclean all

-include $(DEPS)

-include $(DEBUG_DEPS)

SRC_DIR   := src
BUILD_DIR := build
EXE 	  := drally
GCC_FLAGS := -g -MMD
DEFINES   := -DDR_MULTIPLAYER -DIPXNET -DDR_LETTERBOX #-DDR_CDCHECK
INCLUDES  := -I/usr/include/SDL2
FLAGS     ?= -O3
FLAGS     += -Werror -Wno-unused-result
LDFLAGS   := -lm -lSDL2 -lSDL2_net

SRCS := $(shell find $(SRC_DIR) -name '*.c')
OBJS := $(subst $(SRC_DIR), $(BUILD_DIR), $(SRCS:.c=.o))

all : $(OBJS) $(EXE)

$(EXE) : $(OBJS) | $(BUILD_DIR)
	@echo "------ Make $(EXE) ------"
	rm -f $(EXE)
	gcc $(GCC_FLAGS) -o $(EXE) $(OBJS) $(FLAGS) $(LDFLAGS)

$(BUILD_DIR)/%.o : $(SRC_DIR)/%.c | $(BUILD_DIR)
	@echo "------ Make $(@) ------"
	rm -f $@
	gcc $(GCC_FLAGS) -c -o $@ $< $(INCLUDES) $(FLAGS) $(DEFINES)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

-include $(BUILD_DIR)/*.d

clean:
	rm -rf $(BUILD_DIR)/*

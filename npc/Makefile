TOPNAME   = top
VERILATOR = verilator
BUILD_DIR = obj_dir

VSRCS = $(shell find vsrc -name "*.v" -o -name "*.sv")
CSRCS = $(shell find csrc -name "*.c" -o -name "*.cc" -o -name "*.cpp")

IMG ?=

all: sim

sim:
	$(call git_commit, "sim RTL") # DO NOT REMOVE THIS LINE!!!
	$(VERILATOR) -Wall --trace --cc $(VSRCS) --top-module $(TOPNAME) \
	  --exe $(CSRCS) -Mdir $(BUILD_DIR) -o sim
	$(MAKE) -C $(BUILD_DIR) -f V$(TOPNAME).mk

run: sim
	./$(BUILD_DIR)/sim $(IMG)

wave: sim
	./$(BUILD_DIR)/sim $(IMG)
	gtkwave wave.vcd

.PHONY: all sim run wave

include ../Makefile


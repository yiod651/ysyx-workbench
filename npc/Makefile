TOPNAME = top
VERILATOR = verilator
BUILD_DIR = obj_dir

VSRCS  = $(shell find vsrc -name "*.v" -o -name "*.sv")
CSRCS  = $(shell find csrc -name "*.c" -o -name "*.cc" -o -name "*.cpp")

all: sim

sim:
	$(call git_commit, "sim RTL") # DO NOT REMOVE THIS LINE!!!
	verilator -Wall --trace --cc vsrc/top.v --top-module top \
	  --exe csrc/main.cpp -Mdir obj_dir -o sim
	make -C obj_dir -f Vtop.mk
	./obj_dir/sim $(IMG)

wave: sim
	gtkwave wave.vcd

.PHONY: sim wave
include ../Makefile


# GDB commands for jump_and_share_ram
# Assumes a GDB server is running on localhost:3333 (e.g. ST-LINK gdb server or OpenOCD)

set pagination off
target remote localhost:3333
monitor reset halt
load
monitor reset init
continue

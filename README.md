# sources.mk - platform-specific source / include lists
# Edit these lists to match the files in your repo exactly.

# HOST sources (native)
SOURCES_HOST := main.c memory.c system_msp432p401r.c

# MSP432 sources (target) - include MSP432-specific files
SOURCES_MSP432 := main.c memory.c interrupts_msp432p401r_gcc.c \
                   startup_msp432p401r_gcc.c system_msp432p401r.c

# Include directories (use -I in Makefile)
INCLUDES_HOST := -I./include/common -I./include/CMSIS
INCLUDES_MSP432 := -I./include/common -I./include/msp432 -I./include/CMSIS

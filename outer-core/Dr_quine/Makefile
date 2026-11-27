DIR_C		?= C
DIR_ASM		?= ASM
DIR_BUILD	?= build

all:
	-$(MAKE) -C $(DIR_C)
	-$(MAKE) -C $(DIR_ASM)

%:
	-$(MAKE) -C $(DIR_C) "$@"
	-$(MAKE) -C $(DIR_ASM) "$@"
DIR_C		?= C
DIR_ASM		?= ASM
DIR_BUILD	?= build

all:
	@echo "---=== C ===---"
	-$(MAKE) -C $(DIR_C)
	@echo "---=== ASM ===---"
	-$(MAKE) -C $(DIR_ASM)

%:
	@echo "---=== C ===---"
	-$(MAKE) -C $(DIR_C) "$@"
	@echo "---=== ASM ===---"
	-$(MAKE) -C $(DIR_ASM) "$@"
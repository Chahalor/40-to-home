DIR_C		?= C
DIR_ASM		?= ASM
DIR_PY		?= Python
DIR_BUILD	?= build
MAKEFLAGS	+= --no-print-directory

all:
	@echo "---=== C ===---"
	-@$(MAKE) -C $(DIR_C)
	@echo "---=== ASM ===---"
	-@$(MAKE) -C $(DIR_ASM)
	@echo "---=== Python ===---"
	-@$(MAKE) -C $(DIR_PY)

re:
	$(MAKE) clean all

%:
	@echo "---=== C ===---"
	-@$(MAKE) -C $(DIR_C) "$@"
	@echo "---=== ASM ===---"
	-@$(MAKE) -C $(DIR_ASM) "$@"
	@echo "---=== Python ===---"
	-@$(MAKE) -C $(DIR_PY) "$@"

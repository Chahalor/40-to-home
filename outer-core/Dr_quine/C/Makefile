DIR_C		?= ../C
DIR_ASM		?= ../ASM
DIR_BUILD	?= ../build
SUFFIX		?= next.c
DIFF		?= diff --color --report-identical-files

all: colleen

$(DIR_BUILD):
	mkdir -p $(DIR_BUILD)

colleen: $(DIR_BUILD)
	cc -Werror -Wextra -Wall $(DIR_C)/Colleen.c -o $(DIR_BUILD)/colleen

check: check-colleen

check-colleen: colleen
	$(DIR_BUILD)/colleen > colleen-$(SUFFIX)
	$(DIFF) $(DIR_C)/Colleen.c colleen-$(SUFFIX)

clean:
	rm -rf $(DIR_BUILD) *-$(SUFFIX)
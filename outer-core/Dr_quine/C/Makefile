DIR_C		?= ../C
DIR_ASM		?= ../ASM
DIR_BUILD	?= ../build
SUFFIX		?= next.c
DIFF		?= diff --color --report-identical-files

all: colleen grace sully

$(DIR_BUILD):
	mkdir -p $(DIR_BUILD)

colleen: $(DIR_BUILD)
	cc -Werror -Wextra -Wall $(DIR_C)/Colleen.c -o $(DIR_BUILD)/colleen

grace:
	cc -Werror -Wextra -Wall $(DIR_C)/Grace_kid.c -o $(DIR_BUILD)/grace

sully:
	cc -Werror -Wextra -Wall $(DIR_C)/Sully_X.c -o $(DIR_BUILD)/sully

check: check-colleen check-grace check-sully

check-colleen: colleen
	$(DIR_BUILD)/colleen > colleen-$(SUFFIX)
	$(DIFF) $(DIR_C)/Colleen.c colleen-$(SUFFIX)

check-grace: grace
	$(DIR_BUILD)/grace > grace-$(SUFFIX)
	$(DIFF) $(DIR_C)/Grace_kid.c grace-$(SUFFIX)

check-sully: sully
	$(DIR_BUILD)/sully > sully-$(SUFFIX)
	$(DIFF) $(DIR_C)/Sully_X.c sully-$(SUFFIX)

clean:
	rm -rf $(DIR_BUILD) *-$(SUFFIX)
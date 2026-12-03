DIR_BUILD	?= ../build/ASM
SUFFIX		?= next.s
DIFF		?= sh -c 'diff --color "$$1" "$$2" && printf "Files %s and %s are \033[32midentical\033[0m\n" "$$1" "$$2" || { printf "Files %s and %s are \033[31mnot identical\033[0m\n" "$$1" "$$2"; exit 1; }' --
NASM		:= nasm
NASMFLAGS	:= -f elf64

_ := $(shell echo "---=== ASM ===---")

all: colleen grace sully

$(DIR_BUILD):
	mkdir -p $(DIR_BUILD)

colleen: $(DIR_BUILD)/colleen

$(DIR_BUILD)/colleen: $(DIR_BUILD)/Colleen.o
	$(CC) $< -o $@

$(DIR_BUILD)/Colleen.o: Colleen.s | $(DIR_BUILD)
	$(NASM) $(NASMFLAGS) $< -o $@

grace: $(DIR_BUILD)
	nasm -f elf64 Grace.s -o $(DIR_BUILD)/Grace.o
	cc $(DIR_BUILD)/Grace.o -o $(DIR_BUILD)/grace

sully: $(DIR_BUILD)
	nasm -f elf64 Sully.s -o $(DIR_BUILD)/Sully.o
	cc $(DIR_BUILD)/Sully.o -o $(DIR_BUILD)/Sully

check: check-colleen check-grace check-sully

check-colleen: colleen
	$(DIR_BUILD)/colleen > colleen-$(SUFFIX)
	@$(DIFF) Colleen.s colleen-$(SUFFIX)

check-grace: grace
	$(DIR_BUILD)/grace
	@$(DIFF) Grace.s Grace_kid.s

check-sully: sully
	@set -eu; \
	dir=$$(mktemp -d); \
	trap 'rm -rf "$$dir"' EXIT; \
	cp "Sully.s" "$$dir/Sully.s.orig"; \
	cd "$$dir"; \
	for count in -1 0 1 5 10; do \
		rm -f Sully Sully.o Sully.s Sully_*; \
		sed -E 's/^%define COUNT -?[0-9]+$$/%define COUNT '"$$count"'/' Sully.s.orig > Sully.s; \
		nasm -f elf64 -w+all -Werror Sully.s -o Sully.o; \
		gcc -Wall -Wextra -Werror Sully.o -o Sully; \
		timeout 30s ./Sully; \
		i=$$count; \
		while [ $$i -ge 0 ]; do \
			test -f "Sully_$$i.s"; \
			test -f "Sully_$$i.o"; \
			test -x "Sully_$$i"; \
			sed -E 's/^%define COUNT -?[0-9]+$$/%define COUNT '"$$i"'/' Sully.s \
				| diff -u - "Sully_$$i.s"; \
			i=$$((i - 1)); \
		done; \
		test "$$(find . -maxdepth 1 -name 'Sully_*' | wc -l)" \
			-eq "$$((3 * (count + 1)))"; \
		printf "[\033[32mOK\033[0m] Sully COUNT=%s\n" "$$count"; \
	done

clean:
	rm -rf $(DIR_BUILD) *-$(SUFFIX) *_kid.*

.PHONY: check-sully
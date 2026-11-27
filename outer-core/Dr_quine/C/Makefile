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

grace: $(DIR_BUILD)
	cc -Werror -Wextra -Wall $(DIR_C)/Grace_kid.c -o $(DIR_BUILD)/grace

sully: $(DIR_BUILD)
	cc -Werror -Wextra -Wall -g3 $(DIR_C)/Sully_X.c -o $(DIR_BUILD)/Sully

check: check-colleen check-grace check-sully

check-colleen: colleen
	$(DIR_BUILD)/colleen > colleen-$(SUFFIX)
	$(DIFF) $(DIR_C)/Colleen.c colleen-$(SUFFIX)

check-grace: grace
	$(DIR_BUILD)/grace > grace-$(SUFFIX)
	$(DIFF) $(DIR_C)/Grace_kid.c grace-$(SUFFIX)

check-sully: sully
	@set -eu; \
	dir=$$(mktemp -d); \
	trap 'rm -rf "$$dir"' EXIT; \
	cp "$(DIR_C)/Sully_X.c" "$$dir/Sully.c"; \
	cd "$$dir"; \
	for count in -1 0 1 5 10; do \
		rm -f Sully_*; \
		gcc -Wall -Wextra -Werror -DCOUNT=$$count Sully.c -o Sully; \
		timeout 30s ./Sully; \
		i=$$count; \
		while [ $$i -ge 0 ]; do \
			test -f "Sully_$$i.c"; \
			test -x "Sully_$$i"; \
			sed -E '/^#[[:space:]]*define[[:space:]]+COUNT[[:space:]]+/s/-?[0-9]+$$/'"$$((i - 1))"'/' Sully.c \
				| diff -u - "Sully_$$i.c"; \
			i=$$((i - 1)); \
		done; \
		test "$$(find . -maxdepth 1 -name 'Sully_*' | wc -l)" \
			-eq "$$((2 * (count + 1)))"; \
		echo "[OK] Sully COUNT=$$count"; \
	done
clean:
	rm -rf $(DIR_BUILD) *-$(SUFFIX)

.PHONY: check-sully
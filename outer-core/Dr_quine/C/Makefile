
DIR_BUILD	?= ../build/C
SUFFIX		?= next.c
DIFF		?= sh -c 'diff --color "$$1" "$$2" && printf "Files %s and %s are \033[32midentical\033[0m\n" "$$1" "$$2" || { printf "Files %s and %s are \033[31mnot identical\033[0m\n" "$$1" "$$2"; exit 1; }' --

_ := $(shell echo "---=== C ===---")

all: colleen grace sully

$(DIR_BUILD):
	mkdir -p $(DIR_BUILD)

colleen: $(DIR_BUILD)
	cc -Werror -Wextra -Wall Colleen.c -o $(DIR_BUILD)/colleen

grace: $(DIR_BUILD)
	cc -Werror -Wextra -Wall Grace.c -o $(DIR_BUILD)/grace

sully: $(DIR_BUILD)
	cc -Werror -Wextra -Wall -g3 Sully.c -o $(DIR_BUILD)/Sully

check: check-colleen check-grace check-sully

check-colleen: colleen
	$(DIR_BUILD)/colleen > colleen-$(SUFFIX)
	@$(DIFF) Colleen.c colleen-$(SUFFIX)

check-grace: grace
	$(DIR_BUILD)/grace
	@$(DIFF) Grace.c Grace_kid.c

check-sully: sully
	@set -eu; \
	dir=$$(mktemp -d); \
	trap 'rm -rf "$$dir"' EXIT; \
	cp "Sully.c" "$$dir/Sully.c"; \
	cd "$$dir"; \
	for count in -1 0 1 5 10; do \
		rm -f Sully Sully_*; \
		clang -Wall -Wextra -Werror -DCOUNT=$$count Sully.c -o Sully; \
		timeout 30s ./Sully; \
		i=$$count; \
		while [ $$i -ge 0 ]; do \
			test -f "Sully_$$i.c"; \
			test -x "Sully_$$i"; \
			sed -E 's/^(#[[:space:]]*define[[:space:]]+COUNT[[:space:]]+)-?[0-9]+$$/\1'"$$i"'/' Sully.c \
				| diff -u - "Sully_$$i.c"; \
			i=$$((i - 1)); \
		done; \
		test "$$(find . -maxdepth 1 -name 'Sully_*' | wc -l)" \
			-eq "$$((count >= 0 ? 2 * (count + 1) : 0))"; \
		printf "[\033[32mOK\033[0m] Sully COUNT=%s\n" "$$count"; \
	done

clean:
	rm -rf $(DIR_BUILD) *-$(SUFFIX) Grace_kid.c

.PHONY: check-sully
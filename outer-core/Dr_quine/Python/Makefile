DIR_BUILD	?= ../build
SUFFIX		?= next.s
DIFF		?= sh -c 'diff --color "$$1" "$$2" && printf "Files %s and %s are \033[32midentical\033[0m\n" "$$1" "$$2" || { printf "Files %s and %s are \033[31mnot identical\033[0m\n" "$$1" "$$2"; exit 1; }' --
PY			?= python3

_ := $(shell echo "---=== ASM ===---")

all:
	@echo "nothing to build in python"

colleen:
	@echo "nothing to build in python"

grace:
	@echo "nothing to build in python"

sully:
	@echo "nothing to build in python"

check: check-colleen check-grace check-sully

check-colleen:
	@$(PY) Colleen.py | $(DIFF) Colleen.py -

check-grace:
	$(PY) Grace.py
	@$(DIFF) Grace.py Grace_kid.py

check-sully:
	@set -eu; \
	dir=$$(mktemp -d); \
	trap 'rm -rf "$$dir"' EXIT; \
	cp "Sully.py" "$$dir/Sully.py.orig"; \
	cd "$$dir"; \
	for count in -1 0 1 5 10; do \
		rm -rf Sully.py Sully_* __pycache__; \
		sed -E 's/^i = -?[0-9]+$$/i = '"$$count"'/' Sully.py.orig > Sully.py; \
		timeout 30s $(PY) Sully.py; \
		i=$$((count - 1)); \
		while [ $$i -ge 0 ]; do \
			test -f "Sully_$$i.py"; \
			sed -E 's/^i = -?[0-9]+$$/i = '"$$i"'/' Sully.py \
				| diff -u - "Sully_$$i.py"; \
			i=$$((i - 1)); \
		done; \
		test "$$(find . -maxdepth 1 -name 'Sully_*' | wc -l)" \
			-eq "$$((count > 0 ? count : 0))"; \
		printf "[\033[32mOK\033[0m] Sully COUNT=%s\n" "$$count"; \
	done

clean:
	rm -rf $(DIR_BUILD) *-$(SUFFIX) *_kid.*

.PHONY: check-sully
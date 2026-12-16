NAME	= ft_otp
SRC		= ft_otp.py
KEYHEX	= key.hex
KEYFILE	= ft_otp.key
QRPNG	= qr.png
VENV	= .venv
PY		= $(VENV)/bin/python3
PKGS	= cryptography "qrcode[pil]"

all: $(NAME)

# the subject wants an executable named ft_otp: copy the script, pointing its shebang at the venv
$(NAME): $(SRC) | $(PY)
	sed '1s|^#!.*|#!$(abspath $(PY))|' $(SRC) > $(NAME)
	chmod +x $(NAME)

$(PY):
	python3 -m venv $(VENV)
	$(PY) -m pip install -q $(PKGS)

# oathtool and zbarimg need sudo: only report them, do not install
install: $(PY)
	@for t in oathtool zbarimg; do \
		command -v $$t > /dev/null || echo "missing $$t: sudo apt install oathtool zbar-tools"; \
	done

hexa:
	@openssl rand -hex 32 | tr -d '\n' > $(KEYHEX)

# compare ./ft_otp -k with the reference command $(1)
# shortcut: if the 30 s window flips between the two calls, retry once; enough for a manual check
define compare
	@for i in 1 2; do \
		mine=$$(./$(NAME) -k $(KEYFILE)); \
		ref=$$($(1)); \
		if [ "$$mine" = "$$ref" ]; then echo "OK   ft_otp=$$mine ref=$$ref"; exit 0; fi; \
	done; \
	echo "KO   ft_otp=$$mine ref=$$ref"; exit 1
endef

test: $(NAME) hexa
	@./$(NAME) -g $(KEYHEX)
	$(call compare,oathtool --totp $$(cat $(KEYHEX)))

# bonus: -q must write $(KEYFILE) and $(QRPNG); decode the QR and check its URI against oathtool
test_qr: $(NAME)
	@./$(NAME) -q > /dev/null
	@uri=$$(zbarimg --raw -q $(QRPNG)); \
	case "$$uri" in otpauth://totp/*\?*secret=*) echo "OK   uri=$$uri" ;; *) echo "KO   bad uri: $$uri"; exit 1 ;; esac
	$(call compare,oathtool --totp -b $$(zbarimg --raw -q $(QRPNG) | sed -n 's/.*[?&]secret=\([A-Z2-7]*\).*/\1/p'))

clean:
	rm -f $(KEYHEX) $(KEYFILE) $(QRPNG)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all install hexa test test_qr clean fclean re

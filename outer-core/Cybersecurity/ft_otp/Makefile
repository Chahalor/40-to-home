NAME	= ft_otp
SRC		= ft_otp.py
KEYHEX	= key.hex
KEYFILE	= ft_otp.key

all: hexa $(NAME)

# the subject wants an executable named ft_otp: copy the script and make it runnable
$(NAME): $(SRC)
	cp $(SRC) $(NAME)
	chmod +x $(NAME)

hexa:
	@openssl rand -hex 32 | tr -d '\n' > $(KEYHEX)

test: $(NAME) hexa
	@./$(NAME) -g $(KEYHEX)
	@# shortcut: if the 30 s window flips between the two calls, retry once; enough for a manual check
	@for i in 1 2; do \
		mine=$$(./$(NAME) -k $(KEYFILE)); \
		ref=$$(oathtool --totp $$(cat $(KEYHEX))); \
		if [ "$$mine" = "$$ref" ]; then echo "OK   ft_otp=$$mine oathtool=$$ref"; exit 0; fi; \
	done; \
	echo "KO   ft_otp=$$mine oathtool=$$ref"; exit 1

clean:
	rm -f $(KEYHEX) $(KEYFILE)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all hexa test clean fclean re

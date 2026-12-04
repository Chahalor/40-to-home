MAKEFLAGS		+= --no-print-directory

# ============================================================================ #
#                                   Config                                     #
# ============================================================================ #

CC				:= cc
CFLAGS			:= -Wall -Wextra -Werror -MMD -MP
RM				:= rm -rf

DIR_BUILD		:= build
TP_DIR			:= $(CURDIR)/third_party

# ---------------- Spider ----------------
SPIDER			:= spider
SPIDER_DIR		:= src/Spider
SPIDER_SRCS		:= \
	$(SPIDER_DIR)/main.c \
	$(SPIDER_DIR)/cli.c \
	$(SPIDER_DIR)/curl.c
SPIDER_OBJS		:= $(SPIDER_SRCS:%.c=$(DIR_BUILD)/%.o)
SPIDER_DEPS		:= $(SPIDER_OBJS:.o=.d)

# ---------------- libcurl (locale, statique) ----------------
CURL_VERSION	:= 8.11.1
CURL_SRC		:= $(TP_DIR)/curl-$(CURL_VERSION)
CURL_PREFIX		:= $(TP_DIR)/curl
CURL_LIB		:= $(CURL_PREFIX)/lib/libcurl.a
CURL_CONFIG		:= $(CURL_PREFIX)/bin/curl-config

# HTTPS si les headers OpenSSL sont dispo, sinon HTTP seulement
CURL_SSL		= $(shell pkg-config --exists openssl 2>/dev/null \
					&& echo --with-openssl || echo --without-ssl)

CURL_CONF		= --prefix=$(CURL_PREFIX) --disable-shared --enable-static \
				$(CURL_SSL) --without-libpsl --without-libidn2 \
				--without-brotli --without-zstd --without-nghttp2 \
				--without-librtmp --disable-ldap --disable-ldaps \
				--disable-manual --disable-docs

# ---------------- genesis ----------------
GENESIS_URL		:= https://github.com/Chahalor/Genesis.git
GENESIS_DIR		:= $(TP_DIR)/genesis
GENESIS_LIB		:= $(GENESIS_DIR)/build/libgenesis.a

# ---------------- Flags ----------------
INCLUDES		:= -I$(SPIDER_DIR) -I$(CURL_PREFIX)/include -I$(GENESIS_DIR)/include

# ============================================================================ #
#                                   Rules                                      #
# ============================================================================ #

all: $(SPIDER)

# --- Link : objets, puis genesis, puis curl et ses dépendances (ordre important)
#     curl-config est lu au moment du link, donc après l'installation de curl.
$(SPIDER): $(SPIDER_OBJS) $(GENESIS_LIB) $(CURL_LIB)
	$(CC) $(SPIDER_OBJS) $(GENESIS_LIB) $$($(CURL_CONFIG) --static-libs) -o $@

# --- Compilation : les libs doivent exister avant (headers), sans forcer
#     la recompilation à chaque fois (prérequis "order-only" après le |)
$(DIR_BUILD)/%.o: %.c | $(CURL_LIB) $(GENESIS_LIB)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# --- Dépendances externes
install: $(CURL_LIB) $(GENESIS_LIB)

$(CURL_LIB):
	@mkdir -p $(TP_DIR)
	@echo "Téléchargement de curl $(CURL_VERSION)..."
	curl -fsSL https://curl.se/download/curl-$(CURL_VERSION).tar.gz -o $(TP_DIR)/curl.tar.gz
	tar -xzf $(TP_DIR)/curl.tar.gz -C $(TP_DIR)
	rm -f $(TP_DIR)/curl.tar.gz
	cd $(CURL_SRC) && ./configure $(CURL_CONF) > /dev/null
	$(MAKE) -C $(CURL_SRC) -j4 > /dev/null
	$(MAKE) -C $(CURL_SRC) install > /dev/null
	$(RM) $(CURL_SRC)
	@echo "libcurl installée dans $(CURL_PREFIX) ($(CURL_SSL))"

$(GENESIS_DIR):
	@mkdir -p $(TP_DIR)
	git clone --depth 1 $(GENESIS_URL) $(GENESIS_DIR)

# genesis est construit sur place : pas de "make install" (cible /usr/local)
$(GENESIS_LIB): | $(GENESIS_DIR)
	$(MAKE) -C $(GENESIS_DIR)

# --- Nettoyage
clean:
	$(RM) $(DIR_BUILD)

fclean: clean
	$(RM) $(SPIDER)

uninstall:
	$(RM) $(CURL_PREFIX) $(GENESIS_DIR)

re: fclean all

-include $(SPIDER_DEPS)

.PHONY: all install clean fclean uninstall re
MAKEFLAGS		+= --no-print-directory

# ============================================================================ #
#                                   Config                                     #
# ============================================================================ #

CC				:= cc
CFLAGS			:= -Wall -Wextra -Werror -MMD -MP -g3
RM				:= rm -rf

DIR_BUILD		:= build
TP_DIR			:= $(CURDIR)/third_party

# ---------------- Spider ----------------
SPIDER			:= spider
SPIDER_DIR		:= src/Spider
SPIDER_SRCS		:= \
	$(SPIDER_DIR)/main.c \
	$(SPIDER_DIR)/cli.c \
	$(SPIDER_DIR)/curl.c \
	$(SPIDER_DIR)/html.c \
	$(SPIDER_DIR)/memory.c \
	$(SPIDER_DIR)/states.c
SPIDER_OBJS		:= $(SPIDER_SRCS:%.c=$(DIR_BUILD)/%.o)
SPIDER_DEPS		:= $(SPIDER_OBJS:.o=.d)

# ---------------- Scorpion ----------------
SCORPION		:= scorpion
SCORPION_DIR	:= src/Scorpion
SCORPION_SRCS	:= \
	$(SCORPION_DIR)/main.c \
	$(SCORPION_DIR)/cli.c \
	$(SCORPION_DIR)/exif.c \
	$(SCORPION_DIR)/print.c \
	$(SCORPION_DIR)/write.c \
	$(SCORPION_DIR)/edit.c \
	$(SCORPION_DIR)/tags.c \
	$(SCORPION_DIR)/memory.c
SCORPION_OBJS	:= $(SCORPION_SRCS:%.c=$(DIR_BUILD)/%.o)
SCORPION_DEPS	:= $(SCORPION_OBJS:.o=.d)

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

# ---------------- libxml2 (globale si dispo, sinon locale statique) ----------------
XML_VERSION		:= 2.13.5
XML_SRC			:= $(TP_DIR)/libxml2-$(XML_VERSION)
XML_PREFIX		:= $(TP_DIR)/libxml2
XML_CONF		:= --prefix=$(XML_PREFIX) --disable-shared --enable-static \
				--without-python --without-zlib --without-lzma --without-icu

ifeq ($(shell pkg-config --exists libxml-2.0 2>/dev/null && echo yes),yes)
XML_LIB			:=
XML_CFLAGS		:= $(shell pkg-config --cflags libxml-2.0)
XML_LIBS		:= $(shell pkg-config --libs libxml-2.0)
else
XML_LIB			:= $(XML_PREFIX)/lib/libxml2.a
XML_CFLAGS		:= -I$(XML_PREFIX)/include/libxml2
XML_LIBS		= $$($(XML_PREFIX)/bin/xml2-config --libs)
endif

# ---------------- genesis ----------------
GENESIS_URL		:= https://github.com/Chahalor/Genesis.git
GENESIS_DIR		:= $(TP_DIR)/genesis
GENESIS_LIB		:= $(GENESIS_DIR)/build/libgenesis.a

# ---------------- Flags ----------------
INCLUDES		:= -I$(SPIDER_DIR) -I$(CURL_PREFIX)/include -I$(GENESIS_DIR)/include $(XML_CFLAGS)

# ============================================================================ #
#                                   Rules                                      #
# ============================================================================ #

all: $(SPIDER) $(SCORPION)

# --- Link : objets, puis genesis, puis curl et ses dépendances (ordre important)
#     curl-config est lu au moment du link, donc après l'installation de curl.
$(SPIDER): $(SPIDER_OBJS) $(GENESIS_LIB) $(CURL_LIB) $(XML_LIB)
	$(CC) $(SPIDER_OBJS) $(GENESIS_LIB) $$($(CURL_CONFIG) --static-libs) $(XML_LIBS) -o $@

# --- Scorpion n'a besoin que de genesis
$(SCORPION): $(SCORPION_OBJS) $(GENESIS_LIB)
	$(CC) $(SCORPION_OBJS) $(GENESIS_LIB) -o $@

# --- Compilation : les libs doivent exister avant (headers), sans forcer
#     la recompilation à chaque fois (prérequis "order-only" après le |)
$(DIR_BUILD)/%.o: %.c | $(CURL_LIB) $(GENESIS_LIB) $(XML_LIB)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# --- tags.c est généré par gperf ET versionné : il n'est régénéré que si
#     tags.gperf a changé (nouveau tag). Sans gperf (ex. après un clone, où les
#     dates des fichiers sont quelconques), la version commitée est gardée.
$(SCORPION_DIR)/tags.c: $(SCORPION_DIR)/tags.gperf
	@if command -v gperf > /dev/null 2>&1; then \
		echo "gperf $< -> $@"; \
		gperf --output-file=$@ $<; \
	elif [ -f $@ ]; then \
		echo "warning: gperf absent, $@ commité utilisé tel quel" >&2; \
		touch $@; \
	else \
		echo "error: gperf est nécessaire pour générer $@" >&2; \
		exit 1; \
	fi

# --- Dépendances externes
install: $(CURL_LIB) $(GENESIS_LIB) $(XML_LIB)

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

$(XML_PREFIX)/lib/libxml2.a:
	@mkdir -p $(TP_DIR)
	@echo "Téléchargement de libxml2 $(XML_VERSION)..."
	curl -fsSL https://download.gnome.org/sources/libxml2/$(basename $(XML_VERSION))/libxml2-$(XML_VERSION).tar.xz -o $(TP_DIR)/libxml2.tar.xz
	tar -xJf $(TP_DIR)/libxml2.tar.xz -C $(TP_DIR)
	rm -f $(TP_DIR)/libxml2.tar.xz
	cd $(XML_SRC) && ./configure $(XML_CONF) > /dev/null
	$(MAKE) -C $(XML_SRC) -j4 > /dev/null
	$(MAKE) -C $(XML_SRC) install > /dev/null
	$(RM) $(XML_SRC)
	@echo "libxml2 installée dans $(XML_PREFIX)"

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
	$(RM) $(SPIDER) $(SCORPION)

uninstall:
	$(RM) $(CURL_PREFIX) $(GENESIS_DIR) $(XML_PREFIX)

re: fclean all

-include $(SPIDER_DEPS) $(SCORPION_DEPS)

.PHONY: all install clean fclean uninstall re
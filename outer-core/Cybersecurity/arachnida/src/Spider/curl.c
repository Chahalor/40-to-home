// Header

/* ----| Headers    |----- */
	/* Standard */
#include <string.h>

	/* Internal */
#include "spider.h"

	/* External */
#include <curl/curl.h>

/* ----| Prototypes |----- */
	//...

/* ----| Internals  |----- */

const char	*status_to_color(
	const long status
)
{
	if (status >= 500)
		return (GENESIS_RED);
	if (status >= 400)
		return (GENESIS_ORANGE);
	if (status >= 300)
		return (GENESIS_YELLOW);
	if (status >= 200)
		return (GENESIS_GREEN);
	if (status >= 100)
		return (GENESIS_CYAN);
	return (GENESIS_GREY);
}

static void	print_request(
	const char	*method,
	const char	*url,
	const long	status,
	const char	*ctype
)
{
	printf(" - " GENESIS_BRIGHT_GREEN "%s" GENESIS_BRIGHT_BLUE" %s " GENESIS_RESET "-> %s%ld" GENESIS_RESET,
		method, url, status_to_color(status), status);
	if (ctype)
		printf(" | %s\n", ctype);
}

static void	setup_handle_(
	CURL	*const curl
)
{
	curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
	curl_easy_setopt(curl, CURLOPT_MAXREDIRS, 5L);
	curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);
	curl_easy_setopt(curl, CURLOPT_USERAGENT, "spider/1.0");
}

static size_t	write_mem_cb(
	char	*ptr,
	size_t	size,
	size_t	nmemb,
	void	*ud
)
{
	t_buffer	*buf = ud;
	size_t		n = size * nmemb;
	char		*tmp = mem_realloc(buf->data, buf->len + n + 1);

	if (unlikely(!tmp))
		return (0);

	buf->data = tmp;
	memcpy(buf->data + buf->len, ptr, n);
	buf->len += n;
	buf->data[buf->len] = '\0';
	return (n);
}

static CURLcode	fetch(
	CURL		*curl,
	const char	*url,
	t_buffer	*buf
)
{
	CURLcode	res;

	curl_easy_setopt(curl, CURLOPT_URL, url);
	curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_mem_cb);
	curl_easy_setopt(curl, CURLOPT_WRITEDATA, buf);
	res = curl_easy_perform(curl);
	if (unlikely(res != CURLE_OK))
	{
		fprintf(stderr, "spider: %s: %s\n", url, curl_easy_strerror(res));
		mem_free(buf->data);
		*buf = (t_buffer){0};
	}

	return (res);
}

/* ----| Public     |----- */

CURL	*curl_setup()
{
	CURL	*curl;

	if (unlikely(curl_global_init(0)))
	{
		perror("curl global init error");
		return (NULL);
	}

	curl = curl_easy_init();
	if (unlikely(!curl))
	{
		fprintf(stderr, "spider: curl_easy_init failed\n");
		curl_global_cleanup();
		return (NULL);
	}

	setup_handle_(curl);

	return (curl);
}

char	*fetch_page(
	CURL		*curl,
	const char	*url,
	char		**final_url
)
{
	t_buffer	buf = {0};
	CURLcode	res;
	long		status = 0;
	char		*ctype = NULL;
	char		*eff = NULL;

	res = fetch(curl, url, &buf);
	(void)res;

	curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE,	&status);
	curl_easy_getinfo(curl, CURLINFO_CONTENT_TYPE,	&ctype);
	curl_easy_getinfo(curl, CURLINFO_EFFECTIVE_URL,	&eff);
	if (get_spider()->config.verbose)
		print_request("GET", url, status, ctype);
		// printf(" - GET %s -> %ld | %s\n", url, status, ctype ? ctype : "");
	if (status != 200 || !ctype || strncmp(ctype, "text/html", 9) != 0)
		return (mem_free(buf.data), NULL);

	*final_url = mem_dup(eff, strlen(eff) + 1);
	return (buf.data);
}


t_buffer	*fetch_image(
	CURL		*curl,
	const char	*url,
	char		**final_url
)
{
	t_buffer		*buf = NULL;
	CURLcode		res;
	long			status = 0;
	char			*ctype = NULL;
	char			*eff = NULL;

	buf = mem_alloc(sizeof(*buf));
	if (unlikely(!buf))
		return (NULL);
	*buf = (t_buffer){0};

	res = fetch(curl, url, buf);
	(void)res;

	curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE,	&status);
	curl_easy_getinfo(curl, CURLINFO_CONTENT_TYPE,	&ctype);
	curl_easy_getinfo(curl, CURLINFO_EFFECTIVE_URL,	&eff);
	if (get_spider()->config.verbose)
		print_request("GET", url, status, ctype);
		// printf(" - GET %s -> %ld | %s\n", url, status, ctype ? ctype : "");
	if (status != 200)
		return (mem_free(buf->data), NULL);

	*final_url = mem_dup(eff, strlen(eff) + 1);
	return (buf);
}

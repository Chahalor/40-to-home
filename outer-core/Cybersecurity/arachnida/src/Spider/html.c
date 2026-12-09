// Header

/* ----| Headers    |----- */
	/* Standard */
#include <string.h>
#include <strings.h>

	/* Internal */
#include "spider.h"

	/* External */
#include <libxml/HTMLparser.h>
#include <libxml/xpath.h>
#include <libxml/uri.h>

/* ----| Prototypes |----- */
	//...

/* ----| Internals  |----- */

static int has_image_ext(
	const char	*url
)
{
	static const char	*exts[] = {".jpg", ".jpeg", ".png", ".gif", ".bmp"};
	size_t				len = strcspn(url, "?#");
	const char			*dot = NULL;
	size_t				extlen = 0;

	for (size_t i = 0; i < len; i++)
	{
		if (url[i] == '.')
			dot = url + i;
		else if (url[i] == '/')
			dot = NULL;
	}

	if (!dot)
		return (0);

	extlen = (size_t)(url + len - dot);

	for (size_t i = 0; i < sizeof exts / sizeof *exts; i++)
		if (strlen(exts[i]) == extlen && strncasecmp(dot, exts[i], extlen) == 0)
			return (1);
	return (0);
}

// authority ("host[:port]") of an absolute url, NULL if there is none
static const char	*host_(
	const char	*url,
	size_t		*len
)
{
	const char	*p = strstr(url, "://");

	if (!p)
		return (NULL);
	p += 3;
	*len = strcspn(p, "/?#");
	return (p);
}

static int	same_host_(
	const char	*a,
	const char	*b
)
{
	size_t		la;
	size_t		lb;
	const char	*ha = host_(a, &la);
	const char	*hb = host_(b, &lb);

	return (ha && hb && la == lb && strncasecmp(ha, hb, la) == 0);
}

/* ----| Public     |----- */

int	html_parse(
	t_page		*const	page,
	t_spider	*const	spider,
	const bool			get_recursive
)
{
	htmlDocPtr	doc = htmlReadMemory(page->content, strlen(page->content), NULL, "UTF-8",
		HTML_PARSE_RECOVER | HTML_PARSE_NOERROR | HTML_PARSE_NOWARNING);
	if (unlikely(!doc))
	{
		fprintf(stderr, "%s:%c: could not parse html file (%s): %s\n", __func__, __LINE__, page->url, strerror(errno));
		return (1);
	}

	xmlXPathContextPtr	ctx = xmlXPathNewContext(doc);
	xmlXPathObjectPtr	res = xmlXPathEvalExpression(BAD_CAST "//a/@href", ctx);

	if (get_recursive && res && res->nodesetval)
	{
		for (int i = 0; i < res->nodesetval->nodeNr; i++)
		{
			xmlChar	*href = xmlNodeGetContent(res->nodesetval->nodeTab[i]);
			xmlChar	*abs = href ? xmlBuildURI(href, BAD_CAST page->url) : NULL;
			char	*frag;

			xmlFree(href);
			if (!abs)
				continue;
			frag = strchr((char *)abs, '#');
			if (frag)
				*frag = '\0';
			// only follow web pages of the same host, and each one once
			if ((strncasecmp((char *)abs, "http://", 7) && strncasecmp((char *)abs, "https://", 8))
				|| !same_host_((char *)abs, page->url)
				|| array_safe_add((void *)&spider->targets, abs, (void *)strcmp))
				xmlFree(abs);
		}
		
	}
	xmlXPathFreeObject(res);

	res = xmlXPathEvalExpression(BAD_CAST "//img/@src | //img/@data-src", ctx);

	if (res && res->nodesetval)
	{
		for (int i = 0; i < res->nodesetval->nodeNr; i++)
		{
			xmlChar	*src = xmlNodeGetContent(res->nodesetval->nodeTab[i]);

			if (src && has_image_ext((const char *)src))
			{
				xmlChar	*abs = xmlBuildURI(src, BAD_CAST page->url);

				if (abs && array_safe_add((void *)&spider->imgs, abs, (void *)strcmp))
					xmlFree(abs);
			}
			xmlFree(src);
		}
	}

	xmlXPathFreeObject(res);
	xmlXPathFreeContext(ctx);
	xmlFreeDoc(doc);
	return (0);
	// parse the html file and get all the images urls
	// if get_recursive = true -> also get the sub_pages urls
}

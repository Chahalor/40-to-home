// Header

/* ----| Headers    |----- */
	/* Standard */
		//...

	/* Internal */
#include "spider.h"

	/* External */
		//...

/* ----| Prototypes |----- */
	//...

/* ----| Internals  |----- */

static t_spider	*hidden_spider(
	t_spider	*ptr
)
{
	static t_spider	*storage;

	if (unlikely(ptr))
		storage = ptr;

	return (storage);
}

/* ----| Public     |----- */

t_spider	*get_spider(void)
{
	return (hidden_spider(NULL));
}

t_spider	*set_spider(
	t_spider	*spider
)
{
	return (hidden_spider(spider));
}

#include "rsn_hooker.h"

static rsn_hooker_t	*_hookers[MAX_HOOKER] = {0};

/* hooer注册 */
void _hooker_register(rsn_hooker_t *hooker)
{
	if (hooker == NULL) {
		printf("mod is null!\n");
		goto _END;
	}

	if (hooker->order >= MAX_HOOKER) {
		printf("the mod idx is error!\n");
		goto _END;
	}

	if (_hookers[hooker->order]) {
		printf("the mod is exist!\n");
		goto _END;
	}
	_hookers[hooker->order] = hooker;
	return;
_END:
	exit(-1);
}


int hooker_exec(void *pkts)
{
	rsn_u4 idx;

	for (idx = 0; idx < MAX_HOOKER; idx++) {
		if (_hookers[idx] == NULL || _hookers[idx]->fn == NULL) {
			continue;
		}
		return _hookers[idx]->fn(pkts);
	}
	return 0;
}



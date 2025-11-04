#include "modules.h"
#include "rsn_def.h"
#include "rsn_log.h"

static module_t	*_modules[MOD_MAX] = {0};

void _module_register(module_t *mod)
{
	if (mod == NULL) {
		printf("mod is null!\n");
		goto _END;
	}

	if (mod->idx >= MOD_MAX) {
		printf("the mod idx is error!\n");
		goto _END;
	}

	if (_modules[mod->idx]) {
		printf("the mod is exist!\n");
		goto _END;
	}
	_modules[mod->idx] = mod;
	return;
_END:
	exit(-1);
}

/* 模块初始化 */
void modules_init(int args, char *argv[])
{
	int idx = 0;
	for (idx = 0; idx < MOD_MAX; idx++) {
		if (_modules[idx] && _modules[idx]->enable && _modules[idx]->module_fn) {
			_modules[idx]->module_fn(args, argv);
		}
	}
	rsn_log_info("APP started!\n");
	return;
}

int module_list(__rsn_unused char *indata, __rsn_unused char *response,
		__rsn_unused int response_size)
{
	int idx = 0, offset = 0;

	offset += snprintf(response + offset, response_size - offset,
				"%-20s %-20s %-20s\n",
				"module_name",
				"module_idx",
				"module_func");
	for (idx = 0; idx < MOD_MAX; idx++) {
		if (_modules[idx] == NULL) {
			continue;
		}
		offset += snprintf(response + offset, response_size - offset,
				"%-20s %-20u %-20p\n",
				_modules[idx]->module_name,
				_modules[idx]->idx,
				_modules[idx]->module_fn);
	}
	return offset;
}



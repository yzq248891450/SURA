#include "rsn_xml.h"

#define MAXIN_CONF_XML "./config/main.xml"

enum
{
	BYTES_U1BYTES	= 0x01,
	BYTES_U2BYTES	= 0x02,
	BYTES_U4BYTES	= 0x04,
	BYTES_STR	= 0x05,

	BYTES_U1ARRAY	= 0x06,
	BYTES_U2ARRAY	= 0x07,
	BYTES_U4ARRAY	= 0x08,
	BYTES_STRARRAY	= 0x09,
};

int config_file_parse(char *xmlpath, char *path, char *atribute,
		void *val, char *buf, int len, uint8_t flag, int val_cnt, int offset)
{
	long data = 0;
	xmlDoc *doc = NULL;
	int node_cnt = 0;
	char *tmp = buf;
	char *tval = val;

	doc = xmlReadFile(xmlpath, NULL, 0);
	if (doc == NULL) {
		return -1;
	}
	xmlXPathContext *xpathCtx = xmlXPathNewContext(doc);
	if (xpathCtx) {
		xmlXPathObject *xpathObj = xmlXPathEvalExpression((const xmlChar *)path, xpathCtx);
		if (xpathObj && xpathObj->nodesetval) {
			for (int i = 0; i < xpathObj->nodesetval->nodeNr; i++) {
				xmlNode *Node = xpathObj->nodesetval->nodeTab[i];
				xmlChar* vdata = xmlGetProp(Node, (xmlChar*)atribute);
				if (vdata) {
					switch (flag) {
					case BYTES_U1BYTES:
						data = atoi((char *)vdata);
						if (data >= 0 && data < 256) {
							*(uint8_t *)val = data;
						}
						data = 1;
						break;
					case BYTES_U2BYTES:
						data = atoi((char *)vdata);
						if (data >= 0 && data < 65536) {
							*(uint16_t *)val = data;
						}
						data = 1;
						break;
					case BYTES_U4BYTES:
						data = atol((char *)vdata);
						if (data >= 0 && data <= 4294967296) {
							*(uint32_t *)val = data;
						}
						data = 1;
						break;
					case BYTES_STR:
						if (buf != NULL) {
							snprintf(buf, len, "%s", vdata);
						}
						data = 1;
						break;
					case BYTES_STRARRAY:
						if (node_cnt <= val_cnt) {
							snprintf(tmp, len, "%s", vdata);
							node_cnt++;
							tmp += offset;
						}
						data = node_cnt;
						goto _NEXT_NODE;
					case BYTES_U1ARRAY:
						if (node_cnt < val_cnt) {
							data = atoi((char *)vdata);
							tval = tval + offset * node_cnt;
							*(uint8_t *)tval = data;
							node_cnt++;
						}
						data = node_cnt;
						goto _NEXT_NODE;
					case BYTES_U2ARRAY:
						if (node_cnt < val_cnt) {
							node_cnt++;
							data = atoi((char *)vdata);
							*(uint16_t *)tval = data;
							tval = tval + offset * node_cnt;
						}
						data = node_cnt;
						goto _NEXT_NODE;
					case BYTES_U4ARRAY:
						if (node_cnt < val_cnt) {
							node_cnt++;
							data = atoi((char *)vdata);
							*(uint32_t *)tval = data;
							tval = tval + offset * node_cnt;
						}
						data = node_cnt;
						goto _NEXT_NODE;
					}
_NEXT_NODE:
					xmlFree(vdata);
				}
			}
		}
		xmlXPathFreeObject(xpathObj);
		xmlXPathFreeContext(xpathCtx);
	}
	xmlFreeDoc(doc);
	xmlCleanupParser();
	return data;
}

int rsn_get_conf_u1(char *xmlpath, char *atribute, uint8_t *val)
{
	int data = 0;
	xmlDoc *doc = xmlReadFile(MAXIN_CONF_XML, NULL, 0);
	if (!doc) {
		fprintf(stderr, "Error: Could not parse file %s\n", MAXIN_CONF_XML);
		return 0;
	}

	xmlNode *root = xmlDocGetRootElement(doc);
	if (!root) {
		fprintf(stderr, "Error: Empty document\n");
		xmlFreeDoc(doc);
		return 0;
	}

	for (xmlNode *node = root->children; node; node = node->next) {
		if (node->type != XML_ELEMENT_NODE) {
			continue;
		}
		if (xmlStrcmp(node->name, (const xmlChar *)"include") == 0) {
			xmlAttr *attr = node->properties;
			while (attr) {
				if (xmlStrcmp(attr->name, (const xmlChar *)"file") == 0) {
					xmlChar *file = xmlNodeGetContent(attr->children);
					if (file) {
						if (config_file_parse((char *)file, xmlpath, atribute, val, NULL, 0, BYTES_U1BYTES, 0, 0)) {
							xmlFree(file);
							data = 1;
							break;
						}
					}
				}
				attr = attr->next;
			}
		}
	}
	xmlFreeDoc(doc);
	xmlCleanupParser();
	return data;
}

int rsn_get_conf_u2(char *xmlpath, char *atribute, uint16_t *val)
{
	int data = 0;
	xmlDoc *doc = xmlReadFile(MAXIN_CONF_XML, NULL, 0);
	if (!doc) {
		fprintf(stderr, "Error: Could not parse file %s\n", MAXIN_CONF_XML);
		return 0;
	}

	xmlNode *root = xmlDocGetRootElement(doc);
	if (!root) {
		fprintf(stderr, "Error: Empty document\n");
		xmlFreeDoc(doc);
		return 0;
	}

	for (xmlNode *node = root->children; node; node = node->next) {
		if (node->type != XML_ELEMENT_NODE) {
			continue;
		}
		if (xmlStrcmp(node->name, (const xmlChar *)"include") == 0) {
			xmlAttr *attr = node->properties;
			while (attr) {
				if (xmlStrcmp(attr->name, (const xmlChar *)"file") == 0) {
					xmlChar *file = xmlNodeGetContent(attr->children);
					if (file) {
						if (config_file_parse((char *)file, xmlpath, atribute, val, NULL, 0, BYTES_U2BYTES, 0, 0)) {
							xmlFree(file);
							data = 1;
							break;
						}
					}
				}
				attr = attr->next;
			}
		}
	}
	xmlFreeDoc(doc);
	xmlCleanupParser();
	return data;
}

int rsn_get_conf_u4(char *xmlpath, char *atribute, uint32_t *val)
{
	int data = 0;
	xmlDoc *doc = xmlReadFile(MAXIN_CONF_XML, NULL, 0);
	if (!doc) {
		fprintf(stderr, "Error: Could not parse file %s\n", MAXIN_CONF_XML);
		return 0;
	}

	xmlNode *root = xmlDocGetRootElement(doc);
	if (!root) {
		fprintf(stderr, "Error: Empty document\n");
		xmlFreeDoc(doc);
		return 0;
	}

	for (xmlNode *node = root->children; node; node = node->next) {
		if (node->type != XML_ELEMENT_NODE) {
			continue;
		}
		if (xmlStrcmp(node->name, (const xmlChar *)"include") == 0) {
			xmlAttr *attr = node->properties;
			while (attr) {
				if (xmlStrcmp(attr->name, (const xmlChar *)"file") == 0) {
					xmlChar *file = xmlNodeGetContent(attr->children);
					if (file) {
						if (config_file_parse((char *)file, xmlpath, atribute, val, NULL, 0, BYTES_U4BYTES, 0, 0)) {
							xmlFree(file);
							data = 1;
							break;
						}
					}
				}
				attr = attr->next;
			}
		}
	}
	xmlFreeDoc(doc);
	xmlCleanupParser();
	return data;
}

int rsn_get_conf_string(char *xmlpath, char *atribute, char *val, int len)
{
	int data = 0;
	xmlDoc *doc = xmlReadFile(MAXIN_CONF_XML, NULL, 0);
	if (!doc) {
		fprintf(stderr, "Error: Could not parse file %s\n", MAXIN_CONF_XML);
		return 0;
	}

	xmlNode *root = xmlDocGetRootElement(doc);
	if (!root) {
		fprintf(stderr, "Error: Empty document\n");
		xmlFreeDoc(doc);
		return 0;
	}

	for (xmlNode *node = root->children; node; node = node->next) {
		if (node->type != XML_ELEMENT_NODE) {
			continue;
		}
		if (xmlStrcmp(node->name, (const xmlChar *)"include") == 0) {
			xmlAttr *attr = node->properties;
			while (attr) {
				if (xmlStrcmp(attr->name, (const xmlChar *)"file") == 0) {
					xmlChar *file = xmlNodeGetContent(attr->children);
					if (file) {
						if (config_file_parse((char *)file, xmlpath, atribute, NULL, val, len, BYTES_STR, 0, 0)) {
							xmlFree(file);
							data = 1;
							break;
						}
					}
				}
				attr = attr->next;
			}
		}
	}
	xmlFreeDoc(doc);
	xmlCleanupParser();
	return data;
}

int rsn_get_conf_string_array(char *xmlpath, char *atribute, char *val, int len, int val_cnt, int offset)
{
	int data = 0;
	xmlDoc *doc = xmlReadFile(MAXIN_CONF_XML, NULL, 0);
	if (!doc) {
		fprintf(stderr, "Error: Could not parse file %s\n", MAXIN_CONF_XML);
		return 0;
	}

	xmlNode *root = xmlDocGetRootElement(doc);
	if (!root) {
		fprintf(stderr, "Error: Empty document\n");
		xmlFreeDoc(doc);
		return 0;
	}

	for (xmlNode *node = root->children; node; node = node->next) {
		if (node->type != XML_ELEMENT_NODE) {
			continue;
		}
		if (xmlStrcmp(node->name, (const xmlChar *)"include") == 0) {
			xmlAttr *attr = node->properties;
			while (attr) {
				if (xmlStrcmp(attr->name, (const xmlChar *)"file") == 0) {
					xmlChar *file = xmlNodeGetContent(attr->children);
					if (file) {
						if ((data = config_file_parse((char *)file, xmlpath, atribute, NULL, val, len, BYTES_STRARRAY, val_cnt, offset))) {
							xmlFree(file);
							//data = 1;
							break;
						}
					}
				}
				attr = attr->next;
			}
		}
	}
	xmlFreeDoc(doc);
	xmlCleanupParser();
	return data;
}

int rsn_get_conf_u1_array(char *xmlpath, char *atribute, void *val, int val_cnt, int offset)
{
	int data = 0;
	xmlDoc *doc = xmlReadFile(MAXIN_CONF_XML, NULL, 0);
	if (!doc) {
		fprintf(stderr, "Error: Could not parse file %s\n", MAXIN_CONF_XML);
		return 0;
	}

	xmlNode *root = xmlDocGetRootElement(doc);
	if (!root) {
		fprintf(stderr, "Error: Empty document\n");
		xmlFreeDoc(doc);
		return 0;
	}

	for (xmlNode *node = root->children; node; node = node->next) {
		if (node->type != XML_ELEMENT_NODE) {
			continue;
		}
		if (xmlStrcmp(node->name, (const xmlChar *)"include") == 0) {
			xmlAttr *attr = node->properties;
			while (attr) {
				if (xmlStrcmp(attr->name, (const xmlChar *)"file") == 0) {
					xmlChar *file = xmlNodeGetContent(attr->children);
					if (file) {
						if ((data = config_file_parse((char *)file, xmlpath, atribute, val, NULL, 0, BYTES_U1ARRAY, val_cnt, offset))) {
							xmlFree(file);
							//data = 1;
							break;
						}
					}
				}
				attr = attr->next;
			}
		}
	}
	xmlFreeDoc(doc);
	xmlCleanupParser();
	return data;
}

int rsn_get_conf_u2_array(char *xmlpath, char *atribute, void *val, int val_cnt, int offset)
{
	int data = 0;
	xmlDoc *doc = xmlReadFile(MAXIN_CONF_XML, NULL, 0);
	if (!doc) {
		fprintf(stderr, "Error: Could not parse file %s\n", MAXIN_CONF_XML);
		return 0;
	}

	xmlNode *root = xmlDocGetRootElement(doc);
	if (!root) {
		fprintf(stderr, "Error: Empty document\n");
		xmlFreeDoc(doc);
		return 0;
	}

	for (xmlNode *node = root->children; node; node = node->next) {
		if (node->type != XML_ELEMENT_NODE) {
			continue;
		}
		if (xmlStrcmp(node->name, (const xmlChar *)"include") == 0) {
			xmlAttr *attr = node->properties;
			while (attr) {
				if (xmlStrcmp(attr->name, (const xmlChar *)"file") == 0) {
					xmlChar *file = xmlNodeGetContent(attr->children);
					if (file) {
						if ((data = config_file_parse((char *)file, xmlpath, atribute, val, NULL, 0, BYTES_U2ARRAY, val_cnt, offset))) {
							xmlFree(file);
							//data = 1;
							break;
						}
					}
				}
				attr = attr->next;
			}
		}
	}
	xmlFreeDoc(doc);
	xmlCleanupParser();
	return data;
}


int rsn_get_conf_u4_array(char *xmlpath, char *atribute, void *val, int val_cnt, int offset)
{
	int data = 0;
	xmlDoc *doc = xmlReadFile(MAXIN_CONF_XML, NULL, 0);
	if (!doc) {
		fprintf(stderr, "Error: Could not parse file %s\n", MAXIN_CONF_XML);
		return 0;
	}

	xmlNode *root = xmlDocGetRootElement(doc);
	if (!root) {
		fprintf(stderr, "Error: Empty document\n");
		xmlFreeDoc(doc);
		return 0;
	}

	for (xmlNode *node = root->children; node; node = node->next) {
		if (node->type != XML_ELEMENT_NODE) {
			continue;
		}
		if (xmlStrcmp(node->name, (const xmlChar *)"include") == 0) {
			xmlAttr *attr = node->properties;
			while (attr) {
				if (xmlStrcmp(attr->name, (const xmlChar *)"file") == 0) {
					xmlChar *file = xmlNodeGetContent(attr->children);
					if (file) {
						if ((data = config_file_parse((char *)file, xmlpath, atribute, val, NULL, 0, BYTES_U4ARRAY, val_cnt, offset))) {
							xmlFree(file);
							//data = 1;
							break;
						}
					}
				}
				attr = attr->next;
			}
		}
	}
	xmlFreeDoc(doc);
	xmlCleanupParser();
	return data;
}



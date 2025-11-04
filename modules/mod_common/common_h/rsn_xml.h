#ifndef _RSN_XML_H
#define _RSN_XML_H

#ifdef __cplusplus
extern "c"{
#endif

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <libxml/parser.h>
#include <libxml/tree.h>
#include <libxml/xpath.h>

extern int rsn_get_conf_u1(char *xmlpath, char *atribute, uint8_t *val);
extern int rsn_get_conf_u2(char *xmlpath, char *atribute, uint16_t *val);
extern int rsn_get_conf_u4(char *xmlpath, char *atribute, uint32_t *val);
extern int rsn_get_conf_string(char *xmlpath, char *atribute, char *val, int len);
/* 数组解析 */
extern int rsn_get_conf_string_array(char *xmlpath, char *atribute, char *val, int len, int val_cnt, int offset);
extern int rsn_get_conf_u1_array(char *xmlpath, char *atribute, void *val, int val_cnt, int offset);
extern int rsn_get_conf_u2_array(char *xmlpath, char *atribute, void *val, int val_cnt, int offset);
extern int rsn_get_conf_u4_array(char *xmlpath, char *atribute, void *val, int val_cnt, int offset);

#ifdef __cplusplus
}
#endif

#endif


#ifndef _SUNA_AGENT_H_
#define _SUNA_AGENT_H_

#include <stdio.h>
#include <stdlib.h>

#define STRLEN	64

typedef struct
{
	uint8_t		devtype; /* device type */
#define PHONE		0x01
#define WINPC		0x02
#define PAD		0x03
	uint8_t		devos;	/* device os type */
#define LINUX		0x01
#define WINDOWS		0x02
#define ANDROID		0x03
#define IOSD		0x04
	uint16_t	reserve;
	char		browser[STRLEN];/* browser name*/
	char		brand[STRLEN];	/* device brand name*/
	char		model[STRLEN];	/* device model */
}devidentify_t;

/* match the data and return the result */
extern int clireco_match(char *agent, int aglen, devidentify_t *result);

#endif



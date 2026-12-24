#ifndef _CHECK_H_
#define	_CHECK_H_

#include "stdint.h"

void CrcCheckMake(uint8_t *pSrc, uint16_t LSize);
uint8_t CrcCheckOk(uint8_t *pSrc, uint16_t LSize);

uint8_t SumCheck(uint8_t *da, uint16_t len);

#endif


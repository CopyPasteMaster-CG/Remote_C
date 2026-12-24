#ifndef __TOKEN_H__
#define __TOKEN_H__
#include "stdint.h"
/**
 * 参数 p: 明文的字符串数组。
 * 参数 plen: 明文的长度,长度必须为16的倍数。
 * 参数 key: 密钥的字符串数组。
 */
void Token_Encryption(uint8_t *p, uint32_t plen);

/**
 * 参数 c: 密文的字符串数组。
 * 参数 clen: 密文的长度。
 * 参数 p: 密钥的字符串数组。
 */
void Token_Decrypt(uint8_t *c, uint32_t clen);

#endif



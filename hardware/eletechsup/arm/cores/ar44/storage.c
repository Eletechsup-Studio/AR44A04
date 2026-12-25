#include "py32f002bx5.h"
#include <stdbool.h>
typedef unsigned int word;
#define FIRST 0x08005c80u
#define SECOND 0x08005d00u
static word checksum(const void *buf, word len) {
  const unsigned char *p = buf;
  word c = ~0u, i;
  while (len--) {
    c ^= *p++;
    for (i = 8; i; i--)
      c = (c >> 1) ^ ((0u - (c & 1)) & 0xedb88320u);
  }
  return ~c;
}
static int ready(void) {
  word t = 2000000;
  while (FLASH->SR & FLASH_SR_BSY)
    if (!--t)
      NVIC_SystemReset();
  return !(FLASH->SR & FLASH_SR_WRPERR);
}
/* One 128-byte page. NULL erases only. Only two user pages are permitted.
   Timing coefficients are factory values for HSI 24 MHz. */
static int page(word addr, const word *src) {
  volatile word *dst = (volatile word *)addr;
  const volatile word *f = (const volatile word *)0x1fff011c;
  word i;
  int ok = 0;
  if (addr != FIRST && addr != SECOND)
    return 0;
  FLASH->KEYR = FLASH_KEY1;
  FLASH->KEYR = FLASH_KEY2;
  if (FLASH->CR & FLASH_CR_LOCK)
    return 0;
  FLASH->TS0 = f[0] & 511;
  FLASH->TS1 = (f[0] >> 18) & 1023;
  FLASH->TS3 = (f[0] >> 9) & 511;
  FLASH->TS2P = f[1] & 511;
  FLASH->TPS3 = (f[1] >> 16) & 4095;
  FLASH->PERTPE = f[2] & 262143;
  FLASH->SMERTPE = f[3] & 262143;
  FLASH->PRGTPE = f[4] & 65535;
  FLASH->PRETPE = (f[4] >> 16) & 16383;
  FLASH->SR = FLASH_SR_WRPERR | FLASH_SR_EOP;
  FLASH->CR = FLASH_CR_PER;
  dst[0] = 255;
  if (!ready())
    goto end;
  FLASH->CR = 0;
  for (i = 0; i < 32; i++)
    if (dst[i] != ~0u)
      goto end;
  if (src) {
    FLASH->SR = FLASH_SR_EOP;
    FLASH->CR = FLASH_CR_PG;
    for (i = 0; i < 32; i++) {
      /* Arm the controller before the last word. */
      if (i == 31)
        FLASH->CR |= FLASH_CR_PGSTRT;
      dst[i] = src[i];
    }
    if (!ready())
      goto end;
    for (i = 0; i < 32; i++)
      if (dst[i] != src[i])
        goto end;
  }
  ok = 1;
end:
  FLASH->CR = 0;
  FLASH->CR = FLASH_CR_LOCK;
  return ok;
}

// Single keyed value with two alternating, CRC-protected copies.
static int valid(const word *p) {
  return p[0] == 0x41523434 && checksum(p, 16) == p[4];
}
static const word *newest(void) {
  const word *a = (const word *)FIRST, *b = (const word *)SECOND;
  if (!valid(a))
    return valid(b) ? b : 0;
  if (valid(b) && (int32_t)(b[1] - a[1]) > 0)
    return b;
  return a;
}
word configLoad(word key, word fallback) {
  const word *p = newest();
  return p && p[2] == key ? p[3] : fallback;
}
bool configSave(word key, word value) {
  const word *p = newest();
  if (p && p[2] == key && p[3] == value)
    return true;
  word data[32];
  for (int i = 5; i < 32; i++)
    data[i] = ~0u;
  data[0] = 0x41523434;
  data[1] = p ? p[1] + 1 : 1;
  data[2] = key;
  data[3] = value;
  data[4] = checksum(data, 16);
  word mask = __get_PRIMASK();
  __disable_irq();
  int ok = page((word)p == FIRST ? SECOND : FIRST, data);
  __set_PRIMASK(mask);
  return ok;
}
void watchdogFeed(void) { IWDG->KR = 0xaaaa; }
void watchdogStart(void) {
  IWDG->KR = 0xcccc;
  IWDG->KR = 0x5555;
  IWDG->PR = 3;
  IWDG->RLR = 1000;
  while (IWDG->SR) {
  }
  watchdogFeed();
}

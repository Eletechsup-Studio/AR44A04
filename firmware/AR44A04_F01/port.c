#include "py32f002bx5.h"
#include <stdbool.h>
typedef unsigned int word;
#define FIRST 0x08005d80u
#define SECOND 0x08005e00u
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

// Alternate pages so a torn write leaves the previous settings readable.
static const word *latest;
void loadSettings(unsigned short *dst) {
  for (word a = FIRST; a <= SECOND; a += 128) {
    const word *p = (const word *)a;
    if (p[0] == 0x4404f101 && checksum(p, 124) == p[31] &&
        (!latest || (int)(p[1] - latest[1]) > 0))
      latest = p;
  }
  if (latest)
    for (int i = 0; i < 20; i++)
      dst[i] = latest[2 + i];
}
int saveSettings(const unsigned short *src) {
  word buf[32] = {0x4404f101, latest ? latest[1] + 1 : 1};
  for (int i = 0; i < 20; i++)
    buf[i + 2] = src[i];
  buf[31] = checksum(buf, 124);
  word addr = (word)latest == FIRST ? SECOND : FIRST;
  word mask = __get_PRIMASK();
  __disable_irq();
  int ok = page(addr, buf);
  __set_PRIMASK(mask);
  if (ok)
    latest = (const word *)addr;
  return ok;
}
void rebootBoard(void) { NVIC_SystemReset(); }
#define U USART1
#define RX (USART_CR1_UE | USART_CR1_RE)
static word parityBits;
void configureParity(word n) {
  NVIC_DisableIRQ(USART1_IRQn);
  U->CR1 = 0;
  parityBits =
      n ? (USART_CR1_M | USART_CR1_PCE | (n == 2 ? USART_CR1_PS : 0)) : 0;
  U->CR1 = RX | USART_CR1_RXNEIE | parityBits;
  NVIC_EnableIRQ(USART1_IRQn);
}
// Keep parity in CR1 across both direction changes. Release PA5 only after TC.
extern void serviceDuringTx(void);
word sendRTU(const unsigned char *data, word size) {
  if (!size)
    return 0;
  NVIC_DisableIRQ(USART1_IRQn);
  U->CR1 = parityBits | USART_CR1_UE | USART_CR1_TE;
  GPIOA->BSRR = 32;
  for (word i = 0; i < size; i++) {
    while (!(U->SR & USART_SR_TXE)) {
      serviceDuringTx();
    }
    U->DR = data[i];
  }
  while (!(U->SR & USART_SR_TC)) {
    serviceDuringTx();
  }
  GPIOA->BRR = 32;
  U->CR1 = parityBits | RX | USART_CR1_RXNEIE;
  NVIC_EnableIRQ(USART1_IRQn);
  return size;
}

// PC0 uses a physical pull-up. Never drive the button as an output.
int keyInit(void) {
  if ((FLASH->OPTR & (FLASH_OPTR_SWD_MODE | FLASH_OPTR_NRST_MODE)) != FLASH_OPTR_NRST_MODE)
    return 0;
  RCC->IOPENR |= RCC_IOPENR_GPIOCEN;
  (void)RCC->IOPENR;
  GPIOC->MODER &= ~3u;
  GPIOC->PUPDR = (GPIOC->PUPDR & ~3u) | 1u;
  return 1;
}
int keyReleased(void) { return GPIOC->IDR & 1u; }

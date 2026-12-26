#include "py32f002bx5.h"
#define APP 0x08001000u
#define META 0x08005c00u
#define LIMIT (META - APP)
#define REQUEST (*(volatile uint32_t *)0x20000bfcu)
#define MAGIC 0x42443434u
#define U USART1
#define RX (USART_CR1_UE | USART_CR1_RE)
typedef unsigned int word;
typedef struct
{
    word sync, cmd, index, data[32], crc;
} Packet;
#define SYNC 0x34345241U
#define ACK 0x214b4341U
enum
{
    HELLO = 1,
    BEGIN,
    PAGE,
    FINISH,
    RUN,
    STATUS
};

static word checksum(const void *buf, word len)
{
    const unsigned char *p = buf;
    word c = ~0u, i;
    while (len--)
    {
        c ^= *p++;
        for (i = 8; i; i--)
            c = (c >> 1) ^ ((0u - (c & 1)) & 0xedb88320u);
    }
    return ~c;
}
/* PA0 and PB0..2 drive active-high relays. Preserve SWD and NRST. */
static void setup_board(void)
{
    RCC->IOPENR |= RCC_IOPENR_GPIOAEN | RCC_IOPENR_GPIOBEN;
    (void)RCC->IOPENR;
    GPIOB->BRR = 7;
    GPIOA->BRR = (1u << 5) | 1u;
    GPIOA->BSRR = 1u << 7;
    GPIOB->MODER = (GPIOB->MODER & ~0x3fu) | 0x15u;
    /* PA3 TX and PA4 RX: AF1, pull up. PA5 DE low, PA7 LED off. */
    GPIOA->PUPDR = (GPIOA->PUPDR & ~0x3c0u) | 0x140u;
    GPIOA->AFR[0] = (GPIOA->AFR[0] & ~0xff000u) | 0x11000u;
    GPIOA->MODER = (GPIOA->MODER & ~0xcfc3u) | 0x4681u;
    RCC->ICSCR = (RCC->ICSCR & ~0xffffu) |
                 (*(volatile word *)0x1fff0100 & 0xffffu);
    while (!(RCC->CR & RCC_CR_HSIRDY))
    {
    }
    RCC->CR &= ~RCC_CR_HSIDIV;
    RCC->APBENR2 |= RCC_APBENR2_USART1EN;
    (void)RCC->APBENR2;
    U->CR1 = 0;
    U->BRR = 208;
    U->CR3 = 0;
    U->CR1 = RX | USART_CR1_RXNEIE;
    SysTick->LOAD = 23999;
    SysTick->VAL = 0;
    SysTick->CTRL = 7;
}
static void reply(Packet *p, word code)
{
    word a[5], i;
    a[0] = ACK;
    a[1] = p->cmd;
    a[2] = p->index;
    a[3] = code;
    a[4] = checksum(a, 16);
    for (i = 0; i < 6000; i++)
        __NOP();
    U->CR1 = USART_CR1_UE | USART_CR1_TE;
    while (!(U->SR & USART_SR_TXE)) {}
    GPIOA->BSRR = 1u << 5;
    for (i = 0; i < 20; i++)
    {
        while (!(U->SR & USART_SR_TXE))
        {
        }
        U->DR = ((unsigned char *)a)[i];
    }
    while (!(U->SR & USART_SR_TC))
    {
    }
    GPIOA->BRR = 1u << 5;
    U->CR1 = RX | USART_CR1_RXNEIE;
}

void SystemInit(void)
{
    // Match the board vendor's SRAM vector layout, sourcing our APP.
    volatile word *ram=(volatile word*)0x20000000u;
    const volatile word *flash=(const volatile word*)APP;
    for(word i=0;i<48;i++)ram[i]=flash[i];
    __DSB();
    SCB->VTOR = 0x20000000u;
    __DSB();
    __ISB();
}
static volatile word ticks;
void SysTick_Handler(void){ ++ticks; }
unsigned long millis(void){return ticks;}
unsigned long micros(void){
 word a,v;
 do { a=ticks; v=SysTick->VAL; } while(a!=ticks);
 return a*1000u+(23999u-v)/24u;
}
void delay(unsigned long ms){
 word start=ticks; while((word)(ticks-start)<ms) __NOP();
}
void delayMicroseconds(unsigned int us){
 word start=micros();while((word)(micros()-start)<us) __NOP();
}

static volatile unsigned char head, tail, fifo[256];
static Packet packet;
static word used, last, baud = 115200;
static void enqueue(unsigned char ch)
{
    unsigned char next = head + 1;
    if (next != tail) {
        fifo[head] = ch;
        head = next;
    }
}
static void release_bytes(void)
{
    for (word i=0; i<used; ++i)
        enqueue(((unsigned char*)&packet)[i]);
    used=0;
}
// Observe a reserved 16-byte wake sequence without delaying application RX.
// The last four bytes are the little-endian CRC32 of the first twelve.
// This is a single-board maintenance protocol, not authentication.
static const unsigned char wakeToken[] = {0xf9,0x41,0x52,0x34,0x34,0x57,0x41,0x4b,0x45,0x7,0x55,0xaa,0x2c,0x74,0x93,0x2f};
static unsigned wakePos, wakeLast;
void USART1_IRQHandler(void)
{
    word sr=U->SR;
    if (sr & (USART_SR_FE|USART_SR_NE|USART_SR_ORE|USART_SR_PE)) {
        (void)U->DR;
        wakePos=0;
        release_bytes();
        return;
    }
    if (!(sr & USART_SR_RXNE)) return;
    unsigned char ch=U->DR;
    if (ticks-wakeLast>30) wakePos=0;
    wakeLast=ticks;
    if (ch==wakeToken[wakePos]) {
        if (++wakePos==sizeof wakeToken) {
            wakePos=0;
            REQUEST=MAGIC;
            __DSB();
            NVIC_SystemReset();
        }
    } else wakePos=(ch==wakeToken[0]);
    if (baud != 115200) { enqueue(ch); return; }
    if (ticks-last>30) release_bytes();
    last=ticks;
    if (used<4 && ch!=(unsigned char)(SYNC>>(8*used))) {
        release_bytes();
        if (ch!='A') { enqueue(ch); return; }
    }
    ((unsigned char*)&packet)[used++]=ch;
    if (used==8 && packet.cmd!=HELLO && packet.cmd!=STATUS) release_bytes();
    if (used!=sizeof packet) return;
    if (checksum(&packet,sizeof packet-4)!=packet.crc) { release_bytes(); return; }
    used=0;
    if (packet.cmd==HELLO) {
        REQUEST=MAGIC;
        __DSB();
        NVIC_SystemReset();
    }
    reply(&packet,2);
}
int serialAvailable(void)
{
    word mask=__get_PRIMASK();
    __disable_irq();
    if (used && ticks-last>30) release_bytes();
    int count=(unsigned char)(head-tail);
    __set_PRIMASK(mask);
    return count;
}
int serialRead(int peek)
{
    if (!serialAvailable()) return -1;
    int ch=fifo[tail];
    if (!peek) ++tail;
    return ch;
}
void serialBegin(word rate)
{
    if (rate<1200 || rate>115200) return;
    NVIC_DisableIRQ(USART1_IRQn);
    U->CR1=0;
    baud=rate;
    head=tail=used=wakePos=0;
    U->BRR=(24000000u+rate/2)/rate;
    U->CR1=RX|USART_CR1_RXNEIE;
    NVIC_EnableIRQ(USART1_IRQn);
}
word serialWrite(const unsigned char *data, word size)
{
    if (!size) return 0;
    NVIC_DisableIRQ(USART1_IRQn);
    U->CR1=USART_CR1_UE|USART_CR1_TE;
    GPIOA->BSRR=32;
    for (word i=0;i<size;i++) {
        while (!(U->SR & USART_SR_TXE)) {}
        U->DR=data[i];
    }
    while (!(U->SR & USART_SR_TC)) {}
    GPIOA->BRR=32;
    U->CR1=RX|USART_CR1_RXNEIE;
    NVIC_EnableIRQ(USART1_IRQn);
    return size;
}

static int output(unsigned char p) {return p==0 || p==7 || (p>=16 && p<=18);}
// Leave legacy NRST and alternate SWD configurations untouched.
static int keyAvailable(void) {
    return (FLASH->OPTR & (FLASH_OPTR_NRST_MODE | FLASH_OPTR_SWD_MODE)) == FLASH_OPTR_NRST_MODE;
}
static int input(unsigned char p) {return p==32 || p==19 || p==20 || p==21 || p==23;}
void pinMode(unsigned char pin,unsigned char mode)
{
    if (!output(pin) && !input(pin)) return;
    if (mode==1 && input(pin)) return;
    if (pin==32) {
        if (!keyAvailable()) return;
        RCC->IOPENR |= RCC_IOPENR_GPIOCEN;
        (void)RCC->IOPENR;
        GPIOC->MODER &= ~3u;
        GPIOC->PUPDR = (GPIOC->PUPDR & ~3u) | (mode==2 ? 1u : 0u);
        return;
    }
    GPIO_TypeDef *port=pin>=16?GPIOB:GPIOA;
    word shift=2*(pin&15), mask=3u<<shift;
    port->PUPDR=(port->PUPDR&~mask)|((mode==2?1u:0u)<<shift);
    port->MODER=(port->MODER&~mask)|((mode==1?1u:0u)<<shift);
}
void digitalWrite(unsigned char pin,unsigned char value)
{
    if (!output(pin)) return;
    GPIO_TypeDef *port=pin>=16?GPIOB:GPIOA;
    port->BSRR=1u<<((pin&15)+(value?0:16));
}
int digitalRead(unsigned char pin)
{
    if (pin==32) return keyAvailable() ? (GPIOC->IDR & 1u) : 1;
    if (!output(pin) && !input(pin)) return 0;
    GPIO_TypeDef *port=pin>=16?GPIOB:GPIOA;
    return (port->IDR>>(pin&15))&1;
}
extern word _data,_edata,_sidata,_bss,_ebss,_stack;
typedef void (*Func)(void);
extern Func _ctors[],_ectors[];
extern void sketch_main(void);
static void fault(void){GPIOA->BRR=33; GPIOB->BRR=7;for(;;){}}
void Reset_Handler(void){
 __disable_irq();
 SystemInit();
 word *src=&_sidata;
 for(word *p=&_data;p<&_edata;) *p++=*src++;
 for(word *p=&_bss;p<&_ebss;) *p++=0;
 setup_board();
 for (int x=19;x<=23;x++) if(x!=22) pinMode(x,2);
 NVIC_SetPriority(SysTick_IRQn,0);
 NVIC_SetPriority(USART1_IRQn,1);
 NVIC_ClearPendingIRQ(USART1_IRQn);
 NVIC_EnableIRQ(USART1_IRQn);
 __enable_irq();
 for(Func *p=_ctors;p<_ectors;p++)(*p)();
 sketch_main();
 fault();
}
__attribute__((used,section(".vectors"))) const Func vectors[48]={
 (Func)&_stack,Reset_Handler,[2 ... 14]=fault,SysTick_Handler,
 [16 ... 42]=fault,USART1_IRQHandler,[44 ... 47]=fault
};

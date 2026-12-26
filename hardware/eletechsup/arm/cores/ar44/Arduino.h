#pragma once
#include <stdint.h>
#include <stddef.h>
#define X1 21
#define X2 23
#define X3 19
#define X4 20
#define Y1 18
#define Y2 17
#define Y3 16
#define Y4 0
#define KEY 32 // PC0, active LOW, input only on KEY boards
#define LED_BUILTIN 7
#define HIGH 1
#define LOW 0
#define INPUT 0
#define OUTPUT 1
#define INPUT_PULLUP 2
#define digitalPinToInterrupt(p) (-1)
#define interrupts() __asm volatile("cpsie i" ::: "memory")
#define noInterrupts() __asm volatile("cpsid i" ::: "memory")
typedef uint8_t byte;
typedef uint16_t word;
#ifdef __cplusplus
typedef bool boolean;
void setup();
void loop();
extern "C" {
#endif
void pinMode(uint8_t,uint8_t);
void digitalWrite(uint8_t,uint8_t);
int digitalRead(uint8_t);
unsigned long millis(void);
unsigned long micros(void);
void delay(unsigned long);
void delayMicroseconds(unsigned int);
#ifdef __cplusplus
}
#endif
#ifdef __cplusplus
extern "C" {
int serialAvailable(void);
int serialRead(int);
void serialBegin(unsigned);
unsigned serialWrite(const unsigned char*,unsigned);
}
class RS485Serial {
public:
    void begin(unsigned long baud){ serialBegin(baud); }
    size_t readBytes(uint8_t *buf,size_t len){size_t n=0;unsigned long t=millis();while(n<len && millis()-t<timeout){int c=read();if(c>=0){buf[n++]=c;t=millis();}}return n;}
    void setTimeout(unsigned long ms){timeout=ms;}
    unsigned long timeout=1000;
    int available(){return serialAvailable();}
    int read(){return serialRead(0);}
    int peek(){return serialRead(1);}
    void flush(){} // writes already block through the last stop bit
    operator bool() const {return true;}
    size_t write(uint8_t b){return serialWrite(&b,1);}
    size_t write(const uint8_t *p,size_t n){return serialWrite(p,n);}
    size_t print(const char *s){
        size_t n=0;
        while(s[n]) ++n;
        return write((const uint8_t*)s,n);
    }
    size_t print(char c){return write(c);}
    size_t print(unsigned long x){
        char a[11]; char *p=a+sizeof(a);
        do { *--p='0'+x%10; x/=10; } while(x);
        return write((const uint8_t*)p,a+sizeof(a)-p);
    }
    size_t print(long x){if(x>=0)return print((unsigned long)x); write(45); return 1+print(0UL-(unsigned long)x);}
    size_t print(int x){return print((long)x);}
    size_t print(unsigned x){return print((unsigned long)x);}
    size_t println(){return print("\r\n");}
    template<typename T> size_t println(T x){size_t n=print(x);return n+println();}
};
extern RS485Serial Serial;
#endif
#define AR44_AUTO_UPLOAD_071 1

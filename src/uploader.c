// AR44A04 single-board uploader. Windows x64, C11.
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <windows.h>
typedef uint32_t u32;
typedef struct {
  u32 magic, command, index;
  unsigned char bytes[128];
  u32 crc;
} Frame;
typedef struct {
  u32 magic, command, index, status, crc;
} Ack;
_Static_assert(sizeof(Frame) == 144 && sizeof(Ack) == 20, "packet layout");
static HANDLE port;
static unsigned char image[19457];
static u32 crc32(const void *data, unsigned n) {
  const unsigned char *p = data;
  u32 x = ~0u;
  while (n--) {
    x ^= *p++;
    for (int i = 0; i < 8; i++)
      x = (x >> 1) ^ ((0u - (x & 1)) & 0xedb88320u);
  }
  return ~x;
}
static int exchange(u32 command, u32 index, const void *data, unsigned n) {
  Frame f = {0x34345241, command, index, {0}, 0};
  if (command == 3)
    memset(f.bytes, 255, 128);
  if (n)
    memcpy(f.bytes, data, n);
  f.crc = crc32(&f, 140);
  DWORD count = 0;
  if (!PurgeComm(port, PURGE_RXCLEAR) ||
      !WriteFile(port, &f, sizeof f, &count, NULL) || count != sizeof f)
    return -2;
  DWORD start = GetTickCount();
  unsigned char buf[20] = {0};
  while (GetTickCount() - start < (command == 1 ? 260u : 1600u)) {
    unsigned char ch;
    if (!ReadFile(port, &ch, 1, &count, NULL))
      return -2;
    if (!count)
      continue;
    memmove(buf, buf + 1, 19);
    buf[19] = ch;
    Ack a;
    memcpy(&a, buf, 20);
    if (a.magic == 0x214b4341 && a.command == command && a.index == index &&
        a.crc == crc32(buf, 16))
      return a.status ? 1 : 0;
  }
  return -1;
}
static int line(unsigned rate, unsigned parity) {
  DCB d = {0};
  d.DCBlength = sizeof d;
  d.BaudRate = rate;
  d.fBinary = TRUE;
  d.ByteSize = 8;
  d.Parity = parity;
  d.fParity = parity != NOPARITY;
  d.StopBits = ONESTOPBIT;
  d.XonChar = 17;
  d.XoffChar = 19;
  return SetCommState(port, &d);
}
static int connectBoard(void) {
  const unsigned rates[]={9600,19200,38400,57600,115200,4800,2400,1200};
  const unsigned modes[]={NOPARITY,EVENPARITY,ODDPARITY};
  const unsigned char wake[]={0xf9,0x41,0x52,0x34,0x34,0x57,0x41,0x4b,0x45,0x7,0x55,0xaa,0x2c,0x74,0x93,0x2f};
  puts("Connecting to AR44A04 (one isolated board only)...");
  for (int i=0;i<2;i++) if (!exchange(1,0,NULL,0)) return 1;
  for (unsigned i=0;i<8;i++) for (unsigned j=0;j<3;j++) {
    if (rates[i]==115200 && !j) continue;
    DWORD count=0;
    printf("Trying %u 8%c1\n",rates[i],"NEO"[j]);
    if (!line(rates[i],modes[j])) continue;
    if (!WriteFile(port,wake,sizeof wake,&count,NULL) || count!=sizeof wake ||
        !FlushFileBuffers(port)) return 0;
    Sleep(80);
    if (!line(115200,NOPARITY)) return 0;
    if (!exchange(1,0,NULL,0)) return 1;
  }
  puts("Recovery: hold KEY while powering on for 0.5 s. Release when LED lights. Keep USB connected.");
  for (int i=0;i<40;i++) if (!exchange(1,0,NULL,0)) return 1;
  return 0;
}
static int upload(unsigned size) {
  if (!connectBoard()) {
    puts("No bootloader ACK. Check the port, power and A/B wiring.");
    return 1;
  }
  puts("Bootloader connected at 115200 8N1. Uploading firmware...");
  u32 info[] = {size, crc32(image, size)};
  if (exchange(2, 0, info, 8)) {
    puts("BEGIN failed.");
    return 1;
  }
  for (unsigned i = 0; i < size; i += 128) {
    if (exchange(3, i / 128, image + i, size - i > 128 ? 128 : size - i)) {
      printf("Page %u failed. Restart upload.\n", i / 128);
      return 1;
    }
  }
  if (exchange(4, 0, NULL, 0)) {
    puts("Firmware verification failed.");
    return 1;
  }
  puts("CRC32 verified.");
  if (exchange(5, 0, NULL, 0)) {
    puts("Missing RUN acknowledgement.");
    return 1;
  }
  puts("RUN acknowledged. Upload successful.");
  return 0;
}
int wmain(int argc, wchar_t **argv) {
  setvbuf(stdout, NULL, _IONBF, 0);
  if (argc != 3) {
    puts("Usage: ar44upload COM4 sketch.bin");
    return 1;
  }
  const wchar_t *name = argv[1];
  if (!wcsncmp(name, L"\\\\.\\", 4))
    name += 4;
  if (wcslen(name) < 4 || wcslen(name) > 10 || _wcsnicmp(name, L"COM", 3) ||
      wcsspn(name + 3, L"0123456789") != wcslen(name + 3)) {
    puts("Invalid COM port");
    return 1;
  }
  FILE *file = _wfopen(argv[2], L"rb");
  if (!file) {
    puts("Cannot open APP file.");
    return 1;
  }
  unsigned size = fread(image, 1, sizeof image, file);
  int error = ferror(file);
  fclose(file);
  u32 vector[2];
  memcpy(vector, image, 8);
  if (error || size < 192 || size > 19456 || vector[0] <= 0x20000000 ||
      vector[0] > 0x20000bf8 || (vector[0] & 7) || !(vector[1] & 1) ||
      vector[1] < 0x080010c0 || vector[1] >= 0x08001000 + size) {
    puts("Invalid AR44 APP size or vectors.");
    return 1;
  }
  wchar_t path[32] = L"\\\\.\\";
  wcscat(path, name);
  port = CreateFileW(path, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING,
                     0, NULL);
  if (port == INVALID_HANDLE_VALUE) {
    printf("Cannot open port (Windows error %lu). Close Serial Monitor.\n",
           GetLastError());
    return 1;
  }
  DCB d = {0};
  d.DCBlength = sizeof d;
  d.BaudRate = 115200;
  d.fBinary = TRUE;
  d.ByteSize = 8;
  d.Parity = NOPARITY;
  d.StopBits = ONESTOPBIT;
  d.XonChar = 17;
  d.XoffChar = 19;
  COMMTIMEOUTS t = {0, 0, 20, 0, 2000};
  int result = 1;
  if (SetCommState(port, &d) && SetCommTimeouts(port, &t))
    result = upload(size);
  else
    puts("Serial configuration failed.");
  CloseHandle(port);
  return result;
}

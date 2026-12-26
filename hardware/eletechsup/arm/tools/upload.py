"""AR44A04 single-board RS485 updater. Python 3.9+."""
import argparse, struct, time, zlib
import sys
if __name__=="__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    sys.stderr.reconfigure(encoding="utf-8")
from pathlib import Path

def frame(cmd, index=0, data=b''):
    head = struct.pack('<4sII128s', b'AR44', cmd, index, data)
    return head + struct.pack('<I', zlib.crc32(head))

def exchange(port, cmd, index=0, data=b''):
    port.reset_input_buffer()
    port.write(frame(cmd, index, data))
    port.flush()
    end = time.monotonic() + (0.24 if cmd in (1,6) else 1.5)
    buf = bytearray()
    while time.monotonic() < end:
        buf.extend(port.read(1))
        if len(buf) >= 20 and buf[-20:-16] == b'ACK!':
            c,i,status,crc = struct.unpack('<4I',buf[-16:])
            if (c,i)==(cmd,index) and zlib.crc32(buf[-20:-4])==crc:
                return status
    raise TimeoutError(f'No ACK for cmd={cmd} page={index} RX={len(buf)} B {buf[:20].hex()}')

def check(data):
    if not 192 <= len(data) <= 19456:
        raise ValueError('Invalid length')
    sp,pc = struct.unpack_from('<II', data)
    if sp%8 or not 0x20000000 < sp <= 0x20000bf8 or not pc&1 or not 0x80010c0 <= pc < 0x8001000+len(data):
        raise ValueError('Invalid vectors: require AR44 APP linked at 0x08001000')

def upload(port, data, log=print, progress=lambda n:None):
    check(data)
    log('Connecting to AR44A04 (one isolated board only)...')
    wake = bytes.fromhex("f94152343457414b450755aa2c74932f")
    def hello():
        try:
            return exchange(port,1)==0
        except TimeoutError:
            return False
    def connect():
        if hello() or hello():
            return True
        for rate in (9600,19200,38400,57600,115200,4800,2400,1200):
            for parity in 'NEO':
                if rate==115200 and parity=='N':
                    continue
                log(f'Trying {rate} 8{parity}1')
                try:
                    port.baudrate=rate
                    port.parity=parity
                    if port.write(wake)!=len(wake):
                        raise IOError('Short wake write')
                    port.flush()
                    time.sleep(0.08)
                finally:
                    port.parity='N'
                    port.baudrate=115200
                if hello():
                    return True
        log('Recovery: hold KEY while powering on for 0.5 s. Release when LED lights. Keep USB connected.')
        return any(hello() for _ in range(40))
    if not connect():
        raise TimeoutError('No bootloader ACK. Check the serial port, power and A/B wiring.')
    log('Bootloader connected at 115200 8N1')
    def send(cmd,index=0,payload=b''):
        status=exchange(port,cmd,index,payload)
        if status:
            raise RuntimeError(f'CMD={cmd} INDEX={index} NACK={status}; retry from the beginning')
    crc=zlib.crc32(data)
    log(f'BEGIN · {len(data)} B · CRC32 {crc:08X}')
    send(2,0,struct.pack('<II',len(data),crc))
    for n in range(0,len(data),128):
        send(3,n//128,data[n:n+128].ljust(128,b'\xff'))
        done=min(n+128,len(data))
        progress(95*done/len(data))
        log(f'PAGE {n//128:03} ACK · {done}/{len(data)}')
    send(4)
    progress(98)
    log('FINISH · Device CRC verified')
    send(5)
    log('RUN · Start acknowledged')
    progress(100)
    return True

def run(device,data=None,log=print,progress=lambda n:None):
    import serial
    if data is not None:
        check(data)
    log(device+' · 115200 8N1')
    with serial.Serial(device,115200,timeout=.02,write_timeout=2) as port:
        if data is not None:
            return upload(port,data,log,progress)
        s=exchange(port,6)
        log(f'STATUS={s} · '+{2:'APP',3:'Bootloader',4:'APP startup'}.get(s,'unknown'))
        return s in (2,3)

if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('port')
    parser.add_argument('bin',nargs='?',type=Path)
    args=parser.parse_args()
    try:
        if not run(args.port,args.bin.read_bytes() if args.bin else None):
            raise SystemExit(2)
    except Exception as exc:
        parser.exit(1,str(exc)+'\n')

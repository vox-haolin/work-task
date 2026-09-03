import serial, time

ser = serial.Serial('/dev/ttyUSB0', 115200, timeout=0.5)

def crc8(data):

    crc = 0

    for b in data:

        crc ^= b

        for _ in range(8):

            crc = ((crc << 1) ^ 0x07) & 0xFF if crc & 0x80 else (crc << 1) & 0xFF

    return crc

def send_frame(cmd, data=b''):

    frame = bytes([0xAA, 0x55, cmd, len(data)]) + data

    frame += bytes([crc8(frame[2:])])

    ser.write(frame)

    return ser.read(8)

def wait_ack(cmd, retry=3):

    for _ in range(retry):

        resp = send_frame(cmd)

        if resp and resp[2] == (0x80 | cmd):

            return True

        time.sleep(0.5)

    return False

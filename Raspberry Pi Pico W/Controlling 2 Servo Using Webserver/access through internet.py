import socket
import time
import network
from machine import Pin

servoPin1=18
servoPin2=19

servo1=machine.PWM(machine.Pin(servoPin1))
servo2=machine.PWM(machine.Pin(servoPin2))
servo1.freq(50)
servo2.freq(50)

wifi=network.WLAN(network.STA_IF)
wifi.active(True)

wifi.connect('Quant','qeuh1278')

while wifi.isconnected()==False:
    print('Waiting for Connection . . .')
    time.sleep(1)
wifiInfo=wifi.ifconfig()
print(wifiInfo)
ServerIP=wifiInfo[0]
ServerPort=2222
bufferSize=1024
UDPServer=socket.socket(socket.AF_INET,socket.SOCK_DGRAM)
UDPServer.bind((ServerIP,ServerPort))
print('UDP Server Up and Waiting . . .')
while True:
    #Recieving Data From Client
    message,address=UDPServer.recvfrom(bufferSize)
    messageDecoded=message.decode('utf-8')
    print('MESSAGE RECEIVED:',messageDecoded,'From',address[0])
    controlserv=messageDecoded.split(',')
    print(messageDecoded)
    angle1=int(controlserv[0])
    angle2=int(controlserv[1])
    
    servo1.duty_u16(int(6553/180*angle1+1638))
    servo2.duty_u16(int(6553/180*angle2+1638))
    time.sleep(.1)

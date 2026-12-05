# use web interface to control an LED

import utime
import network
import socket
import urequests
from machine import Pin

ssid = 'PicoW The Microcontroller Network'
password = 'password'

ap = network.WLAN(network.AP_IF)
ap.config(essid=ssid, password=password)
ap.active(True)

# wait for wifi to go active
wait_counter = 0
while ap.active() == False:
    print("waiting " + str(wait_counter))
    time.sleep(0.5)
    pass

print('WiFi active')
status = ap.ifconfig()
pico_ip = status[0]
print('ip = ' + status[0])

# Open socket
# addr = socket.getaddrinfo('0.0.0.0', 80)[0][-1]
addr = (pico_ip, 80)
s = socket.socket()
s.bind(addr)
s.listen(1)
print('listening on', addr)

led1 = Pin('WL_GPIO0', Pin.OUT)
led1.off()
led2 = Pin('GPIO14', Pin.OUT)
led2.off()
led3 = Pin('GPIO15', Pin.OUT)
led3.off()
led_state1 = False
led_state2 = False
led_state3 = False

# main loop
while True:
    client, client_addr = s.accept()
    raw_request = client.recv(1024)
    # translate byte string to normal string variable
    raw_request = raw_request.decode("utf-8")
    print(raw_request)

    # break request into words (split at spaces)
    request_parts = raw_request.split()
    http_method = request_parts[0]
    request_url = request_parts[1]

    if request_url.find("/ledon1") != -1:
        # turn LED on
        led_state1 = True
        led1.on()
    elif request_url.find("/ledoff1") != -1:
        # turn LED off
        led_state1 = False
        led1.off()
        
        
        
        
    elif request_url.find("/ledon2") != -1:
        # turn LED on
        led_state2 = True
        led2.on()
    elif request_url.find("/ledoff2") != -1:
        # turn LED off
        led_state2 = False
        led2.off()
        
        
        
    elif request_url.find("/ledon3") != -1:
       # turn LED on
        led_state3 = True
        led3.on()
    elif request_url.find("/ledoff3") != -1:
        # turn LED off
        led_state3 = False
        led3.off()      
    else:
        # do nothing
        pass

    led_state_text1 = "OFF"
    led_state_text2 = "OFF"
    led_state_text3 = "OFF"
    if led_state1:
        led_state_text1 = "ON"
    elif led_state2:
        led_state_text2 = "ON"
    elif led_state3:
        led_state_text3 = "ON"    
        
    html ="""<!DOCTYPE html>
    <html>
    <head>
    <title>Raspberry Pi Pico Simple LED</title>
    </head>
    <body>
    <p>Click the buttons to control the LED</p>
    <p>Control the OnBoard LED</p>
    <input type="button" onclick="document.location='/ledon1'" value="TURN LED ON"/>
    <p></p>
    <input type="button" onclick="document.location='/ledoff1'" value="TURN LED OFF"/>
    <p>Control the External LED 1</p>
    <input type="button" onclick="document.location='/ledon2'" value="TURN LED ON"/>
    <p></p>
    <input type="button" onclick="document.location='/ledoff2'" value="TURN LED OFF"/>
    <p></p>
    <p>Control the External LED 2</p>
    <input type="button" onclick="document.location='/ledon3'" value="TURN LED ON"/>
    <p></p>
    <input type="button" onclick="document.location='/ledoff3'" value="TURN LED OFF"/>
    <p></p>
    <p>The  OnBoard LED is **ledState1**</p>
    <p>The External 1 LED is **ledState2**</p>
    <p>The External 2 LED is **ledState3**</p>
    </body>
    </html>"""

    html = html.replace('**ledState1**', led_state_text1)
    html = html.replace('**ledState2**', led_state_text2)
    html = html.replace('**ledState3**', led_state_text3)
    client.send(html)
    client.close()
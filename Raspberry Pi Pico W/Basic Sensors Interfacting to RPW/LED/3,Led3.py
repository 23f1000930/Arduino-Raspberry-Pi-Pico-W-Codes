from machine import Pin,Timer
led=Pin("LED",Pin.OUT)
timer=Timer()
def blink(timer):
    led.toggle()
timer.init(freq=1,mode=Timer.PERIODIC,callback=blink)
"""from machine import Pin, Timer: This line imports the Pin and Timer classes from the machine module. These classes are used to interact with hardware components like GPIO pins and timers on microcontrollers.

led = Pin("LED", Pin.OUT): This line initializes a GPIO pin named "LED" as an output pin. The Pin.OUT argument specifies that the pin will be used for output (i.e., to control an LED).

timer = Timer(): This line creates a new Timer object.

def blink(timer): This line defines a function named blink that takes a single argument timer. This function will toggle the state of the LED each time it's called.

timer.init(freq=1, mode=Timer.PERIODIC, callback=blink): This line initializes the timer with the following parameters:

freq=1: Sets the frequency of the timer to 1 Hz, meaning the callback function (blink) will be called once per second.
mode=Timer.PERIODIC: Sets the timer mode to periodic, meaning it will repeatedly call the callback function at the specified frequency.
callback=blink: Specifies the function (blink) to call each time the timer triggers."""
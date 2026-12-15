# 002 Led and first custom program
[2026-11-20]

A couple of days off this project because I had a huge deadline to take care of. Thankfully, I manage to finish it! Even though the deadline was the focus, I had time to make a small inventory of the components and tools that I have. I also soldered the ESP32-C3 terminals and brought it home. Also brought the leds, resistors and other stuff that would allow me to test things out! Specially the GPIO's. 

I also brought a display from another project that I might be able to use it to test things here while the one I bought in AliExpress doesn't arrive. One thing was learned with this: I need to use the heat gun in the PCB to desolder the ground pin. I wish I learned this before, would've saved a PCB. Kind feel a bit dumb for this, should've known. Well. Learned a new thing!

The main goal for this day was to get something work with GPIO's. And why not some LEDs? They're easy to set-up and controlling them should also be easy enough, since I'd be only controlling the voltage level of the GPIO. As a side quest, I also wanted to get a button working, so I thought it'd be nice if the button alternated the leds blinking pattern.

In order to do these things I decided to use the ESP-IDF. I had five different colors of LEDs, so I decided too use one of each, each to their own GPIO:

| LED Color | GPIO |
| --- | --- |
| RED | GPIO 3 |
| YELLOW | GPIO 4 |
| GREEN | GPIO 5 |
| BLUE | GPIO 6 |
| WHITE | GPIO 7 |

I connected each LED to a 1k Ohm resistor and then to the ground. GPIO on HIGH, LED goes on. GPIO on LOW, LEDs goes off. Doing this, I could start working on the programming part, and its where the specifics of working with the ESP32 come.

Before creating a function to setup all the start-up configuration, I wrote some definitions. 

```#define L_RED 3
#define L_YELLOW 4
#define L_GREEN 5
#define L_BLUE 6
#define L_WHITE 7
#define GPIO_OUTPUT_PINS ((1ULL << L_RED)  | (1ULL << L_YELLOW) | (1ULL << L_GREEN)| (1ULL << L_WHITE) | (1ULL << L_BLUE))
```

And used them when I configured the GPIO pins:

```
gpio_config_t ledsConfigs = {
    .mode = GPIO_MODE_OUTPUT,              // defines if pin is output or imput
    .pull_down_en = GPIO_PULLDOWN_DISABLE, // enables or disables pulldown
    .pull_up_en = GPIO_PULLUP_DISABLE,     // enables or disables pullup
    .intr_type = GPIO_INTR_DISABLE,        // defines the type of interruption (disabled)
    .pin_bit_mask = GPIO_OUTPUT_PINS       // which pins are to receive this configuration
};
gpio_config(&ledsConfigs);
```
The documentation link for this function is [here](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c3/api-reference/peripherals/gpio.html#_CPPv411gpio_configPK13gpio_config_t). The inputs and what they are can be seen there! 

The GPIO_OUTPUT_PINS definition uses this bit-mask. [1ULL << L_RED] -> This shifts bits to the correct chosen position. After starting up, I initialize all LEDs in LOW.

```
gpio_set_level(L_RED, 0);
gpio_set_level(L_YELLOW, 0);
gpio_set_level(L_GREEN, 0);
gpio_set_level(L_WHITE, 0);
gpio_set_level(L_BLUE, 0);
```

Then, since I wanted to organize the patterns, I decided to create a function that received as inputs the desired output in an order. This way I could call this function and now having to write 5 lines every time I wanted to change the pattern. 

```
void set_leds(int red, int yellow, int green, int blue, int white) {
    gpio_set_level(L_RED, red);
    gpio_set_level(L_YELLOW, yellow);
    gpio_set_level(L_GREEN, green);
    gpio_set_level(L_BLUE, blue);
    gpio_set_level(L_WHITE, white);
}
```

So if I sent this:

```
set_leds(1,0,0,0,0);
```

Only the red LED would light up! Nice. Now creating new patterns. Here I admit. I went "brute-forcy". I wanted to play by creating different patterns for testing (And I did, you only see the final ones! XD) So I didn't worry to much about the efficiency of this functions. The main idea here is to encapsulate a whole pattern. And the first one I called "running light":

```
void pattern1(Button *b) {
    set_leds(1,0,0,0,0);
    if (wait_and_verify(200, b)) return;

    set_leds(0,1,0,0,0);
    if (wait_and_verify(200, b)) return;

    set_leds(0,0,1,0,0);
    if (wait_and_verify(200, b)) return;

    set_leds(0,0,0,1,0);
    if (wait_and_verify(200, b)) return;

    set_leds(0,0,0,0,1);
    if (wait_and_verify(200, b)) return;
}
```

The second one is "blink everyone":

```void pattern2(Button *b) {
    set_leds(1,1,1,1,1);
    if (wait_and_verify(350, b)) return;

    set_leds(0,0,0,0,0);
    if (wait_and_verify(350, b)) return;
}
```

And the third one is "onda!" which is 'wave' in portuguese:

```
void pattern3(Button *b) {
	set_leds(1,0,0,0,1);
	if (wait_and_verify(200, b)) return;
	set_leds(0,0,1,1,0);
	if (wait_and_verify(200, b)) return;
	set_leds(1,0,0,0,1);
	if (wait_and_verify(200, b)) return;
	set_leds(0,0,1,1,0);
	if (wait_and_verify(200, b)) return;
	
	set_leds(0,1,0,0,0);
	if (wait_and_verify(200, b)) return;
	set_leds(0,0,0,0,0);
	if (wait_and_verify(200, b)) return;
	set_leds(0,1,0,0,0);
	if (wait_and_verify(200, b)) return;
	set_leds(0,0,0,0,0);
	if (wait_and_verify(200, b)) return;
	
	set_leds(0,0,1,0,1);
	if (wait_and_verify(200, b)) return;
	set_leds(1,0,0,1,0);
	if (wait_and_verify(200, b)) return;
	set_leds(0,0,1,0,1);
	if (wait_and_verify(200, b)) return;
	set_leds(1,0,0,1,0);
	if (wait_and_verify(200, b)) return;
	
	set_leds(0,1,0,0,0);
	if (wait_and_verify(200, b)) return;
	set_leds(1,0,1,1,1);
	if (wait_and_verify(200, b)) return;
	set_leds(0,1,0,0,0);
	if (wait_and_verify(200, b)) return;
	set_leds(1,0,1,1,1);
	if (wait_and_verify(200, b)) return;
	set_leds(0,0,0,0,0);
	if (wait_and_verify(200, b)) return;
	
}
```

Notice that the thing that repeats inside each pattern are the functions they use: set_leds() and wait_and_verify(), which is another function I made and let's talk about why.

First, I was using vTaskDelay() ([click for reference](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c3/api-reference/system/freertos_idf.html#_CPPv410vTaskDelayK10TickType_t)) to create the delay between LEDs. The combination of pdMS_TO_TICKS() with vTaskDelay() allowed me to create something that would make the system wait X amount of milliseconds to led the LED ON before changing the state. There was a problem with the button though: The way things were programmed, the button would only be verified after a pattern ended, never during it. Before I talk about this problem exactly, let me show how the button was programmed.

This is goes inside the setup function I mentioned before. Here I decided to use a pull-up button. So when the button is NOT pressed, the GPIO is HIGH. When it is pressed, the GPIO is LOW. Another important configuration is the use of `HIGH-LOW' transition interruption. That is, I wanted to detect when the button was pressed, in other words, when the signal in the GPIO went from HIGH to LOW.

```
gpio_config_t buttonConfigs = {
    .mode = GPIO_MODE_INPUT,
    .pull_down_en = GPIO_PULLDOWN_DISABLE,
    .pull_up_en = GPIO_PULLUP_ENABLE,
    .intr_type = GPIO_INTR_NEGEDGE,
    .pin_bit_mask = GPIO_INPUT_PINS
};
```
Ok. So I was talking about how it was bad that I was checking the button only in-between whole pattern executions. If you were fast enough (or the pattern was long enough) and you pressed the button during the pattern execution, nothing would happen. The signal would need to be LOW in that moment the button is checked. And how to solve this? That's where interruption comes!

An interrupt is a mechanism that signals the CPU when an event requires attention. Instead of continuously checking whether something happened, the CPU can execute its normal program and respond when an interrupt occurs. When an interrupt is handled, the CPU temporarily suspends the current execution, saves the context needed to resume it, and executes a specific function called an Interrupt Service Routine (ISR). After the ISR finishes, normal execution resumes.

This is exactly what we needed for the button: we could register a button press even while a LED pattern was being executed. To use the interruption an handler on the GPIO needs to be assigned:

```
gpio_install_isr_service(0);
gpio_isr_handler_add(BUTTON, button_isr_handler, NULL);
```
You can check the the documentation [here](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c3/api-reference/peripherals/gpio.html#_CPPv424gpio_install_isr_servicei), and [here](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c3/api-reference/peripherals/gpio.html#_CPPv420gpio_isr_handler_add10gpio_num_t10gpio_isr_tPv)
And, of course, the function that is called when it happens!

```
static void IRAM_ATTR button_isr_handler(void *arg) // IRAM_ATTR: where the interruption is to be saved
{
    b.event = 1;
    b.buttonInterruptTime = esp_timer_get_time();
}
```
_Review from the future: I came back to this later because a lot of this code was alien to me. So I did some research, re-read documentation and looked for other sources. [here](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c3/api-reference/peripherals/gpio.html) in the 'gpio_isr_handler_add' part, its said that I wouldn't need to declare IRAM_ATTR anymore unless I used other options to declare the ISR service (RAM flags), which I didn't. So I didn't need it, but having it doesn't break it._

What's the interruption doing here? It's activating a flag in our button-struct. That 1 means we got an event! The button was pressed! And we also grab the time it happened, we're going to use it!    

After this, we got this behavior: Now we know if the button is pressed at any moment of the program execution. But that doesn't mean that the current pattern is going to be automatically canceled, we still need to change the state. The interruption here was used to detect the button anytime.

Actually, talking about the button, we need to talk about the debounce. It was the first thing I thought when I decided to put a button. But with the interruption, how was I going to implement it? To organize things, I made a struct to create a 'button object' and initialized it.

```
typedef struct Button {
    int pin;     // pin associated to the button
    volatile int event;   // if an event happened and was not dealt with
    float debounceDelay;   // minimum delay to validade the event
    volatile int64_t buttonInterruptTime; // time of the last interruption
} Button;

Button b = {
    .pin = BUTTON,
    .event = 0,
    .debounceDelay = 50000,   // 50ms
    .buttonInterruptTime = 0
};
```
_Review from the future: During my studies I found [this book](https://engs28book.thayer.dartmouth.edu/engs28-embedded-systems). Reading [this part](https://engs28book.thayer.dartmouth.edu/subsec-timers-ref-isr) made me discover that I should declare variables that are shared between ISR and main as volatile. That is why the key word is here but you might not see it in the code. (I already freed the space on the breadboard for the next step of the project) Nevertheless, this is enough just because I'm not doing anything complex with interruptions. From what I read, I need to think on using lines and put more thought on how to use ISRs. For what I'm doing NOW this is enough, but I expect to study IST again in a more deeper way in later steps of the project._

And then, the implementation of the debounce:

```
int button_pressed(Button *b) {
    if ((b->event == 1) &&
        ((esp_timer_get_time() - b->buttonInterruptTime) > b->debounceDelay)) {
        b->event = 0;
        if (gpio_get_level(b->pin) == 0) {
            return 1;
        }
    }
    return 0;
}
```

Two main verifications in this function: 
- Is there a registered event and enough time went since the last interruption?
- Is the button still pressed? (Pull-up! So button pressed = LOW!)

This second verification is the 'debounce'. It waits for 50 ms after the interruption and then checks whether the button is still pressed. This helps us filter out the short electrical fluctuations caused by mechanical bouncing.

Now the problem is: How do we interrupt the execution of a pattern? We already know when the button is pressed. We turn on the button flag, but we still do not change which pattern is being executed. To solve this problem, this function was created:

```
int wait_and_verify(float time2wait, Button *b) {
    int step = 5;

    for (int i = 0; i < time2wait; i += step) {
        vTaskDelay(pdMS_TO_TICKS(step));

        if (button_pressed(b) == 1) {
            currentPattern = change_pattern(currentPattern);
            return 1;
        }
    }

    return 0;
}
```

This function transforms an interval into very small ones. Instead of waiting for the entire interval at once, the function breaks it into smaller 5 ms intervals. After each interval, it checks whether a valid button press has occurred. If it was, it uses another function to change the pattern accordingly. Also, the output of 'wait_and_verify' function acts as a signal: returns 1 if the button was pressed and the current pattern should stop being executed, returns 0 if the button was not pressed and the pattern should continue.

I feel like this could be done better, but this way was easier to see how the program works. So I decided to leave it like this for now.

The function that changes the pattern is simples. It just checks whether the last pattern was reached or not. Since every button press just goes to the next pattern, something to return to the first one was needed:

```
int change_pattern(int currentPattern) {
    currentPattern++;

    if (currentPattern > 3) {
        currentPattern = 1;
    }

    return currentPattern;
}
```
And last, but not least important, the main loop:

```
void app_main(void) {
    setup_config();

    while (1) {
        switch (currentPattern) {
            case 1:
                pattern1(&b);
                break;

            case 2:
                pattern2(&b);
                break;

            case 3:
                pattern3(&b);
                break;
        }
    }
}
```

The veredict? It's a mess! But it works and it's my initial mess. I got a lot used to create object and classes when learning to programming with Python and also in my earlier gaming projects in LUA. Maybe I could've used more here, but in the end I made the button structure with this in mind. There is still a lot more to take into account, but the goal at first was to just make the LEDs blink and I got to add patterns, a button, pullup, pulldown, and somewhat an interruption. 

An interrupt does not automatically change the behavior of the application. It only provides a mechanism to respond to an event. The application still needs to decide what to do with that event. In our case, the ISR registers the button press, while the main task validates it, updates the current pattern, and stops the previous pattern.

<p align="center">
  <a href="https://www.youtube.com/watch?v=m2w2THHmeB8">
    <img src="https://img.youtube.com/vi/m2w2THHmeB8/hqdefault.jpg" alt="Led Party - ESP32-C3" width="480" />
  </a>
  <br />
  <em>Demo: Led Party - ESP32-C3 (click to watch! :D)</em>
</p>
#include <PicoHM01B0.h>

// this example code works on an Arducam Pico4ML board

PicoHM01B0 Camera;

uint8_t buffer[324][324] __attribute__((aligned(4)));

void setup()
{
  // set up the initial configuration: pin numbers, orientation
  PicoHM01B0_config config;
  config.i2c_dat_gpio = 4;
  config.i2c_clk_gpio = 5;
  config.vsync_gpio = 16;
  config.d0_gpio = 6;
  config.pclk_gpio = 14;
  config.mclk_gpio = 3;
  config.bus_4bit = false;
  config.flip_vertical = false;
  config.flip_horizontal = false;

  Camera.begin(config);

  // start streaming at 25Hz, full resolution
  Camera.start_streaming(25, false, true);

  // immediately start the capture of the first frame
  Camera.start_capture(buffer[0]);

  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop()
{
  static uint last_stamp;
  uint m;

  // wait for the frame transfer to finish
  Camera.wait_for_frame();

  Serial.println("");

  // do processing here that requires the frame to not be overwritten
  int total = 0;
  for (int y = 0; y < 244; y += 4){ //324 when full frame
    for (int x = 0; x < 324; x += 4){
      uint8_t lum = buffer[y][x];
      total += lum;
      if((y % 8) == 0 && (x % 8) == 0){
        if(lum == 0){
          Serial.print("  ");
        }else if(lum < 0x20){
          Serial.print(".`");
        }else if(lum < 0x40){
          Serial.print("::");
        }else if(lum < 0x80){
          Serial.print("++");
        }else if(lum < 0xa0){
          Serial.print("i!");
        }else if(lum < 0xc0){
          Serial.print("ll");
        }else if(lum < 0xe0){
          Serial.print("wm");
        }else{
          Serial.print("WM");
        }
      }
    }
    if(y % 8 == 0){
    Serial.println("");

    }
  }
  // as soon as the frame buffer is not required, start a new capture
  Camera.start_capture(buffer[0]);

  // do more processing or communications here that doen't need the
  // frame buffer any more
  Serial.print("total luminosity: ");
  Serial.print(total);

  m = micros();
  Serial.print(", time ");
  Serial.print(m - last_stamp);
  Serial.println(" us");
  last_stamp = m;
  digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

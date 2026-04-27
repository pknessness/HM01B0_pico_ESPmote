#include <PicoHM01B0.h>

// this example code works on an Arducam Pico4ML board
// https://github.com/pmarques-dev/PicoHM01B0/tree/main?tab=readme-ov-file

PicoHM01B0 Camera;

#define DILATION_SQUARE_RADIUS 5
#define MASS_CALCULATION_RADIUS 20
#define CONGREGATION_RADIUS 20
#define PIXEL_THRESHOLD 64

uint8_t buffer[324][324] __attribute__((aligned(4))); //can i change this to 244 324
// uint8_t result[81,81]; //can i change this to 61 81
uint8_t packet[14];

// UART Serial2(11, 12, NC, NC);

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
  Serial2.begin(115200);
}

uint8_t mode = 1;
struct ir_data{
  uint16_t x;
  uint16_t y;
  uint8_t size;
  uint8_t intensity;
};

ir_data points[4];
uint8_t slots[4] = {0};

void loadBuffer(uint8_t* destination, int pointIndex){
  if(slots[pointIndex] == 0){
    memset(destination, 0xFF, 3);
  }else{
    memset(destination, (points[pointIndex].x & 0xFF), 1);
    memset(destination+1, (points[pointIndex].y & 0xFF), 1);
    memset(destination+2, ((points[pointIndex].y & 0x0300) >> 2) | ((points[pointIndex].x & 0x0300) >> 4) | (points[pointIndex].size & 0x0F), 1);
  }
}

void loop()
{
  static uint last_stamp;
  uint m;

  // wait for the frame transfer to finish
  Camera.wait_for_frame();

  Serial.println("");

  memset(points, 0, sizeof(ir_data) * 4);
  memset(slots, 0, 4);

  //4x less precise to find general location of blob
  for(int xu = 0; xu < 81; xu++){
    for(int yu = 0; yu < 61; yu++){
      uint8_t startx = max(0,xu - DILATION_SQUARE_RADIUS);
      uint8_t endx = min(80,xu + DILATION_SQUARE_RADIUS);
      uint8_t starty = max(0,yu - DILATION_SQUARE_RADIUS);
      uint8_t endy = min(60,yu + DILATION_SQUARE_RADIUS);

      uint8_t maximal = 0;
      for(int i = startx; i < endx; i ++){
        for(int j = starty; j < endy; j ++){
          uint8_t pixel = buffer[j*4][i*4];
          if(maximal < pixel){
            maximal = pixel;
          }
        }
      }
      // result[yu][xu] = maximal
      if(maximal == buffer[yu*4][xu*4] && buffer[yu*4][xu*4] > PIXEL_THRESHOLD){
        //Serial.printf("Point: %u,%u [%u]\n", xu*4,yu*4,maximal);
        int lowest = 0;
        bool filled = false;
        for(int i = 0; i < 4; i ++){
          if(slots[i] == 0){
            points[i].x = uint16_t(xu*4*3.2);
            points[i].y = uint16_t(yu*4*3.2);
            points[i].size = 2;
            points[i].intensity = buffer[yu*4][xu*4];
            slots[i] = 1;
            filled = true;
            break;
          }else if((points[i].y - (yu*4) < CONGREGATION_RADIUS) && (points[i].x - (xu*4) < CONGREGATION_RADIUS)){
            
          }else{
            if(points[lowest].intensity > points[i].intensity){
              lowest = i;
            }
          }
        }
        if(!filled && points[lowest].intensity < buffer[yu*4][xu*4]){
            points[lowest].x = uint16_t(xu*4*3.2);
            points[lowest].y = uint16_t(yu*4*3.2);
            points[lowest].size = 2;
            points[lowest].intensity = buffer[yu*4][xu*4];
        }
      }
    }
  }

  // Serial.printf("%u,%u %u,%u %u,%u %u,%u\n",points[0].x,points[0].y,points[1].x,points[1].y,points[2].x,points[2].y,points[3].x,points[3].y);

  // as soon as the frame buffer is not required, start a new capture
  Camera.start_capture(buffer[0]);

  // do more processing or communications here that doen't need the
  // frame buffer any more

  m = micros();
  // Serial.print(", time ");
  // Serial.print(m - last_stamp);
  // Serial.println(" us");
  last_stamp = m;
  digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));

  memset(packet, 0, 14);
  packet[0] = 0x55;
  packet[13] = 0xa5;
  loadBuffer(packet+1,0);
  loadBuffer(packet+4,1);
  loadBuffer(packet+7,2);
  loadBuffer(packet+10,3);

  Serial2.write(packet,14);
  Serial.printf("%x %x %x %x %x %x %x %x %x %x %x %x %x %x\n",packet[0],packet[1],packet[2],packet[3],packet[4],packet[5],packet[6],packet[7],packet[8],packet[9],packet[10],packet[11],packet[12],packet[13],14);
}

//packet layout:
//0x55 11 11 11 22 22 22 33 33 33 44 44 44

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// ============== const ================

// One wire port 4 
#define ONE_WIRE_BUS 4

// measurement
#define VOLTAGE_ANALOG_CONST 0.0013939393
#define VOLTAGE_REFFERENCE_VALUE 2.272727272727273
#define VOLTAGE_MULTIPLIER_CONST 17.39130434

// display
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

// pins
#define ADC_VOLTAGE_PIN 2
#define ADC_CURRENT_PIN 12
#define ADC_TEMPERATURE_PIN 13

// crrrent
#define ACS_PIN 34        // GPIO34 (ADC input)
#define VREF 3.3          // ESP32 ADC reference voltage
#define ADC_RES 4095.0    // 12-bit ADC
#define SENSITIVITY 0.100 // 100mV per A (ACS712-20A model)

int offset = 0; // Sensor offset at 0A

// ============= const end ==================

//
//
//
//
//

// dislpay init
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Setup a oneWire
OneWire oneWire(ONE_WIRE_BUS);

// Pass our oneWire reference to Dallas Temperature.
DallasTemperature Sensors(&oneWire);

//
//
//
//
//
//

// ===================== my functions =======================
// reusable functions

void updateDisplay(double voltage, double current, double watt, double temperature)
{
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("\nVoltage : " + (String)voltage + " v");
  display.println("\nCurrent : " + (String)current + " mA");
  display.println("\nWatt : " + (String)watt + " w");
  display.println("\nTemprature : " + (String)temperature + " C");
  display.display();
}

void debugPrint(double voltage, double current, double watt, double temperature)
{
  Serial.println("Voltage : " + (String)voltage + "v");
  Serial.println("Current : " + (String)current + "mA");
  Serial.println("Watt : " + (String)watt + "w");
  Serial.println("Temerature : " + (String)temperature + "C\n");
}

// Calibrate the ACS712 sensor (run once in setup)
void calibrateACS712()
{
  long sum = 0;
  for (int i = 0; i < 500; i++)
  {
    sum += analogRead(ACS_PIN);
    delay(2);
  }
  offset = sum / 500;
  Serial.print("ACS712 Calibrated. Offset = ");
  Serial.println(offset);
}

double getTemperature()
{
  Sensors.requestTemperatures();
  double temperature = Sensors.getTempCByIndex(0);
  if (temperature == DEVICE_DISCONNECTED_C)
  {
    return 0.0;
  }

  return temperature;
}

double getVoltage()
{
  return analogRead(ADC_VOLTAGE_PIN) * VOLTAGE_ANALOG_CONST * VOLTAGE_MULTIPLIER_CONST;
}

// Function to read current (in Amps)
float getCurrent()
{
  long sum = 0;
  for (int i = 0; i < 100; i++)
  {
    sum += analogRead(ACS_PIN);
    delayMicroseconds(200);
  }
  int adcValue = sum / 100;
  float current = ((adcValue - offset) / ADC_RES) * VREF / SENSITIVITY;
  return current;
}

// ======================= my functions end ==========================

//
//
//
//
//
//
//

// ======================= entry functions ===========================
void setup()
{
  // debug setup
  Serial.begin(9600);
  Sensors.begin();

  // pin init
  // pinMode(4, INPUT);

  // OLED display with I2C
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
  {
    while (1)
    {
      delay(1000);
      Serial.println(F("SSD1306 allocation failed"));
    }
  }

  // display config
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
}

void loop()
{

  double voltage = getVoltage();
  double current = getCurrent();
  double temperature = getTemperature();
  double watt = voltage * current;

  updateDisplay(voltage, current, watt, temperature);
  debugPrint(voltage, current, watt, temperature);

  delay(500);
}

// ======================= entry functions end =======================

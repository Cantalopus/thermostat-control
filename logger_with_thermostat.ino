//#include "Wifi.h"
#include "DHT.h"

#define DHTPIN 13  	// what pin we're connected to
#define DHTTYPE DHT22	// DHT 22  (AM202)
#define HEATER 4

int maxHum= 60.0;
float low_38 = 42.0;
float high_50 = 46.0;

bool state{};

DHT dht(DHTPIN, DHTTYPE);

void setup(){
	pinMode(HEATER, OUTPUT);
	Serial.begin(9600);
	dht.begin();
}

void loop(){
	// Wait a few seconds between measurments.
	delay(2000);

	// Reading temperature of humidity takes about 250 milliseconds!
	// Sensor readings may also be up to 2 seconds 'old' (its a very slow sensor)
	float h = dht.readHumidity();
	// Read temperature as Celsius
	float t = dht.readTemperature();
	t = dht.convertCtoF(t);
	// Check if any reads failed and exit early (to try again)
	if(isnan(h) || isnan(t)){
		Serial.println("Failed to read from DHT sensor!");
		return;
	}
	// Thermostat logic(hysteresis)
	if (t>=high_50)
		state=0;
	if((t<=high_50)&&(t>low_38))
	           ;
	if (t<= low_38)
		state=1;
	if     ((t <=  low_38)&&(state == 1))
			digitalWrite(HEATER, HIGH);
	else if((t >=  low_38)&&(state == 1))
			digitalWrite(HEATER, HIGH);
	else if((t >= high_50)&&(state == 0))
			digitalWrite(HEATER,  LOW);
	else if((t <= high_50)&&(state == 0))
			digitalWrite(HEATER,  LOW);
	
	//Fan Controll
	//if(t > maxTemp)
	//	   digitalWrite(fan, HIGH);
	//else
	//	   digitalWrite(fan,  LOW);

	Serial.print(      "Humidity: "    );
	Serial.print(          h           );
	Serial.print(        " %\t"        );
	Serial.print(       "INDEX: "      );
	Serial.print(dht.computeHeatIndex());
	Serial.print(       " *F\t"        );
	Serial.print(     "Temperature"    );
	Serial.print(          t           );
	Serial.print(        " *F"         );
  //Serial.print(       high_50        );

}

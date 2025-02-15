#include <sys/types.h>
#include <sstream>
#include "govee-data.h"

#include <iostream>

using namespace std;

void GoveeData::decodeData(const std::vector<uint8_t>& data)
{
	std::cout << "decodeData: size: " << data.size() << std::endl;
	if (data.size() == 9) {
		// Govee_H5074_xxxx
		int temp = ((signed char)(data[4]) << 8) | int(data[3]);
		temperatureC = float(temp)/100;
  		humidity = float((int(data[6]) << 8 | int(data[5])))/100;
  		battery = int(data[7]);
		ma = int(data[8]);
	} else if (data.size() == 8) {
		// GVH5075_xxxx
		int temp = int(data[3]) << 16 | int(data[4]) << 8 | int(data[5]);
		bool negative = false;
		if (temp & 0x800000) {
			negative = true;
			temp = temp & 0x7ffff;
		}
		temperatureC = float(temp / 1000)/10.0;
		if (negative) {
			temperatureC = -1.0 * temperatureC;
		}
		humidity = float(temp % 1000) / 10.0;
		battery = int(data[6]);
		ma = 0;
	}
  	temperatureF = temperatureC*9/5+32;
}

void GoveeData::calcAverage(std::queue<GoveeData>* it)
{
	signed int rssi_temp=0;             	//!< separate rssi variable to calculate rssi average
	int sz =it->size();							//!< size of iterator
	// read all values in queue and calculate averages
	while (!it->empty())
	{
		temperatureF += it->front().temperatureF;
		temperatureC += it->front().temperatureC;
		humidity += it->front().humidity;
		battery += it->front().battery;
		rssi_temp += (it->front().rssi);
		ma += (it->front().ma);
		it->pop();
	}
	temperatureF = temperatureF / sz;
	temperatureC = temperatureC / sz;
	humidity = humidity / sz;
	battery = battery / sz;
	rssi_temp = int(rssi_temp / sz);
	ma = ma /sz ;
	rssi = static_cast<signed char>(rssi_temp);
}

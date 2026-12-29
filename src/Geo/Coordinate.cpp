#include "Coordinate.h"
#include <cmath>
#include <limits>

Coordinate::Coordinate(){
	this->x = 0;
	this->y = 0;
};

Coordinate::Coordinate( const double lat, const double lon){
	this->x = lat;
	this->y = lon;
}

Coordinate::Coordinate( const int lat_gr, const int lat_min, const double lat_seg,
		const int lon_gr, const int lon_min, const double lon_seg){

    this->setGMS( lat_gr, lat_min, lat_seg, lon_gr, lon_min, lon_seg );
}

int Coordinate::setGMS(const int lat_gr, const int lat_min, const double lat_seg,
                       const int lon_gr, const int lon_min, const double lon_seg,
                       const int lat_sign, const int lon_sign)
{
    double lat_mag = std::abs(static_cast<double>(lat_gr)) + lat_min / 60.0 + lat_seg / 3600.0;
    double lon_mag = std::abs(static_cast<double>(lon_gr)) + lon_min / 60.0 + lon_seg / 3600.0;

    bool lat_neg = (lat_sign < 0) || (lat_sign == 0 && lat_gr < 0);
    bool lon_neg = (lon_sign < 0) || (lon_sign == 0 && lon_gr < 0);

    this->x = (lat_neg && lat_mag != 0.0) ? -lat_mag : lat_mag;
    this->y = (lon_neg && lon_mag != 0.0) ? -lon_mag : lon_mag;

    return 0;
}

bool Coordinate::isValid() const
{
    return std::isfinite(this->x) &&
           std::isfinite(this->y) &&
           this->x >= -90.0 && this->x <= 90.0 &&
           this->y >= -180.0 && this->y <= 180.0;
}

double Coordinate::operator- ( const Coordinate& c ) {
    /*
     * Em Coordinate.h:
     * const double earth_radius = 6378.137; // WGS-84
     * const double magic = ( 2 * M_PI * earth ) / 360;
     *
     *
     * Fórmula de Haversine
     *
     *
                   /     ____________________________________________________________________  \
                   |    /    / lat1 - lat2 \ 2                               / lon1 - lon2 \ 2 |
          2 . asin |   / sin | ----------- |  + cos(lat1) . cos (lat2) . sin | ----------- |   | . magic
                   \ \/      \      2      /                                 \      2      /   /

    *
    *
    * $ MS Copilot regenerated below: $
    *
    */

    if (!this->isValid() || !c.isValid()) {
        return std::numeric_limits<double>::quiet_NaN();
    }

    double lat1 = this->x * M_PI / 180; // Converter latitude para radianos
    double lat2 = c.x * M_PI / 180;     // Converter latitude para radianos
    double lon1 = this->y * M_PI / 180; // Converter longitude para radianos
    double lon2 = c.y * M_PI / 180;     // Converter longitude para radianos

    double delta_lat = lat2 - lat1;
    double delta_lon = lon2 - lon1;

    double a = pow(sin(delta_lat / 2), 2) + cos(lat1) * cos(lat2) * pow(sin(delta_lon / 2), 2);
    if (a < 0.0)
        a = 0.0;
    else if (a > 1.0)
        a = 1.0;
    double h = 2 * asin(sqrt(a));

    double distance = earth_radius * h; // Distância em km

    return distance;
}

std::ostream& operator<< ( std::ostream& o, const Coordinate *s ) {
	double fractpart, intpart;
	fractpart = modf(s->x, &intpart);
	int gr = (int) intpart;
	double seg = modf((fabs(fractpart) * 60.0), &intpart) * 60.0;
	int min = (int) intpart;

	o.precision(2);
	o << gr << "° " << min << "' " << std::fixed << seg << "\" ";

	fractpart = modf(s->y, &intpart);
	gr = (int) intpart;
	seg = modf((fabs(fractpart) * 60.0), &intpart) * 60.0;
	min = (int) intpart;
	o << gr << "° " << min << "' " << std::fixed << seg << "\"";

	return o;
}

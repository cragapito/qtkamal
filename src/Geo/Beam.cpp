
#include "Beam.h"

Beam::Beam(){
    this->source = new Coordinate();
    this->name = &source->name;
    this->scope = NULL;
    this->daz = 0.0;
}

Beam::Beam( Coordinate &source ){
	this->source = &source;
	this->name = &source.name;
	this->scope = NULL;
	this->daz = 0.0;
}

double Beam::to_rad( const double d ){
	return d /180 * M_PI ;
}

double Beam::to_deg( const double g ){
	return g *180 / M_PI ;
}

void Beam::proj( const double km ){
	if (!source || !source->isValid() || !std::isfinite(this->daz) ||
	    !std::isfinite(km) || km < 0.0) {
		this->a = 0.0;
		this->b = 0.0;
		this->c = 0.0;
		this->scope = NULL;
		return;
	}

	scope = new Coordinate();
	if (km == 0.0) {
		scope->x = source->x;
		scope->y = source->y;
		this->sync_base();
		return;
	}

	double rad      = to_rad( this->daz );
	double lat1     = to_rad( source->x );
	double lon1     = to_rad( source->y );
	double ang_dist = km / earth_radius;

	double sin_lat2 = sin(lat1) * cos(ang_dist) + cos(lat1) * sin(ang_dist) * cos(rad);
	if (sin_lat2 < -1.0)
		sin_lat2 = -1.0;
	else if (sin_lat2 > 1.0)
		sin_lat2 = 1.0;

	double lat2 = asin( sin_lat2 );
	double lon2 = lon1 + atan2( sin(rad) * sin(ang_dist) * cos(lat1),
	                            cos(ang_dist) - sin(lat1) * sin(lat2) );
	lon2 = atan2( sin(lon2), cos(lon2) ); // Normaliza para [-pi, pi]

	scope->x = to_deg( lat2 );
	scope->y = to_deg( lon2 );

	this->sync_base();
};

void Beam::sync_base(){
	if (!source || !scope || !source->isValid() || !scope->isValid()) {
		this->a = 0.0;
		this->b = 0.0;
		this->c = 0.0;
		return;
	}
	this->define( *source, *scope );
}

double Beam::azimute(){
	if (!source || !scope || !source->isValid() || !scope->isValid())
		return this->daz;
	if (source->x == scope->x && source->y == scope->y)
		return this->daz;

	double lat1 = to_rad( source->x );
	double lon1 = to_rad( source->y );
	double lat2 = to_rad( scope->x  );
	double lon2 = to_rad( scope->y  );

	double azrad = atan2( sin(lon2 - lon1) * cos(lat2) , cos(lat1) * sin(lat2) - sin(lat1) * cos(lat2) * cos(lon2 - lon1));

	return fmod( azrad * 180.0 / M_PI + 360.0, 360.0);
}

std::ostream & operator <<(std::ostream & o, const Beam *b){
	o << b->source << " -> " <<  b->daz;
	return o;
};

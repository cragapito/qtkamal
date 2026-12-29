#include "Straight.h"

void Straight::define(const Point &pt, const double ang_rad){
	/*
	 * Equação geral da reta:  y - y0 = m(x - x0)
	 *
	 * sendo tan(a) = sen(a)/cos(a) podemos reescrever:
	 * sen(a).(x - x0) = cos(a).(y - y0)
	 *
	 * ( sen(a) ) x ( -cos(a) ) y - ( sen(a).x0 + cos(a).y0 ) = 0
	 *
	 */
	this->a =  sin(ang_rad);
	this->b = -cos(ang_rad);
	this->c = -( sin(ang_rad) * pt.x - cos(ang_rad) * pt.y );
}

Straight::Straight() : a(0.0), b(0.0), c(0.0) {}

Straight::Straight( const double a, const double b, const double c){
	this->a = a;
	this->b = b;
	this->c = c;
}

Straight::Straight(const Point &pt, const double ang_graus){
	double ang_rad = ang_graus * M_PI / 180.0;
	define( pt, ang_rad);
}

void Straight::define(const Point &A, const Point &B){
	double dx = B.x - A.x;
	double dy = B.y - A.y;
	if (dx == 0.0 && dy == 0.0) {
		this->a = 0.0;
		this->b = 0.0;
		this->c = 0.0;
		return;
	}
	double ang_rad = std::atan2(dy, dx);
	define(A, ang_rad);
}

bool Straight::isValid() const {
	return std::isfinite(this->a) &&
	       std::isfinite(this->b) &&
	       std::isfinite(this->c) &&
	       (this->a != 0.0 || this->b != 0.0);
}

Straight::Straight(const Point &A, const Point &B){
	this->define( A, B);
}

std::ostream& operator<< (std::ostream& o, const Straight *s) {
	o << "(" << s->a << ").x + (" << s->b << ").y + (" << s->c << ") = 0";
	return o;
}

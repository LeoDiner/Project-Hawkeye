#pragma once
#include <algorithm>
#include <cmath>
namespace polish {
inline constexpr float start=5.f, cityEnd=60.f, blend=10.f, maxSpeed=120.f, exponent=1.35f;
inline constexpr float cityResponse=0.2f+(100.f-40.f)*0.118f;
inline constexpr float countryResponse=0.2f+(100.f-70.f)*0.118f;
inline float city(float s) { return 1.f-0.5f*std::pow((s-start)/(cityEnd-start),exponent); }
inline float country(float s) { return 0.5f-(s-cityEnd)/300.f; }
inline float zoom(float s) {
    if (!std::isfinite(s) || s<=start) return 1.f;
    if (s>=maxSpeed) return 0.3f;
    constexpr float a=cityEnd-blend,b=cityEnd+blend,w=b-a;
    if (s<=a) return city(s);
    if (s>=b) return country(s);
    const float t=(s-a)/w,t2=t*t,t3=t2*t;
    const float m=-0.5f*exponent/(cityEnd-start)*std::pow((a-start)/(cityEnd-start),exponent-1.f);
    return (2*t3-3*t2+1)*city(a)+(t3-2*t2+t)*w*m+(-2*t3+3*t2)*country(b)+(t3-t2)*w*(-1.f/300.f);
}
inline float response(float mph) { return mph>=start && mph<cityEnd ? cityResponse : countryResponse; }
constexpr bool useCountry(float mph,bool previous) { return mph >= (previous ? 58.f : 60.f); }
}
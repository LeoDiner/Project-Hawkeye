#include "polish_curve.h"
#include <cstdio>
#include <limits>
int main() {
 int failures=0, tests=0;
 auto check=[&](bool ok,const char* name){++tests; if(!ok)++failures; std::printf("%s %s\n",ok?"PASS":"FAIL",name);};
 auto near=[](float a,float b,float tolerance=.0001f){return std::abs(a-b)<tolerance;};
 using namespace polish;
 check(near(zoom(-1),1)&&near(zoom(0),1)&&near(zoom(5),1),"stationary and start");
 check(near(zoom(std::numeric_limits<float>::quiet_NaN()),1),"invalid speed");
 check(zoom(10)<1 && zoom(20)<zoom(10),"early zoom response");
 check(near(zoom(30),1-.5f*std::pow(25.f/55.f,1.35f)),"CITY power");
 check(near(zoom(50),city(50))&&near(zoom(70),country(70)),"blend endpoint values");
 for(float x:{50.f,70.f}) { float left=(zoom(x)-zoom(x-.01f))/.01f,right=(zoom(x+.01f)-zoom(x))/.01f;check(near(left,right,.0001f),"blend endpoint derivative"); }
 check(near(zoom(90),.4f)&&near(zoom(120),.3f)&&near(zoom(150),.3f),"COUNTRY unchanged and cap");
 bool monotonic=true; float last=1; for(int i=0;i<=15000;++i){float z=zoom(i*.01f); if(z>last+.000001f||z<.29999f||z>1.00001f)monotonic=false;last=z;}check(monotonic,"15001 samples monotonic and bounded");
 check(near(cityResponse,7.28f)&&near(countryResponse,3.74f),"40 and 70 percent response");
 check(near(response(5),7.28f)&&near(response(59.9f),7.28f)&&near(response(60),3.74f),"response selection");
 check(useCountry(60,false)&&!useCountry(59.9f,false)&&useCountry(58,true)&&!useCountry(57.9f,true),"hysteresis unchanged");
 for(float x:{5.f,10.f,20.f,30.f,40.f,50.f,60.f,70.f,90.f,120.f})std::printf("%.0f mph: %.6f\n",x,zoom(x));
 std::printf("%d tests, %d failures\n",tests,failures);return failures?1:0;
}
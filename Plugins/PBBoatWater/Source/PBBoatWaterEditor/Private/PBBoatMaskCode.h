#pragma once
#include "Containers/UnrealString.h"

// MSVC C2026: keep wide literals separate; concatenate only at runtime.
inline FString PBBuildMaskCode()
{
    FString Code;
    Code.Reserve(11141);
    Code += LR"PBHLSL(// PB_V4_DYNAMIC_HULLS - generated from supplied FBX hull geometry.
float3 P = World.xyz;
float3 O[16] = {PB00_O.xyz, PB01_O.xyz, PB02_O.xyz, PB03_O.xyz, PB04_O.xyz, PB05_O.xyz, PB06_O.xyz, PB07_O.xyz, PB08_O.xyz, PB09_O.xyz, PB10_O.xyz, PB11_O.xyz, PB12_O.xyz, PB13_O.xyz, PB14_O.xyz, PB15_O.xyz};
float3 X[16] = {PB00_X.xyz, PB01_X.xyz, PB02_X.xyz, PB03_X.xyz, PB04_X.xyz, PB05_X.xyz, PB06_X.xyz, PB07_X.xyz, PB08_X.xyz, PB09_X.xyz, PB10_X.xyz, PB11_X.xyz, PB12_X.xyz, PB13_X.xyz, PB14_X.xyz, PB15_X.xyz};
float3 Y[16] = {PB00_Y.xyz, PB01_Y.xyz, PB02_Y.xyz, PB03_Y.xyz, PB04_Y.xyz, PB05_Y.xyz, PB06_Y.xyz, PB07_Y.xyz, PB08_Y.xyz, PB09_Y.xyz, PB10_Y.xyz, PB11_Y.xyz, PB12_Y.xyz, PB13_Y.xyz, PB14_Y.xyz, PB15_Y.xyz};
float3 Z[16] = {PB00_Z.xyz, PB01_Z.xyz, PB02_Z.xyz, PB03_Z.xyz, PB04_Z.xyz, PB05_Z.xyz, PB06_Z.xyz, PB07_Z.xyz, PB08_Z.xyz, PB09_Z.xyz, PB10_Z.xyz, PB11_Z.xyz, PB12_Z.xyz, PB13_Z.xyz, PB14_Z.xyz, PB15_Z.xyz};
float T[16] = {PB00_T, PB01_T, PB02_T, PB03_T, PB04_T, PB05_T, PB06_T, PB07_T, PB08_T, PB09_T, PB10_T, PB11_T, PB12_T, PB13_T, PB14_T, PB15_T};
[loop] for (int i=0; i<16; ++i) {
  [branch] if (T[i] < 0.5) continue;
  float3 d = P - O[i];
  float3 q = float3(abs(dot(d,X[i])), abs(dot(d,Y[i])), dot(d,Z[i]));
  [branch] if (abs(T[i]-1.0)<0.25) {
    if (q.x>280.0420 || q.y>106.0168 || q.z<4.1817 || q.z>154.5478) continue;
    float edge = -1e6;
    edge = max(edge, dot(q,float3(-0.00000,0.01636,0.99987))+(-154.57041));
    edge = max(edge, dot(q,float3(-0.00000,0.41083,0.91171))+(-141.37895));
    edge = max(edge, dot(q,float3(0.00000,0.45561,0.89018))+(-139.42974));
    edge = max(edge, dot(q,float3(0.00000,0.50291,0.86434))+(-137.91218));
    edge = max(edge, dot(q,float3(0.00000,0.51850,0.85507))+(-138.11228));
)PBHLSL";
    Code += LR"PBHLSL(    edge = max(edge, dot(q,float3(0.00200,0.52680,0.84999))+(-138.53169));
    edge = max(edge, dot(q,float3(0.00615,0.00000,-0.99998))+(3.69585));
    edge = max(edge, dot(q,float3(0.00618,0.32176,-0.94680))+(3.68572));
    edge = max(edge, dot(q,float3(0.02747,0.35580,-0.93416))+(1.49133));
    edge = max(edge, dot(q,float3(0.03957,0.71986,-0.69299))+(-28.10310));
    edge = max(edge, dot(q,float3(0.04115,0.35568,-0.93370))+(0.14654));
    edge = max(edge, dot(q,float3(0.04306,0.00000,-0.99907))+(0.07003));
    edge = max(edge, dot(q,float3(0.04728,0.96360,-0.26313))+(-76.57997));
    edge = max(edge, dot(q,float3(0.06500,0.75702,-0.65016))+(-33.97933));
    edge = max(edge, dot(q,float3(0.06882,0.95847,-0.27675))+(-75.12203));
    edge = max(edge, dot(q,float3(0.08067,0.00000,0.99674))+(-176.63214));
    edge = max(edge, dot(q,float3(0.08428,0.96487,-0.24883))+(-78.83986));
    edge = max(edge, dot(q,float3(0.11650,0.36913,-0.92205))+(-8.35402));
    edge = max(edge, dot(q,float3(0.12586,-0.00000,-0.99205))+(-8.52257));
    edge = max(edge, dot(q,float3(0.12631,0.99198,0.00551))+(-107.47267));
    edge = max(edge, dot(q,float3(0.24642,0.64735,-0.72126))+(-43.22841));
    edge = max(edge, dot(q,float3(0.27255,0.74285,-0.61147))+(-54.48181));
    edge = max(edge, dot(q,float3(0.28516,0.00000,-0.95848))+(-46.40931));
    edge = max(edge, dot(q,float3(0.30618,0.95000,-0.06124))+(-119.37472));
    edge = max(edge, dot(q,float3(0.30734,0.24991,-0.91820))+(-52.81107));
    edge = max(edge, dot(q,float3(0.32104,0.80948,-0.49161))+(-72.28964));
    edge = max(edge, dot(q,float3(0.34220,-0.00000,-0.93963))+(-61.48499));
    edge = max(edge, dot(q,float3(0.41979,0.86623,-0.27096))+(-107.63428));
    edge = max(edge, dot(q,float3(0.44242,0.86491,-0.23703))+(-115.13333));
)PBHLSL";
    Code += LR"PBHLSL(    edge = max(edge, dot(q,float3(0.49551,0.85677,-0.14288))+(-133.97286));
    edge = max(edge, dot(q,float3(0.63390,0.77197,-0.04733))+(-176.33065));
    edge = max(edge, dot(q,float3(0.73243,0.68080,-0.00797))+(-205.13233));
    edge = max(edge, dot(q,float3(0.78301,0.60427,-0.14750))+(-212.86176));
    edge = max(edge, dot(q,float3(0.90880,0.41705,-0.01246))+(-253.07286));
    edge = max(edge, dot(q,float3(0.94244,0.00000,-0.33437))+(-250.00906));
    edge = max(edge, dot(q,float3(0.99999,-0.00000,-0.00439))+(-278.66088));
    if (edge<=0.0) return 0.0;
  }
  [branch] if (abs(T[i]-2.0)<0.25) {
    if (q.x>195.0000 || q.y>79.9694 || q.z<3.9523 || q.z>103.9150) continue;
    float edge = -1e6;
    edge = max(edge, dot(q,float3(0.00000,0.00000,1.00000))+(-103.91498));
    edge = max(edge, dot(q,float3(0.00000,0.20494,0.97877))+(-101.13817));
    edge = max(edge, dot(q,float3(0.00000,0.35813,0.93367))+(-97.05379));
    edge = max(edge, dot(q,float3(0.00000,0.46111,0.88734))+(-95.03904));
    edge = max(edge, dot(q,float3(0.00000,0.47178,0.88172))+(-95.34195));
    edge = max(edge, dot(q,float3(0.00000,0.47534,0.87980))+(-95.45415));
    edge = max(edge, dot(q,float3(0.00707,0.33430,-0.94244))+(3.69007));
    edge = max(edge, dot(q,float3(0.00741,-0.00000,-0.99997))+(3.70686));
    edge = max(edge, dot(q,float3(0.01836,0.35021,-0.93649))+(2.84991));
    edge = max(edge, dot(q,float3(0.04211,0.95510,-0.29327))+(-57.33560));
    edge = max(edge, dot(q,float3(0.04926,0.95258,-0.30029))+(-56.84565));
    edge = max(edge, dot(q,float3(0.06093,0.67668,-0.73375))+(-19.39055));
    edge = max(edge, dot(q,float3(0.06304,0.67098,-0.73879))+(-18.92025));
    edge = max(edge, dot(q,float3(0.06798,0.91914,-0.38802))+(-50.84355));
)PBHLSL";
    Code += LR"PBHLSL(    edge = max(edge, dot(q,float3(0.12802,0.31400,-0.94075))+(-4.76176));
    edge = max(edge, dot(q,float3(0.13495,-0.00000,-0.99085))+(-4.56807));
    edge = max(edge, dot(q,float3(0.14871,0.98716,0.05835))+(-85.76059));
    edge = max(edge, dot(q,float3(0.26933,0.60841,-0.74652))+(-33.48728));
    edge = max(edge, dot(q,float3(0.30773,0.93866,-0.15566))+(-81.26611));
    edge = max(edge, dot(q,float3(0.31812,0.75745,-0.57015))+(-47.68550));
    edge = max(edge, dot(q,float3(0.33735,-0.00000,-0.94138))+(-40.84263));
    edge = max(edge, dot(q,float3(0.35550,0.80740,-0.47087))+(-57.55478));
    edge = max(edge, dot(q,float3(0.40326,0.84373,-0.35427))+(-69.86216));
    edge = max(edge, dot(q,float3(0.51456,0.84665,-0.13568))+(-97.07158));
    edge = max(edge, dot(q,float3(0.76150,0.64807,-0.01103))+(-147.94520));
    edge = max(edge, dot(q,float3(0.95466,0.29770,0.00123))+(-185.27952));
    edge = max(edge, dot(q,float3(1.00000,0.00000,-0.00204))+(-193.57006));
    if (edge<=0.0) return 0.0;
  }
  [branch] if (abs(T[i]-3.0)<0.25) {
    if (q.x>200.0000 || q.y>81.9156 || q.z<3.9720 || q.z>105.9024) continue;
    float edge = -1e6;
    edge = max(edge, dot(q,float3(0.00000,0.15844,0.98737))+(-103.96120));
    edge = max(edge, dot(q,float3(-0.00000,0.36687,0.93027))+(-98.80495));
    edge = max(edge, dot(q,float3(0.00000,0.44989,0.89308))+(-97.44459));
    edge = max(edge, dot(q,float3(0.00000,0.47189,0.88166))+(-97.97637));
    edge = max(edge, dot(q,float3(0.00362,0.33441,-0.94242))+(3.80932));
    edge = max(edge, dot(q,float3(0.00388,0.00000,-0.99999))+(3.82988));
    edge = max(edge, dot(q,float3(0.00942,0.50783,0.86140))+(-99.79130));
    edge = max(edge, dot(q,float3(0.02763,0.36724,-0.92972))+(2.06330));
)PBHLSL";
    Code += LR"PBHLSL(    edge = max(edge, dot(q,float3(0.04596,0.93328,-0.35619))+(-52.95071));
    edge = max(edge, dot(q,float3(0.04754,0.94116,-0.33461))+(-54.87498));
    edge = max(edge, dot(q,float3(0.05140,0.72488,-0.68695))+(-23.73608));
    edge = max(edge, dot(q,float3(0.05531,0.90922,-0.41264))+(-48.61544));
    edge = max(edge, dot(q,float3(0.06872,0.67392,-0.73560))+(-19.35228));
    edge = max(edge, dot(q,float3(0.11182,0.31271,-0.94324))+(-3.56702));
    edge = max(edge, dot(q,float3(0.11787,-0.00000,-0.99303))+(-3.30704));
    edge = max(edge, dot(q,float3(0.15389,0.98702,0.04585))+(-87.35050));
    edge = max(edge, dot(q,float3(0.25009,0.54168,-0.80252))+(-30.03541));
    edge = max(edge, dot(q,float3(0.26832,-0.00000,-0.96333))+(-29.69635));
    edge = max(edge, dot(q,float3(0.29219,0.07614,-0.95332))+(-34.08952));
    edge = max(edge, dot(q,float3(0.30327,0.00000,-0.95290))+(-36.21083));
    edge = max(edge, dot(q,float3(0.31139,0.19807,0.92941))+(-159.93883));
    edge = max(edge, dot(q,float3(0.32408,0.93228,-0.16072))+(-83.66272));
    edge = max(edge, dot(q,float3(0.33762,0.77580,-0.53306))+(-54.49746));
    edge = max(edge, dot(q,float3(0.39883,0.84387,-0.35892))+(-71.12218));
    edge = max(edge, dot(q,float3(0.39909,0.84404,-0.35823))+(-71.19235));
    edge = max(edge, dot(q,float3(0.53048,0.83693,-0.13470))+(-102.95467));
    edge = max(edge, dot(q,float3(0.73288,0.68015,-0.01665))+(-146.08057));
    edge = max(edge, dot(q,float3(0.98678,0.16201,0.00385))+(-196.59458));
    edge = max(edge, dot(q,float3(1.00000,0.00000,0.00248))+(-198.98639));
    if (edge<=0.0) return 0.0;
  }
  [branch] if (abs(T[i]-4.0)<0.25) {
    if (q.x>149.9999 || q.y>64.1113 || q.z<4.0732 || q.z>82.9770) continue;
    float edge = -1e6;
)PBHLSL";
    Code += LR"PBHLSL(    edge = max(edge, dot(q,float3(0.00000,0.00000,-1.00000))+(4.07321));
    edge = max(edge, dot(q,float3(0.00000,0.00000,1.00000))+(-82.97695));
    edge = max(edge, dot(q,float3(0.00000,0.24881,0.96855))+(-79.90565));
    edge = max(edge, dot(q,float3(0.00000,0.32865,-0.94445))+(4.05409));
    edge = max(edge, dot(q,float3(0.00000,0.35656,0.93427))+(-77.51212));
    edge = max(edge, dot(q,float3(0.00000,0.44907,0.89350))+(-76.53482));
    edge = max(edge, dot(q,float3(-0.00000,0.45984,0.88800))+(-76.73452));
    edge = max(edge, dot(q,float3(0.00173,0.46628,0.88464))+(-76.99749));
    edge = max(edge, dot(q,float3(0.02164,0.34988,-0.93654))+(2.98292));
    edge = max(edge, dot(q,float3(0.05295,0.76256,-0.64475))+(-21.20654));
    edge = max(edge, dot(q,float3(0.07982,0.89472,-0.43944))+(-36.91543));
    edge = max(edge, dot(q,float3(0.08109,0.69983,-0.70969))+(-17.07362));
    edge = max(edge, dot(q,float3(0.09169,0.31269,-0.94542))+(-0.18488));
    edge = max(edge, dot(q,float3(0.10848,0.95673,-0.26999))+(-48.00086));
    edge = max(edge, dot(q,float3(0.10886,0.94873,-0.29676))+(-46.33794));
    edge = max(edge, dot(q,float3(0.12585,-0.00000,-0.99205))+(-1.11548));
    edge = max(edge, dot(q,float3(0.15515,0.98760,-0.02385))+(-64.18103));
    edge = max(edge, dot(q,float3(0.15966,0.00000,-0.98717))+(-5.24720));
    edge = max(edge, dot(q,float3(0.30710,0.51716,-0.79889))+(-29.72303));
    edge = max(edge, dot(q,float3(0.31092,0.71238,-0.62916))+(-34.05334));
    edge = max(edge, dot(q,float3(0.31569,0.94883,-0.00765))+(-73.31180));
    edge = max(edge, dot(q,float3(0.32123,0.74208,-0.58832))+(-36.47121));
    edge = max(edge, dot(q,float3(0.35236,0.77957,-0.51780))+(-42.61516));
    edge = max(edge, dot(q,float3(0.36841,0.00000,-0.92966))+(-35.41208));
)PBHLSL";
    Code += LR"PBHLSL(    edge = max(edge, dot(q,float3(0.37928,-0.00000,-0.92528))+(-37.12505));
    edge = max(edge, dot(q,float3(0.47213,0.84162,-0.26225))+(-65.80446));
    edge = max(edge, dot(q,float3(0.53780,0.83010,-0.14737))+(-77.93449));
    edge = max(edge, dot(q,float3(0.74951,0.66180,-0.01570))+(-111.97815));
    edge = max(edge, dot(q,float3(0.92798,0.37262,-0.00227))+(-138.45947));
    edge = max(edge, dot(q,float3(0.99993,0.01027,-0.00623))+(-148.56020));
    edge = max(edge, dot(q,float3(0.99998,-0.00000,-0.00583))+(-148.59152));
    if (edge<=0.0) return 0.0;
  }
}
return 1.0;
)PBHLSL";
    return Code;
}

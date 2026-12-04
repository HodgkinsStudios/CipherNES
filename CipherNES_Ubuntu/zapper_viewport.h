#pragma once
#include <algorithm>
#include <cmath>
struct NesViewport { int x,y,w,h; };
inline NesViewport nesViewport(int w,int h,int top,int bottom,bool stretch) {
    const int content = std::max(1,h-top-bottom);
    if (stretch) return {0,top,std::max(1,w),content};
    double scale = std::min(double(w)/256, double(content)/240);
    if (scale >= 1) scale = std::floor(scale);
    int dw=std::max(1,int(256*scale)), dh=std::max(1,int(240*scale));
    return {(w-dw)/2,top+(content-dh)/2,dw,dh};
}
inline bool nesAim(NesViewport v,int mx,int my,int& x,int& y) {
    if(mx<v.x || my<v.y || mx>=v.x+v.w || my>=v.y+v.h) { x=y=-1; return false; }
    x=(mx-v.x)*256/v.w; y=(my-v.y)*240/v.h; return true;
}

// Deterministic comparison of editor scrubbing against a linear witness.
#include "tas_studio.h"
#include <iostream>
#include <map>
using namespace tas;
int main(int argc,char**argv){
 if(argc!=2)return 2;Bytes rom;std::string e;if(!loadImage(argv[1],rom,e))return 2;
 MovieDocument d;Rows rows;for(unsigned i=0;i<260;++i)rows.emplace_back(i*7,i*3,i==112?1:0);d.branch().track.replace(0,0,rows);
 TasSession linear,editor;if(!linear.open(rom,d)||!editor.open(rom,d))return 3;
 std::map<size_t,SavedBoundary> ref;ref[0]=linear.bridge().capture();
 for(size_t k=1;k<=241;++k){if(!linear.step())return 4;if(k>=85)ref[k]=linear.bridge().capture();}
 unsigned checks=0;auto same=[&](const SavedBoundary& a,const SavedBoundary& b){++checks;return a.state==b.state&&a.image==b.image;};
 if(!editor.seek(241))return 5;
 for(size_t k=240;k>=85;--k){if(!editor.seek(k)||!same(editor.bridge().capture(),ref.at(k))||editor.cacheBytes()>(32u<<20))return 6;}
 for(size_t k=86;k<=137;++k){if(!editor.singleStep()||!same(editor.bridge().capture(),ref.at(k)))return 7;}
 auto original=editor.bridge().capture();if(!editor.edit(101,1,{{0,128,2}}))return 8;
 TasSession changed;if(!changed.open(rom,editor.doc())||!changed.seek(137)||!editor.seek(137)||!same(editor.bridge().capture(),changed.bridge().capture()))return 9;
 auto after=changed.bridge().capture();if(!editor.undo()||!editor.seek(137)||!same(editor.bridge().capture(),original))return 10;
 if(!editor.undo(true)||!editor.seek(137)||!same(editor.bridge().capture(),after))return 11;
 if(!editor.takeover("Legacy fork")||!editor.seek(129)||!editor.branch(0)||!editor.seek(137)||!same(editor.bridge().capture(),after))return 12;
 std::cout<<"NEIGHBOR CACHE "<<checks<<" exact state + displayed-frame comparisons; undo, redo, edit, legacy branch and shared 32 MiB limit passed\n";
}

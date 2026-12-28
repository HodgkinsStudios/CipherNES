#pragma once
// Optional Cairo PNG decoding, only for explicitly imported local artwork.
#include <fstream>
#include <array>
#include <filesystem>
#include <dlfcn.h>
namespace desktop {
inline bool validArtworkHash(const std::string& h){
    return h.size()==64&&std::all_of(h.begin(),h.end(),[](char c){return (c>='0'&&c<='9')||(c>='a'&&c<='f');});
}
inline std::string artworkPath(const std::string& hash){return validArtworkHash(hash)?"Artwork/"+hash+".png":"";}
inline bool pngBounds(const std::string& path){
    std::error_code ec;auto bytes=std::filesystem::file_size(path,ec);if(ec||bytes<24||bytes>8ull*1024*1024)return false;
    std::array<unsigned char,24> head{};std::ifstream f(path,std::ios::binary);
    if(!f.read(reinterpret_cast<char*>(head.data()),head.size()))return false;
    const unsigned char magic[]={137,80,78,71,13,10,26,10,0,0,0,13,'I','H','D','R'};
    if(!std::equal(std::begin(magic),std::end(magic),head.begin()))return false;
    auto u32=[&](int x){return (uint32_t(head[x])<<24)|(uint32_t(head[x+1])<<16)|(uint32_t(head[x+2])<<8)|head[x+3];};
    return u32(16)>0&&u32(16)<=2048&&u32(20)>0&&u32(20)<=2048;
}
struct ArtTexture{SDL_Texture* texture=nullptr;int w=0,h=0;};
template<class Sdl> ArtTexture decodePngArt(Sdl& sdl,SDL_Renderer* renderer,const std::string& path,int limit=256){
    if(!pngBounds(path))return {};
    void* lib=dlopen("libcairo.so.2",RTLD_NOW|RTLD_LOCAL);if(!lib)return {};
    auto open=reinterpret_cast<void*(*)(const char*)>(dlsym(lib,"cairo_image_surface_create_from_png"));
    auto status=reinterpret_cast<int(*)(void*)>(dlsym(lib,"cairo_surface_status"));
    auto width=reinterpret_cast<int(*)(void*)>(dlsym(lib,"cairo_image_surface_get_width"));
    auto height=reinterpret_cast<int(*)(void*)>(dlsym(lib,"cairo_image_surface_get_height"));
    auto stride=reinterpret_cast<int(*)(void*)>(dlsym(lib,"cairo_image_surface_get_stride"));
    auto data=reinterpret_cast<unsigned char*(*)(void*)>(dlsym(lib,"cairo_image_surface_get_data"));
    auto destroy=reinterpret_cast<void(*)(void*)>(dlsym(lib,"cairo_surface_destroy"));
    ArtTexture r;
    if(open&&status&&width&&height&&stride&&data&&destroy){
        void* surf=open(path.c_str());
        if(surf&&status(surf)==0){
            r.w=width(surf);r.h=height(surf);
            if(r.w>0&&r.w<=2048&&r.h>0&&r.h<=2048){
                // Downsample into a bounded opaque texture; imported alpha is
                // composited onto dark gray, no premultiplied SDL blend mismatch.
                int w=std::max(1,std::min(limit,r.w)),h=std::max(1,std::min(limit,r.h));
                std::vector<uint32_t> pixels(size_t(w)*h);auto* p=data(surf);int pitch=stride(surf);
                for(int y=0;y<h;++y)for(int x=0;x<w;++x){uint32_t c;std::memcpy(&c,p+(y*r.h/h)*pitch+(x*r.w/w)*4,4);pixels[size_t(y)*w+x]=c|0xff000000u;}
                r.texture=sdl.CreateTexture(renderer,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING,w,h);
                if(r.texture&&sdl.UpdateTexture(r.texture,nullptr,pixels.data(),w*4)!=0){sdl.DestroyTexture(r.texture);r.texture=nullptr;}
            }
        }
        if(surf)destroy(surf);
    }
    dlclose(lib);return r;
}
template<class Sdl> ArtTexture decodeWebpArt(Sdl& sdl,SDL_Renderer* renderer,const std::string& path,int limit){
    static void* lib=dlopen("libwebp.so.7",RTLD_NOW|RTLD_LOCAL);if(!lib)return {};
    auto info=reinterpret_cast<int(*)(const uint8_t*,size_t,int*,int*)>(dlsym(lib,"WebPGetInfo"));
    auto decode=reinterpret_cast<uint8_t*(*)(const uint8_t*,size_t,uint8_t*,size_t,int)>(dlsym(lib,"WebPDecodeRGBAInto"));
    if(!info||!decode)return {};std::error_code ec;auto n=std::filesystem::file_size(path,ec);if(ec||n>32ull*1024*1024||n<12)return {};
    std::vector<uint8_t> bytes(n);std::ifstream f(path,std::ios::binary);if(!f.read(reinterpret_cast<char*>(bytes.data()),bytes.size()))return {};
    int ow=0,oh=0;if(!info(bytes.data(),bytes.size(),&ow,&oh)||ow<1||oh<1||ow>8192||oh>8192||uint64_t(ow)*oh>16777216)return {};
    std::vector<uint8_t> rgba(size_t(ow)*oh*4);if(!decode(bytes.data(),bytes.size(),rgba.data(),rgba.size(),ow*4))return {};
    double factor=std::min(1.,double(limit)/std::max(ow,oh));int w=std::max(1,int(ow*factor)),h=std::max(1,int(oh*factor));
    std::vector<uint32_t> pixels(size_t(w)*h);for(int y=0;y<h;++y)for(int x=0;x<w;++x){auto* p=&rgba[(size_t(y*oh/h)*ow+x*ow/w)*4];unsigned a=p[3];auto channel=[&](int i){return (p[i]*a+32*(255-a))/255;};pixels[size_t(y)*w+x]=0xff000000u|(channel(0)<<16)|(channel(1)<<8)|channel(2);}
    ArtTexture art{sdl.CreateTexture(renderer,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING,w,h),w,h};if(art.texture&&sdl.UpdateTexture(art.texture,nullptr,pixels.data(),w*4)!=0){sdl.DestroyTexture(art.texture);art.texture=nullptr;}return art;
}
template<class Sdl> ArtTexture decodeArt(Sdl& sdl,SDL_Renderer* renderer,const std::string& path,int limit=256){
    std::error_code ec;auto bytes=std::filesystem::file_size(path,ec);
    if(ec||bytes<16||bytes>32ull*1024*1024)return {};
    // Explicit allowlist by magic, not filename. Probe dimensions before full decode.
    unsigned char sig[12]{};std::ifstream f(path,std::ios::binary);if(!f.read(reinterpret_cast<char*>(sig),sizeof sig))return {};
    bool png=std::memcmp(sig,"\x89PNG\r\n\x1a\n",8)==0;
    bool jpeg=sig[0]==0xff&&sig[1]==0xd8&&sig[2]==0xff;
    bool webp=std::memcmp(sig,"RIFF",4)==0&&std::memcmp(sig+8,"WEBP",4)==0;
    if(!png&&!jpeg&&!webp)return {};
    if(webp){auto art=decodeWebpArt(sdl,renderer,path,limit);if(art.texture)return art;}
    // Retain the existing Cairo fallback for PNG-only installations.
    static void* lib=dlopen("libgdk_pixbuf-2.0.so.0",RTLD_NOW|RTLD_LOCAL);
    if(!lib)return png?decodePngArt(sdl,renderer,path,limit):ArtTexture{};
    auto info=reinterpret_cast<void*(*)(const char*,int*,int*)>(dlsym(lib,"gdk_pixbuf_get_file_info"));
    auto load=reinterpret_cast<void*(*)(const char*,int,int,int,void**)>(dlsym(lib,"gdk_pixbuf_new_from_file_at_scale"));
    auto width=reinterpret_cast<int(*)(void*)>(dlsym(lib,"gdk_pixbuf_get_width"));
    auto height=reinterpret_cast<int(*)(void*)>(dlsym(lib,"gdk_pixbuf_get_height"));
    auto stride=reinterpret_cast<int(*)(void*)>(dlsym(lib,"gdk_pixbuf_get_rowstride"));
    auto channels=reinterpret_cast<int(*)(void*)>(dlsym(lib,"gdk_pixbuf_get_n_channels"));
    auto data=reinterpret_cast<unsigned char*(*)(void*)>(dlsym(lib,"gdk_pixbuf_get_pixels"));
    auto unref=reinterpret_cast<void(*)(void*)>(dlsym(lib,"g_object_unref"));
    if(!info||!load||!width||!height||!stride||!channels||!data||!unref)return png?decodePngArt(sdl,renderer,path,limit):ArtTexture{};
    int ow=0,oh=0;if(!info(path.c_str(),&ow,&oh)||ow<1||oh<1||ow>8192||oh>8192||uint64_t(ow)*oh>33554432)return {};
    int target=std::clamp(limit,1,std::max(ow,oh));auto* img=load(path.c_str(),target,target,1,nullptr);if(!img)return {};
    int w=width(img),h=height(img),n=channels(img),pitch=stride(img);ArtTexture a;
    if(w>0&&h>0&&w<=limit&&h<=limit&&(n==3||n==4)&&pitch>=w*n){
        std::vector<uint32_t> pixels(size_t(w)*h);auto* ptr=data(img);
        for(int y=0;y<h;++y)for(int x=0;x<w;++x){auto* p=ptr+y*pitch+x*n;unsigned alpha=n==4?p[3]:255;auto c=[&](int i){return (p[i]*alpha+32*(255-alpha))/255;};pixels[size_t(y)*w+x]=0xff000000u|(c(0)<<16)|(c(1)<<8)|c(2);}
        a={sdl.CreateTexture(renderer,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING,w,h),w,h};
        if(a.texture&&sdl.UpdateTexture(a.texture,nullptr,pixels.data(),w*4)!=0){sdl.DestroyTexture(a.texture);a.texture=nullptr;}
    }unref(img);return a;
}

}

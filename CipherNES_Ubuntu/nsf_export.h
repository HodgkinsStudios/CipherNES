#pragma once
#include "nsf_wav.h"
#include "ciphernes_core.h"
#include <array>
#include <filesystem>
#include <chrono>
#include <cmath>
#include <memory>
#include <algorithm>

// Cooperative offline renderer. Independent machine and unique output folder;
// no change to the currently playing track, audio device or mixer.
struct NsfExport {
    std::unique_ptr<CIPHERNES_Handle,decltype(&ciphernes_destroy)> core{nullptr,ciphernes_destroy};
    NsfWavWriter mix;
    std::array<NsfWavWriter,11> stems;
    std::filesystem::path folder;
    std::array<bool,11> enabled{};
    int track=0,last=0,rate=44100,fallback=120,fade=5,done=0;
    uint64_t goal=0,written=0,fadeStart=0;
    bool withStems=false;
    std::string status;
    static const char* name(int i){static const char* names[]={"pulse1","pulse2","triangle","noise","dmc","vrc6","vrc7","fds","mmc5","n163","sunsoft5b"};return names[i];}
    bool active()const{return bool(core);}
    std::string prefix()const{return "track_"+std::to_string(track);}
    void finish(bool cancel=false){
        bool ok=mix.close();for(auto& s:stems)ok=s.close()&&ok;
        if(cancel&&track>0){std::error_code ec;std::filesystem::remove(folder/(prefix()+".wav"),ec);for(int i=0;i<11;++i)if(enabled[i])std::filesystem::remove(folder/(prefix()+"_"+name(i)+".wav"),ec);}
        core.reset();status=cancel?"EXPORT CANCELLED / COMPLETED TRACKS KEPT":ok?"EXPORT COMPLETE":"WAV FINALIZATION FAILED";
    }
    bool startTrack(){
        if(!ciphernes_nsf_select_track(core.get(),track))return false;
        int duration=ciphernes_nsf_track_duration(core.get(),track,0),fadeMs=ciphernes_nsf_track_duration(core.get(),track,1);
        double length=duration>=0?double(duration)/1000:fallback,fadeSec=fadeMs>=0?double(fadeMs)/1000:fade;
        fadeSec=std::clamp(fadeSec,0.,60.);double total=std::clamp(duration>=0?length+fadeSec:length,0.05,3600.0);
        goal=uint64_t(std::llround(total*rate));fadeStart=uint64_t(std::llround(std::max(0.,total-fadeSec)*rate));written=0;
        if(!mix.open((folder/(prefix()+".wav")).string(),rate))return false;
        if(withStems)for(int i=0;i<11;++i)if(enabled[i]&&!stems[i].open((folder/(prefix()+"_"+name(i)+".wav")).string(),rate))return false;
        ciphernes_nsf_capture_stems(core.get(),withStems);return true;
    }
    bool begin(CIPHERNES_Handle* source,const std::string& dir,int sampleRate,int seconds,int fadeSeconds,bool all,bool split){
        if(active())return false;core.reset(ciphernes_nsf_clone(source));if(!core)return false;
        rate=sampleRate;fallback=seconds;fade=fadeSeconds;withStems=split;done=0;track=all?1:ciphernes_nsf_get_track(source);last=all?ciphernes_nsf_get_track_count(source):track;
        int mask=ciphernes_nsf_expansion_mask(source);for(int i=0;i<11;++i)enabled[i]=i<5||(mask&(1<<(i-5)));
        std::error_code ec;std::filesystem::create_directories(dir,ec);if(ec){core.reset();return false;}
        for(int n=1;;++n){folder=std::filesystem::path(dir)/("NSF_export_"+std::to_string(n));if(std::filesystem::create_directory(folder,ec))break;if(ec||n>10000){core.reset();return false;}}
        ciphernes_nsf_set_sample_rate(core.get(),rate);if(!startTrack()){finish(true);return false;}status="EXPORT RUNNING";return true;
    }
    void pump(int budget=8){
        if(!active())return;const auto deadline=std::chrono::steady_clock::now()+std::chrono::milliseconds(8);
        for(int j=0;j<budget;++j){
            if(!ciphernes_run_frame(core.get())){finish(true);status="EXPORT EXECUTION FAILED";return;}
            int16_t pcm[4096];int n=ciphernes_take_audio_samples_i16(core.get(),pcm,4096);int keep=int(std::min<uint64_t>(n,goal-written));
            auto block=[&](int count){std::vector<int16_t> v(pcm,pcm+count);for(int k=0;k<count;++k)if(written+k>=fadeStart&&goal>fadeStart)v[k]=int16_t(v[k]*double(goal-written-k)/double(goal-fadeStart));return v;};
            bool ok=mix.append(block(keep));
            if(withStems)for(int i=0;i<11;++i){int m=ciphernes_nsf_take_stem(core.get(),i,pcm,4096);if(enabled[i])ok=ok&&m==n&&stems[i].append(block(std::min(m,keep)));}
            if(!ok){finish(true);status="EXPORT WRITE FAILED";return;}written+=keep;
            if(written>=goal){bool closed=mix.close();for(auto& s:stems)closed=s.close()&&closed;if(!closed){finish(true);status="EXPORT FINALIZATION FAILED";return;}++done;if(track>=last){finish();return;}++track;if(!startTrack()){finish(true);status="EXPORT TRACK FAILED";return;}}
            if(std::chrono::steady_clock::now()>=deadline)break;
        }
    }
};

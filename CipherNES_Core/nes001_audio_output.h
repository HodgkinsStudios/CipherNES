#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>

// Stock NES-001 board output and host decimator. The board values are from the NES-001 R7/R8/C23
// input network and R6/C21 feedback. The separate decimator is an output
// sampling choice, not an extra analog component fitted to a test ROM.
class Nes001AudioOutput {
public:
    static constexpr std::size_t oversampling = 8;
    static constexpr std::size_t taps = 161;
    static constexpr double highPassSeconds = 7.5e-3;
    static constexpr double lowPassSeconds = 10.34e-6;
    struct SignalState {
        double remaining = 0.0;
        double area = 0.0;
        double bias = 0.0;
        double output = 0.0;
        uint16_t head = 0;
        uint8_t phase = 0;
        std::array<float,taps> history{};
    };
    bool configure(double duration, double outputRate) {
        if (!std::isfinite(duration) || duration<=0 || duration>1e-4 ||
            !std::isfinite(outputRate) || outputRate<8000 || outputRate>384000) return false;
        if (duration!=dt_) {
            hp_ = -std::expm1(-duration/highPassSeconds);
            lp_ = -std::expm1(-duration/lowPassSeconds);
            dt_=duration;
        }
        const auto h=1.0/(oversampling*outputRate);
        if (h!=sample_) {
            sample_=h;
            state_.remaining=h;
            state_.area=0.0;
            state_.head=0;
            state_.phase=0;
            mirror_.fill(static_cast<float>(state_.output));
        } else if (state_.remaining==0.0) state_.remaining=h;
        return true;
    }
    void reset() {
        state_ = SignalState{};
        state_.remaining = sample_;
        mirror_.fill(0);
    }
    SignalState snapshot() const {
        SignalState result=state_;
        std::copy_n(mirror_.cbegin(),taps,result.history.begin());
        return result;
    }
    // Align a rate transition or legacy state migration to the existing
    // host sample accumulator without inventing prior waveform history.
    void alignPhase(double elapsed) {
        if (!(sample_>0) || !std::isfinite(elapsed) || elapsed<0) return;
        const double period=oversampling*sample_;
        elapsed=std::fmod(elapsed,period);
        const auto phase=std::min<unsigned>(oversampling-1, unsigned(elapsed/sample_));
        const double partial=std::min(sample_,std::max(0.0,elapsed-phase*sample_));
        state_.phase=uint8_t(phase);
        state_.remaining=sample_-partial;
        if (!(state_.remaining>0)) state_.remaining=sample_;
        state_.area=partial*state_.output;
    }
    void prime(double current, double elapsed) {
        reset();
        state_.bias=current; // unknown old capacitors: no fictitious DC click
        alignPhase(elapsed);
    }
    bool restore(const SignalState& x) {
        if (sample_<=0 || x.head>=taps || x.phase>=oversampling ||
            !(x.remaining>0) || x.remaining>sample_*(1.0+1e-12) ||
            !std::isfinite(x.area) || std::abs(x.area)>4*sample_ ||
            !std::isfinite(x.bias) || std::abs(x.bias)>4 ||
            !std::isfinite(x.output) || std::abs(x.output)>4) return false;
        for(float y:x.history)if(!std::isfinite(y)||std::abs(y)>4)return false;
        state_=x;
        std::copy(x.history.cbegin(),x.history.cend(),mirror_.begin());
        std::copy(x.history.cbegin(),x.history.cend(),mirror_.begin()+taps);
        return true;
    }
    template<class Emitter> void feed(double input, Emitter&& emit) {
        if (sample_<=0) return;
        // Output sign is inverted at U9E. The common absolute gain is managed
        // by the host; the nonlinear pulse/TND source already includes their
        // relative summing resistor weights.
        const double old=state_.output;
        const double difference=input-state_.bias;
        state_.bias+=hp_*difference;
        state_.output+=lp_*(-difference-state_.output);
        const double held=0.5*(old+state_.output);
        double left=dt_;
        while(left>=state_.remaining) {
            const double span=state_.remaining;
            state_.area+=span*held;
            mirror_[state_.head]=mirror_[state_.head+taps]=static_cast<float>(state_.area/sample_);
            if (++state_.head>=taps) state_.head=0;
            if (++state_.phase>=oversampling) {
                state_.phase=0;
                emit(decimate());
            }
            state_.remaining=sample_;
            state_.area=0.0;
            left-=span;
        }
        state_.area+=left*held;
        state_.remaining-=left;
    }
    static const std::array<double,taps>& weights() {
        static const auto result=[] {
            std::array<double,taps> b{};
            constexpr double pi=3.1415926535897932384626433832795;
            constexpr double st=1.0/double(oversampling);
            // Numerical window constants, independent of the NES-001 circuit.
            constexpr double beta=8.0;
            const double scale=1/i0(beta);
            double norm=0;
            for(std::size_t j=0;j<taps;++j){
                const int k=int(j)-int(taps/2);
                const double y=double(k)/(taps/2);
                const double s=k?std::sin(pi*st*k)/(pi*k):st;
                b[j]=s*i0(beta*std::sqrt(std::max(0.0,1.0-y*y)))*scale;
                norm+=b[j];
            }
            for(auto& v:b)v/=norm;
            return b;
        }();
        return result;
    }
private:
    // Keep the 161-tap convolution out of the per-half-cycle hot path.
    // Its original float pair addition and double sequential accumulation
    // order remain exactly the same.
#if defined(__GNUC__) || defined(__clang__)
    __attribute__((noinline))
#endif
    float decimate() const {
        const auto& w=weights();
        const float* h=mirror_.data()+state_.head;
        double sum=0.0;
        for(std::size_t i=0;i<taps/2;++i)sum+=(h[i]+h[taps-1-i])*w[i];
        sum+=h[taps/2]*w[taps/2];
        return static_cast<float>(sum);
    }
    static double i0(double x) {
        const double y=x*x*0.25;
        double v=1, sum=1;
        for(unsigned i=1;i<28;++i){v*=y/(i*i);sum+=v;}
        return sum;
    }
    double dt_=0.0,sample_=0.0,hp_=0.0,lp_=0.0;
    SignalState state_{};
    std::array<float,taps*2> mirror_{};
};

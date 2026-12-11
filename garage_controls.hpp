#pragma once

#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <limits>
#include "garage_replica.hpp"

namespace garage_controls {
inline constexpr std::uint64_t modelKey=0x4A107770FE63D53Aull;
enum class Phase : unsigned char { parked, active, retiring };
enum class Button { spawn, despawn };
struct Frame {
    Phase phase{};
    bool owned{};
    std::uint64_t epoch{},revision{},car{},model{};
    float x{},y{},z{},heading{};
};
inline std::uint64_t fromBE(const unsigned char* p,unsigned n) {
    std::uint64_t value=0;
    while(n--) value=(value<<8)|*p++;
    return value;
}
inline float floatBE(const unsigned char* p) {
    static_assert(sizeof(float)==4 && std::numeric_limits<float>::is_iec559);
    auto raw=static_cast<std::uint32_t>(fromBE(p,4));
    float f{};
    std::memcpy(&f,&raw,sizeof f);
    return f;
}
inline bool decode(const unsigned char* b,unsigned n,Frame& out) {
    if(!b || n!=54 || std::memcmp(b,"SGW1",4)!=0 || b[4]>2 || b[5]>1) return false;
    Frame f{static_cast<Phase>(b[4]),b[5]!=0,fromBE(b+6,8),fromBE(b+14,8),fromBE(b+22,8),fromBE(b+30,8),
            floatBE(b+38),floatBE(b+42),floatBE(b+46),floatBE(b+50)};
    if(!f.epoch || !f.revision) return false;
    if(f.phase==Phase::active) {
        if(!f.car || f.model!=modelKey || !std::isfinite(f.x)||!std::isfinite(f.y)||!std::isfinite(f.z)||!std::isfinite(f.heading)||
           std::abs(f.x)>100000.f||std::abs(f.y)>100000.f||std::abs(f.z)>100000.f||f.heading<0.f||f.heading>=360.f) return false;
    } else {
        for(unsigned i=30;i<n;++i) if(b[i]) return false;
        if(f.owned || (f.phase==Phase::retiring ? !f.car : f.car!=0)) return false;
    }
    out=f;return true;
}

struct Receipt { std::uint64_t epoch{},revision{},car{}; };
struct Controls {
    Frame current{};
    garage_replica::Replica replica{};
    bool pending{};
    bool apply(const unsigned char* packet,unsigned n) {
        Frame f{};
        if(!decode(packet,n,f)) return false;
        if(!replica.apply({f.epoch,f.revision,f.phase==Phase::active?f.car:0,true})) return false;
        current=f;
        pending=false;
        return true;
    }
    void denied() {pending=false;}
    void disconnect() {pending=false;replica.loseSession();current={};}
    template<class Send> bool click(Button button,Send&& send) {
        if(!replica.authorized || !current.epoch || pending) return false;
        bool submitted=false;
        if(button==Button::spawn && current.phase==Phase::parked) {
            submitted=send("garagewire spawn");
        } else if(button==Button::despawn && current.phase==Phase::active && current.owned && current.car) {
            char cmd[64]{};
            const int bytes=std::snprintf(cmd,sizeof cmd,"garagewire despawn %llu",static_cast<unsigned long long>(current.car));
            submitted=bytes>0&&bytes<static_cast<int>(sizeof cmd)&&send(cmd);
        }
        pending=submitted;
        return submitted;
    }
    // After the engine reports true absence. Also covers a client that
    // never saw the active snapshot and hasn't created its replica.
    bool receipt(Receipt& out) const {
        if(current.phase!=Phase::retiring || !current.car || !replica.authorized ||
           replica.exact || replica.spawning) return false;
        out={current.epoch,current.revision,current.car};
        return true;
    }
};
}

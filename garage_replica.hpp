#pragma once

#include <cstdint>

namespace garage_replica {

// Never identify a car by model, position, or a nearest-vehicle lookup.
// This state machine only accepts the exact engine handle returned during
// the spawn of a named, versioned garage entity. The transport/engine and
// the RP page must be connected before it can be used in a live lobby.
struct Handle {
    std::uint64_t lo{}, hi{};
    explicit operator bool() const { return lo || hi; }
    friend bool operator==(Handle a, Handle b) { return a.lo == b.lo && a.hi == b.hi; }
};
struct Snapshot {
    std::uint64_t epoch{}, sequence{}, car{};
    bool complete{};
};
struct Order {
    enum Kind { idle, spawn, retire } kind{};
    std::uint64_t epoch{}, car{};
    Handle handle{};
};

struct Replica {
    std::uint64_t epoch{}, seq{}, wanted{}, live{}, liveEpoch{}, spawning{}, spawningEpoch{};
    Handle exact{};
    bool authorized{}, sealed{};

    bool apply(Snapshot s) {
        if(!s.complete || s.epoch == 0 || s.sequence == 0 ||
           s.epoch < epoch || (s.epoch == epoch && (sealed || s.sequence <= seq))) return false;
        epoch = s.epoch; seq = s.sequence; wanted = s.car; authorized = true; sealed = false;
        // A pending create is still tracked until the engine gives an exact
        // handle or reports failure; late spawns cannot become orphaned.
        return true;
    }
    void loseSession() { authorized=false; sealed=true; wanted=0; }
    Order next() const {
        if(exact && (!authorized || epoch != liveEpoch || wanted != live))
            return {Order::retire,liveEpoch,live,exact};
        if(authorized && wanted && !exact && !spawning)
            return {Order::spawn,epoch,wanted,{}};
        return {};
    }
    bool begin(Order o) {
        const auto n=next();
        if(o.kind!=Order::spawn || n.kind!=Order::spawn || o.epoch!=n.epoch || o.car!=n.car || o.handle) return false;
        spawning=o.car; spawningEpoch=o.epoch;
        return true;
    }
    bool created(std::uint64_t fromEpoch, std::uint64_t car, Handle own) {
        if(!spawning || spawning!=car || spawningEpoch!=fromEpoch || exact) return false;
        spawning=0; spawningEpoch=0;
        if(own) { live=car; liveEpoch=fromEpoch; exact=own; }
        return true;
    }
    bool retired(Order o, bool confirmedGone) {
        const auto n=next();
        if(!confirmedGone || o.kind!=Order::retire || n.kind!=Order::retire ||
           o.epoch!=n.epoch || o.car!=n.car || !(o.handle==n.handle)) return false;
        live=0; liveEpoch=0; exact={};
        return true;
    }
};
}

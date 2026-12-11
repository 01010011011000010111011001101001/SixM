#include "garage_controls.hpp"
#include <cassert>
#include <string>
using namespace garage_controls;
static auto frame(unsigned phase, bool owned, unsigned rev, unsigned car) {
    std::array<unsigned char,54> b{};
    std::memcpy(b.data(), "SGW1",4);
    b[4]=phase; b[5]=owned; b[13]=1; b[21]=rev; b[29]=car;
    if (phase==1) for(unsigned i=0;i<8;++i) b[30+i]=modelKey>>(56-8*i);
    return b;
}
int main() {
    Controls first, second;
    auto apply=[](Controls& c,const auto& f){return c.apply(f.data(),f.size());};
    std::string cmd;
    auto send=[&](const char* s){cmd=s;return true;};
    assert(apply(first,frame(0,false,1,0)));
    assert(apply(second,frame(0,false,1,0)));
    assert(second.click(Button::spawn,send) && cmd=="garagewire spawn");
    assert(apply(first,frame(1,false,2,35)));
    assert(apply(second,frame(1,true,2,35)));
    assert(!first.click(Button::despawn,send));
    assert(second.click(Button::despawn,send) && cmd=="garagewire despawn 35");
    assert(apply(first,frame(2,false,3,35)));
    assert(!first.click(Button::spawn,send));
    assert(apply(first,frame(0,false,4,0)));
    assert(first.click(Button::spawn,send));
}

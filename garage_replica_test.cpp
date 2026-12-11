#include "garage_replica.hpp"
#include <cassert>
using namespace garage_replica;
int main(){
    Replica driver, passenger;
    const Handle driverCar{15,2}, passengerCar{25,8};
    assert(driver.apply({1,1,50,true}) && passenger.apply({1,1,50,true}));
    auto createD=driver.next(), createP=passenger.next();
    assert(driver.begin(createD) && passenger.begin(createP));
    assert(driver.created(1,50,driverCar) && passenger.created(1,50,passengerCar));
    assert(driver.next().kind==Order::idle && passenger.next().kind==Order::idle);
    assert(!passenger.apply({1,2,0,false}));
    assert(!driver.apply({1,1,0,true}));
    assert(driver.apply({1,2,0,true}) && passenger.apply({1,2,0,true}));
    auto retireD=driver.next(), retireP=passenger.next();
    assert(retireD.kind==Order::retire && retireD.handle==driverCar);
    assert(retireP.kind==Order::retire && retireP.handle==passengerCar);
    assert(!driver.retired(retireP,true) && !driver.retired(retireD,false));
    assert(driver.retired(retireD,true) && passenger.retired(retireP,true));
    assert(driver.apply({1,3,51,true}) && driver.begin(driver.next()));
    assert(driver.apply({2,1,51,true})); // same ID in a different room
    assert(!driver.apply({1,4,0,true})); // stale old room must not get a vote
    assert(driver.created(1,51,driverCar)); // late engine creation is retired
    auto retireLate=driver.next();
    assert(retireLate.kind==Order::retire && retireLate.epoch==1);
    assert(driver.retired(retireLate,true));
    auto next=driver.next();
    assert(next.kind==Order::spawn && next.epoch==2 && next.car==51);
    assert(driver.begin(next) && driver.created(2,51,passengerCar));
    driver.loseSession();
    assert(!driver.apply({2,2,51,true}));
    auto localCleanup=driver.next();
    assert(localCleanup.kind==Order::retire && localCleanup.handle==passengerCar);
    assert(driver.retired(localCleanup,true) && driver.next().kind==Order::idle);
}

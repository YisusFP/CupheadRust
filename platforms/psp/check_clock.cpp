#include "clock_policy.h"
using namespace powerlab;
static_assert(matches(166,165,95) && matches(166,166,95));
static_assert(!matches(166,333,166) && !matches(166,333,95));
static_assert(!matches(166,165,111) && !matches(222,222,95));
static_assert(matches(266,265,133) && matches(333,333,166));
static_assert(matches(222,222,111) && matches(166,166,83));
static_assert(matches(166,165,83) && !matches(166,165,166));
static_assert(!matches(222,333,166) && !matches(266,266,111));
static_assert(nextProfile(4,1)==5);
#if defined(CUPHEAD_LIVE) || defined(CUPHEAD_PSP_DEV)
static_assert(nextProfile(0,-1)==14 && nextProfile(5,1)==6 && nextProfile(7,1)==8);
static_assert(nextProfile(8,1)==9 && nextProfile(9,1)==10 && nextProfile(10,1)==11);
static_assert(nextProfile(11,1)==12 && nextProfile(12,1)==13 && nextProfile(13,1)==14 && nextProfile(14,1)==0);
static_assert(mhz[initialSpeed(12)]==30 && mhz[initialSpeed(13)]==25 && mhz[initialSpeed(14)]==20);
static_assert(matches(30,30,15) && matches(25,25,12) && matches(20,20,10));
static_assert(matches(30,29,95) && matches(25,24,95) && matches(20,19,95));
static_assert(!matches(30,39,95) && !matches(25,29,95) && !matches(20,24,95) && !matches(20,20,166));
static_assert(mhz[initialSpeed(11)]==40 && matches(40,40,20) && matches(40,39,95));
static_assert(!matches(40,49,95) && !matches(40,40,166));
static_assert(mhz[initialSpeed(8)]==66 && mhz[initialSpeed(9)]==60 && mhz[initialSpeed(10)]==50);
static_assert(matches(66,66,33) && matches(60,60,30) && matches(50,50,25));
static_assert(matches(66,65,95) && matches(60,59,95) && matches(50,49,95));
static_assert(!matches(66,79,95) && !matches(60,65,95) && !matches(50,65,95) && !matches(50,50,166));
static_assert(mhz[initialSpeed(6)]==100 && mhz[initialSpeed(7)]==80);
static_assert(matches(100,100,50) && matches(80,80,40));
static_assert(matches(100,99,95) && matches(80,79,95));
static_assert(!matches(100,132,95) && !matches(80,99,95) && !matches(80,80,166));
#else
static_assert(nextProfile(0,-1)==5 && nextProfile(5,1)==0);
#endif
static_assert(mhz[initialSpeed(5)]==133 && mhz[initialSpeed(4)]==166);
static_assert(mhz[initialSpeed(1)]==222 && mhz[initialSpeed(0)]==333);
static_assert(matches(133,133,66) && matches(133,132,66) && matches(133,132,95));
static_assert(!matches(133,165,95) && !matches(133,333,166) && !matches(133,133,166));
constexpr bool run_tests(){
    Window easy{},busy{},heavy{},one{};
    Governor g{};
    for(int i=0;i<100;i++){
        easy.push(16667,6000);
        busy.push(16667,15100);
        heavy.push(33000,18000);
        one.push(16667,i==0?25000:8000);
    }
    if(easy.sum!=600000 || easy.elapsed!=1666700 || easy.late)return false;
    if(one.p99()!=8250 || one.late!=1 || one.peak!=25000)return false;
    for(int i=0;i<5;i++)if(g.update(1,easy)!=1)return false;
    if(g.update(1,easy)!=0 || g.update(0,easy)!=0)return false;
    for(int j=0;j<30;++j)if(g.update(0,easy)!=0)return false;
    if(g.update(initialSpeed(5),easy)!=1)return false;
    if(g.update(0,busy)!=0 || g.update(0,busy)!=1)return false;
    if(g.update(1,heavy)!=3 || g.update(3,heavy)!=3)return false;
    if(g.update(1,one)!=1 || g.update(1,easy)!=1)return false;
    Window resume{};
    resume.push(1000000,900000);
    return resume.p99()==900000;
}
static_assert(run_tests(),"clock policy regression");

#include "prediction_policy.h"
static_assert(can_reuse_pending(1024,-1,false,false));
static_assert(!can_reuse_pending(0,-1,false,false));
static_assert(!can_reuse_pending(1024,0,false,false));
static_assert(!can_reuse_pending(1024,-1,true,false));
static_assert(!can_reuse_pending(1024,-1,false,true));
static_assert(allow_prediction(5499,0,0,0));
static_assert(!allow_prediction(5500,0,0,0));
static_assert(!allow_prediction(1000,1,0,0));
static_assert(!allow_prediction(1000,0,1,0));
static_assert(!allow_prediction(1000,0,0,1));
static_assert(eviction_age(200,20,180)<eviction_age(200,100,0));
static_assert(eviction_age(300,20,100)>eviction_age(300,250,0));
static_assert(eviction_age(10,0,180)>eviction_age(10,2,0));
static_assert(eviction_age(1,~0u,0)==2);

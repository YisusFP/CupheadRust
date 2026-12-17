#pragma once
namespace perf {
void map_wake(bool fromLevel);
void map_enter(unsigned loadStart);
void map_sample();
void save_map();
}

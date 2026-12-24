#pragma once
#include <Geode/Geode.hpp>

namespace spamreg {
struct Clearance {
    float up = 0.f;
    float down = 0.f;
    bool safeUp = false;
    bool safeDown = false;
    bool blockedAhead = false;
};

class ObjectScanner {
public:
    static Clearance scan(cocos2d::CCArray* objects,
                          cocos2d::CCPoint playerPosition,
                          cocos2d::CCRect playerBounds,
                          float horizontalDirection,
                          float lookAhead,
                          float verticalProbe);
};
}

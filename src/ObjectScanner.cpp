#include "ObjectScanner.hpp"
#include <algorithm>
#include <cmath>

using namespace geode::prelude;

namespace spamreg {
namespace {
constexpr float kHorizontalPadding = 5.f;
constexpr float kVerticalPadding = 4.f;
constexpr float kMinimumClearance = 24.f;

bool overlapsX(float left, float right, const cocos2d::CCRect& box) {
    return right > box.getMinX() && left < box.getMaxX();
}
}

Clearance ObjectScanner::scan(CCArray* objects, CCPoint pos, CCRect player,
                              float direction, float lookAhead, float verticalProbe) {
    Clearance result{};
    if (!objects || !std::isfinite(pos.x) || !std::isfinite(pos.y) ||
        !std::isfinite(lookAhead) || !std::isfinite(verticalProbe) ||
        lookAhead <= 0.f || verticalProbe <= 0.f) {
        return result;
    }

    direction = direction < 0.f ? -1.f : 1.f;
    const float halfW = std::max(2.f, player.size.width * 0.5f);
    const float halfH = std::max(2.f, player.size.height * 0.5f);
    const float yTop = pos.y + halfH;
    const float yBottom = pos.y - halfH;

    constexpr int kSamples = 5;
    float nearestAbove = verticalProbe;
    float nearestBelow = verticalProbe;

    for (int sample = 1; sample <= kSamples; ++sample) {
        const float fraction = static_cast<float>(sample) / kSamples;
        const float probeX = pos.x + direction * lookAhead * fraction;
        const float xLeft = probeX - halfW - kHorizontalPadding;
        const float xRight = probeX + halfW + kHorizontalPadding;

        for (unsigned int i = 0; i < objects->count(); ++i) {
            auto object = typeinfo_cast<GameObject*>(objects->objectAtIndex(i));
            if (!object || object->m_isPassable || object->m_isDecoration ||
                object->m_isDecoration2 || object->m_isDisabled2 || object->m_isHide) {
                continue;
            }

            const auto box = object->getBoundingBox();
            if (box.size.width <= 0.f || box.size.height <= 0.f ||
                !overlapsX(xLeft, xRight, box)) {
                continue;
            }

            if (box.getMaxY() >= yBottom - kVerticalPadding &&
                box.getMinY() <= yTop + kVerticalPadding) {
                result.blockedAhead = true;
            }
            if (box.getMinY() >= yTop) {
                nearestAbove = std::min(nearestAbove, box.getMinY() - yTop);
            }
            if (box.getMaxY() <= yBottom) {
                nearestBelow = std::min(nearestBelow, yBottom - box.getMaxY());
            }
        }
    }

    result.up = std::max(0.f, nearestAbove);
    result.down = std::max(0.f, nearestBelow);
    result.safeUp = !result.blockedAhead && result.up >= kMinimumClearance;
    result.safeDown = !result.blockedAhead && result.down >= kMinimumClearance;
    return result;
}
}

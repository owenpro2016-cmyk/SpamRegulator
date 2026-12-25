#include "ObjectScanner.hpp"
#include <algorithm>
#include <cmath>

using namespace geode::prelude;

namespace spamreg {
namespace {
constexpr float kHorizontalPadding = 5.f;
constexpr float kVerticalPadding = 4.f;
constexpr float kMinimumClearance = 24.f;

bool isFiniteRect(const cocos2d::CCRect& rect) {
    return std::isfinite(rect.origin.x) &&
           std::isfinite(rect.origin.y) &&
           std::isfinite(rect.size.width) &&
           std::isfinite(rect.size.height) &&
           rect.size.width > 0.f &&
           rect.size.height > 0.f;
}

bool overlapsX(float left, float right, const cocos2d::CCRect& box) {
    return right > box.getMinX() && left < box.getMaxX();
}
}

Clearance ObjectScanner::scan(CCArray* objects, CCPoint pos, CCRect player,
                              float direction, float lookAhead, float verticalProbe) {
    Clearance result{};

    // Invalid input must fail closed: no direction is considered safe.
    if (!objects || !std::isfinite(pos.x) || !std::isfinite(pos.y) ||
        !isFiniteRect(player) || !std::isfinite(direction) ||
        !std::isfinite(lookAhead) || !std::isfinite(verticalProbe) ||
        lookAhead <= 0.f || verticalProbe <= 0.f) {
        return result;
    }

    direction = direction < 0.f ? -1.f : 1.f;

    // Use the player's actual bounding box as the corridor origin. This keeps
    // the scan aligned with the same parent-space AABBs returned by getBoundingBox().
    const float playerLeft = player.getMinX();
    const float playerRight = player.getMaxX();
    const float playerBottom = player.getMinY();
    const float playerTop = player.getMaxY();
    const float halfWidth = player.size.width * 0.5f;

    // Scan the complete swept horizontal corridor rather than five sample
    // points. A thin obstacle between sample points can no longer be skipped.
    const float forwardEnd = (direction > 0.f)
        ? playerRight + lookAhead
        : playerLeft - lookAhead;
    const float corridorLeft = std::min(
        direction > 0.f ? playerRight : forwardEnd,
        direction > 0.f ? forwardEnd : playerLeft
    ) - kHorizontalPadding;
    const float corridorRight = std::max(
        direction > 0.f ? playerRight : forwardEnd,
        direction > 0.f ? forwardEnd : playerLeft
    ) + kHorizontalPadding;

    float nearestAbove = verticalProbe;
    float nearestBelow = verticalProbe;

    for (unsigned int i = 0; i < objects->count(); ++i) {
        auto object = typeinfo_cast<GameObject*>(objects->objectAtIndex(i));
        if (!object || object->m_isPassable || object->m_isDecoration ||
            object->m_isDecoration2 || object->m_isDisabled2 || object->m_isHide) {
            continue;
        }

        const auto box = object->getBoundingBox();
        if (!isFiniteRect(box) || !overlapsX(corridorLeft, corridorRight, box)) {
            continue;
        }

        // Any object intersecting the player's current vertical lane blocks
        // the corridor, including the padding around the player's hitbox.
        if (box.getMaxY() >= playerBottom - kVerticalPadding &&
            box.getMinY() <= playerTop + kVerticalPadding) {
            result.blockedAhead = true;
        }

        // Track the nearest obstacle above and below across the whole corridor.
        if (box.getMinY() >= playerTop) {
            nearestAbove = std::min(nearestAbove, box.getMinY() - playerTop);
        }
        if (box.getMaxY() <= playerBottom) {
            nearestBelow = std::min(nearestBelow, playerBottom - box.getMaxY());
        }
    }

    result.up = std::max(0.f, nearestAbove);
    result.down = std::max(0.f, nearestBelow);
    result.safeUp = !result.blockedAhead && result.up >= kMinimumClearance;
    result.safeDown = !result.blockedAhead && result.down >= kMinimumClearance;
    return result;
}
}

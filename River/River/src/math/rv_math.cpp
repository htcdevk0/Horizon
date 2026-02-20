#include <math.h>
#include <river.h>

RV_API float rvLinearFloat(float current, float target, float speed) {
    float delta = target - current;

    if (fabsf(delta) < 0.0001f)
        return target;

    return current + delta * speed;
}

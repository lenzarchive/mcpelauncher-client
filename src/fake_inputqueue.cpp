#include "win_compat.h"
#include "fake_inputqueue.h"

#include <stdexcept>
#include "armhfrewrite.h"

static float _AMotionEvent_getX(const AInputEvent *event, size_t pointerIndex) {
    return ((const FakeMotionEvent *)(const void *)event)->x;
}

static float _AMotionEvent_getY(const AInputEvent *event, size_t pointerIndex) {
    return ((const FakeMotionEvent *)(const void *)event)->y;
}

static float _AMotionEvent_getAxisValue(const AInputEvent *event, int32_t axis, size_t pointerIndex) {
    auto axisFunction = ((const FakeMotionEvent *)(const void *)event)->axisFunction;
    if(axisFunction) {
        return axisFunction(axis);
    }
    int32_t dy = ((const FakeMotionEvent *)(const void *)event)->dy;
    if(dy)
        return dy;
    return 0;
}


void FakeInputQueue::initHybrisHooks(std::unordered_map<std::string, void *> &syms) {
    syms["AInputQueue_getEvent"] = HOSTFN +[](AInputQueue *queue, AInputEvent **outEvent) {
        return ((FakeInputQueue *)(void *)queue)->getEvent((FakeInputEvent **)(void **)outEvent);
    };
    syms["AInputQueue_finishEvent"] = HOSTFN +[](AInputQueue *queue, AInputEvent *event, int handled) {
        ((FakeInputQueue *)(void *)queue)->finishEvent((FakeInputEvent *)(void *)event);
    };
    syms["AInputQueue_preDispatchEvent"] = HOSTFN +[]() {
        return 0;
    };
    syms["AInputEvent_getSource"] = HOSTFN +[](const AInputEvent *event) {
        return ((const FakeInputEvent *)(const void *)event)->source;
    };
    syms["AInputEvent_getType"] = HOSTFN +[](const AInputEvent *event) {
        return ((const FakeInputEvent *)(const void *)event)->type;
    };
    syms["AInputEvent_getDeviceId"] = HOSTFN +[](const AInputEvent *event) {
        return ((const FakeInputEvent *)(const void *)event)->deviceId;
    };
    syms["AKeyEvent_getAction"] = HOSTFN +[](const AInputEvent *event) {
        return ((const FakeKeyEvent *)(const void *)event)->action;
    };
    syms["AKeyEvent_getKeyCode"] = HOSTFN +[](const AInputEvent *event) {
        return ((const FakeKeyEvent *)(const void *)event)->keyCode;
    };
    syms["AKeyEvent_getRepeatCount"] = HOSTFN +[](const AInputEvent *event) {
        return (int32_t)0;
    };
    syms["AKeyEvent_getMetaState"] = HOSTFN +[](const AInputEvent *event) {
        return ((const FakeKeyEvent *)(const void *)event)->metaState;
    };
    syms["AMotionEvent_getAction"] = HOSTFN +[](const AInputEvent *event) {
        return ((const FakeMotionEvent *)(const void *)event)->action;
    };
    syms["AMotionEvent_getPointerCount"] = HOSTFN +[](const AInputEvent *event) {
        return 1;
    };
    syms["AMotionEvent_getButtonState"] = HOSTFN +[](const AInputEvent *event) {
        if(((const FakeMotionEvent *)(const void *)event)->btn)
            return ((const FakeMotionEvent *)(const void *)event)->btn;
        return 0;
    };
    syms["AMotionEvent_getPointerId"] = HOSTFN +[](const AInputEvent *event) {
        return ((const FakeMotionEvent *)(const void *)event)->pointerId;
    };
    
    syms["AMotionEvent_getHistorySize"] = HOSTFN +[](const AInputEvent *event) {
        return 0;
    };

    syms["AMotionEvent_getX"] = HOSTFN ARMHFREWRITE(_AMotionEvent_getX);
    syms["AMotionEvent_getY"] = HOSTFN ARMHFREWRITE(_AMotionEvent_getY);
    syms["AMotionEvent_getRawX"] = HOSTFN ARMHFREWRITE(_AMotionEvent_getX);
    syms["AMotionEvent_getRawY"] = HOSTFN ARMHFREWRITE(_AMotionEvent_getY);
    syms["AMotionEvent_getAxisValue"] = HOSTFN ARMHFREWRITE(_AMotionEvent_getAxisValue);
}

int FakeInputQueue::getEvent(FakeInputEvent **event) {
    if(!keyEvents.empty()) {
        *event = &keyEvents.front();
        return 0;
    }
    if(!motionEvents.empty()) {
        *event = &motionEvents.front();
        return 0;
    }
    return -1;
}

void FakeInputQueue::finishEvent(FakeInputEvent *event) {
    if(!keyEvents.empty() && &keyEvents.front() == event) {
        keyEvents.pop_front();
        return;
    }
    if(!motionEvents.empty() && &motionEvents.front() == event) {
        motionEvents.pop_front();
        return;
    }
    throw std::runtime_error("finishEvent: the event is not the event on the front of queue");
}

void FakeInputQueue::addEvent(FakeKeyEvent event) {
    keyEvents.push_back(event);
}

void FakeInputQueue::addEvent(FakeMotionEvent event) {
    motionEvents.push_back(std::move(event));
}

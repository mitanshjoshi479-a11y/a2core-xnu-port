#include "A2CoreTouchHIDAdapter.h"

#define super AppleEmbeddedHIDEventService
OSDefineMetaClassAndStructors(A2CoreTouchHIDService, AppleEmbeddedHIDEventService)

UInt32 A2CoreTouchHIDService::getPrimaryUsagePage() { return 0x0D; } /* Digitizers */
UInt32 A2CoreTouchHIDService::getPrimaryUsage() { return 0x04; }     /* Touch Screen */

bool A2CoreTouchHIDService::handleStart(IOService *provider)
{
    for (UInt32 i = 0; i < A2CORE_TOUCH_MAX_CONTACTS; ++i) {
        _active[i] = false;
        _lastX[i] = 0;
        _lastY[i] = 0;
    }
    _hasTimestamp = false;
    return super::handleStart(provider);
}

void A2CoreTouchHIDService::handleStop(IOService *provider)
{
    /* The transport must be quiesced before stop; release all active contacts. */
    if (_hasTimestamp) {
        A2CoreTouchFrame empty = {};
        empty.timestamp = _lastTimestamp;
        dispatchFrame(&empty);
    }
    super::handleStop(provider);
}

IOFixed A2CoreTouchHIDService::normalize(UInt32 value, UInt32 maximum)
{
    if (maximum == 0) return 0;
    if (value > maximum) value = maximum;
    return (IOFixed)(((UInt64)value << 16) / maximum);
}

void A2CoreTouchHIDService::submitTouchFrame(const A2CoreTouchFrame *frame)
{
    if (frame == 0 || frame->count > A2CORE_TOUCH_MAX_CONTACTS) return;
    dispatchFrame(frame);
}

/*
 * Build one parent digitizer collection containing per-contact child events.
 * This follows the collection construction in IOHIDEventDriver::handleReport
 * (IOHIDFamily-1090.220.12), rather than dispatchDigitizerEvent()'s single
 * shared transducer state. Every active contact is emitted in each snapshot;
 * a just-released contact is emitted once with range/touch cleared.
 */
bool A2CoreTouchHIDService::dispatchFrame(const A2CoreTouchFrame *frame)
{
    bool seen[A2CORE_TOUCH_MAX_CONTACTS] = { false };
    bool nextActive[A2CORE_TOUCH_MAX_CONTACTS];
    IOFixed nextX[A2CORE_TOUCH_MAX_CONTACTS];
    IOFixed nextY[A2CORE_TOUCH_MAX_CONTACTS];

    for (UInt32 id = 0; id < A2CORE_TOUCH_MAX_CONTACTS; ++id) {
        nextActive[id] = false;
        nextX[id] = _lastX[id];
        nextY[id] = _lastY[id];
    }

    for (UInt32 i = 0; i < frame->count; ++i) {
        const A2CoreTouchContact &c = frame->contacts[i];
        if (c.contactID >= A2CORE_TOUCH_MAX_CONTACTS || seen[c.contactID])
            return false;
        seen[c.contactID] = true;
        if (c.active) {
            nextActive[c.contactID] = true;
            nextX[c.contactID] = normalize(c.x, A2CORE_PANEL_MAX_X);
            nextY[c.contactID] = normalize(c.y, A2CORE_PANEL_MAX_Y);
        }
    }

    IOHIDEvent *collection = 0;
    UInt32 aggregateMask = 0;
    UInt32 aggregateTouch = 0;
    UInt32 aggregateRange = 0;
    UInt32 aggregateButtons = 0;
    UInt64 sumX = 0;
    UInt64 sumY = 0;
    UInt32 activeCount = 0;

    for (UInt32 id = 0; id < A2CORE_TOUCH_MAX_CONTACTS; ++id) {
        const bool wasActive = _active[id];
        const bool isActive = nextActive[id];
        const bool moved = isActive && (!wasActive ||
            nextX[id] != _lastX[id] || nextY[id] != _lastY[id]);
        const bool justReleased = wasActive && !isActive;

        if (isActive) {
            sumX += (UInt32)nextX[id];
            sumY += (UInt32)nextY[id];
            ++activeCount;
        }

        /* Keep every current finger in the collection; send a release once. */
        if (!isActive && !justReleased) continue;

        UInt32 eventMask = 0;
        if (isActive) {
            eventMask |= kIOHIDDigitizerEventRange | kIOHIDDigitizerEventIdentity;
            if (moved) eventMask |= kIOHIDDigitizerEventPosition;
        }
        if (isActive != wasActive)
            eventMask |= kIOHIDDigitizerEventRange | kIOHIDDigitizerEventTouch;

        if (collection == 0) {
            collection = IOHIDEvent::digitizerEvent(frame->timestamp, 0,
                kIOHIDDigitizerTransducerTypeFinger, false, 0, 0, 0, 0, 0, 0, 0, 0);
            if (collection == 0) return false;
            collection->setIntegerValue(kIOHIDEventFieldDigitizerCollection, TRUE);
        }

        IOHIDEvent *child = IOHIDEvent::digitizerEvent(frame->timestamp, id,
            kIOHIDDigitizerTransducerTypeFinger, isActive, 0,
            nextX[id], nextY[id], 0, isActive ? (1 << 16) : 0, 0, 0, 0);
        if (child == 0) {
            collection->release();
            return false;
        }

        child->setIntegerValue(kIOHIDEventFieldDigitizerTouch, isActive);
        child->setIntegerValue(kIOHIDEventFieldDigitizerRange, isActive);
        child->setIntegerValue(kIOHIDEventFieldDigitizerEventMask, eventMask);
        collection->appendChild(child);
        child->release();

        aggregateMask |= eventMask;
        if (isActive) {
            aggregateTouch = 1;
            aggregateRange = 1;
        }
    }

    if (collection != 0) {
        if (activeCount != 0) {
            collection->setFixedValue(kIOHIDEventFieldDigitizerX,
                (IOFixed)(sumX / activeCount));
            collection->setFixedValue(kIOHIDEventFieldDigitizerY,
                (IOFixed)(sumY / activeCount));
        }
        collection->setIntegerValue(kIOHIDEventFieldDigitizerRange, aggregateRange);
        collection->setIntegerValue(kIOHIDEventFieldDigitizerTouch, aggregateTouch);
        collection->setIntegerValue(kIOHIDEventFieldDigitizerEventMask, aggregateMask);
        collection->setIntegerValue(kIOHIDEventFieldDigitizerButtonMask, aggregateButtons);
        dispatchEvent(collection);
        collection->release();
    }

    for (UInt32 id = 0; id < A2CORE_TOUCH_MAX_CONTACTS; ++id) {
        _active[id] = nextActive[id];
        _lastX[id] = nextX[id];
        _lastY[id] = nextY[id];
    }
    _lastTimestamp = frame->timestamp;
    _hasTimestamp = true;
    return true;
}

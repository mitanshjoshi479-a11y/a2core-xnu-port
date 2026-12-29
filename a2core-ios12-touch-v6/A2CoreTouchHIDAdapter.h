#ifndef A2CORE_TOUCH_HID_ADAPTER_H
#define A2CORE_TOUCH_HID_ADAPTER_H

/*
 * Candidate Synaptics RMI4/F12 -> IOHID digitizer collection adapter.
 * The transport must provide complete, validated snapshots from a serialized
 * work-loop context. This class does not perform I2C, GPIO, IRQ or firmware IO.
 *
 * API audit target: apple-oss-distributions/IOHIDFamily tag
 * IOHIDFamily-1090.220.12. Exact pairing with iOS 12.5.6's XNU 4903.272.5
 * is not proven; compile/link compatibility remains unverified.
 */

#include <IOKit/hid/AppleEmbeddedHIDEventService.h>
#include <IOKit/hid/IOHIDEvent.h>

#define A2CORE_TOUCH_MAX_CONTACTS 10 /* F12 capacity/slot IDs not hardware-confirmed. */
#define A2CORE_PANEL_MAX_X 539       /* 540 pixels: coordinate maximum is 539. */
#define A2CORE_PANEL_MAX_Y 959       /* 960 pixels: coordinate maximum is 959. */

struct A2CoreTouchContact {
    UInt32 contactID; /* Must be a stable slot ID in [0, MAX_CONTACTS). */
    bool active;
    UInt16 x;
    UInt16 y;
};

struct A2CoreTouchFrame {
    UInt32 count;
    A2CoreTouchContact contacts[A2CORE_TOUCH_MAX_CONTACTS];
    AbsoluteTime timestamp;
};

class A2CoreTouchHIDService : public AppleEmbeddedHIDEventService
{
    OSDeclareDefaultStructors(A2CoreTouchHIDService)

public:
    /* Complete frame snapshot; omitted previously-active IDs are released. */
    void submitTouchFrame(const A2CoreTouchFrame *frame);

protected:
    virtual bool handleStart(IOService *provider) APPLE_KEXT_OVERRIDE;
    virtual void handleStop(IOService *provider) APPLE_KEXT_OVERRIDE;
    virtual UInt32 getPrimaryUsagePage() APPLE_KEXT_OVERRIDE;
    virtual UInt32 getPrimaryUsage() APPLE_KEXT_OVERRIDE;

private:
    bool _active[A2CORE_TOUCH_MAX_CONTACTS];
    IOFixed _lastX[A2CORE_TOUCH_MAX_CONTACTS];
    IOFixed _lastY[A2CORE_TOUCH_MAX_CONTACTS];
    AbsoluteTime _lastTimestamp;
    bool _hasTimestamp;

    static IOFixed normalize(UInt32 value, UInt32 maximum);
    bool dispatchFrame(const A2CoreTouchFrame *frame);
};

#endif /* A2CORE_TOUCH_HID_ADAPTER_H */

#include "../rmi4/a2_rmi4_f12_parser.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static struct a2_rmi4_f12_layout test_layout(void)
{
    struct a2_rmi4_f12_layout l;
    memset(&l, 0, sizeof(l));
    l.contact_count = 3;
    l.record_stride = 5;
    l.status_offset = 0;
    l.x_low_offset = 1;
    l.x_high_offset = 2;
    l.y_low_offset = 3;
    l.y_high_offset = 4;
    l.status_mask = 0x0f;
    l.active_status_value = 0x01;
    l.max_x = 539;
    l.max_y = 959;
    l.data15_enabled = 1;
    return l;
}

int main(void)
{
    struct a2_rmi4_f12_layout l = test_layout();
    struct a2_rmi4_frame f;
    uint8_t data1[15] = {
        0x01, 0x10, 0x00, 0x20, 0x00,
        0x01, 0x2b, 0x00, 0xbf, 0x03,
        0x00, 0x00, 0x00, 0x00, 0x00
    };
    uint8_t data15[1] = { 0x03 }; /* slots 0 and 1 present */

    assert(a2_rmi4_f12_parse(&l, data1, sizeof(data1),
                             data15, sizeof(data15), &f) == A2_RMI4_PARSE_OK);
    assert(f.contact_count == 3);
    assert(f.active_count == 2);
    assert(f.contacts[0].active && f.contacts[0].x == 16 &&
           f.contacts[0].y == 32);
    assert(f.contacts[1].active && f.contacts[1].x == 43 &&
           f.contacts[1].y == 959);
    assert(!f.contacts[2].active);

    /* A disappearing contact is represented as inactive for HID release. */
    data15[0] = 0x01;
    assert(a2_rmi4_f12_parse(&l, data1, sizeof(data1),
                             data15, sizeof(data15), &f) == A2_RMI4_PARSE_OK);
    assert(f.active_count == 1 && !f.contacts[1].active);

    assert(a2_rmi4_f12_parse(&l, data1, 14,
                             data15, sizeof(data15), &f) ==
           A2_RMI4_PARSE_TRUNCATED_DATA1);
    assert(a2_rmi4_f12_parse(&l, data1, sizeof(data1),
                             data15, 0, &f) ==
           A2_RMI4_PARSE_TRUNCATED_DATA15);

    /* Reject coordinates beyond the panel's declared inclusive maximum. */
    data1[1] = 0x1c; /* 540 = 0x021c */
    data1[2] = 0x02;
    assert(a2_rmi4_f12_parse(&l, data1, sizeof(data1),
                             data15, sizeof(data15), &f) ==
           A2_RMI4_PARSE_COORDINATE_RANGE);

    /* Reject descriptor offsets that point outside a record. */
    l.x_high_offset = l.record_stride;
    assert(a2_rmi4_f12_parse(&l, data1, sizeof(data1),
                             data15, sizeof(data15), &f) ==
           A2_RMI4_PARSE_BAD_LAYOUT);

    puts("A2 RMI4 F12 parser tests: PASS");
    return 0;
}

#include "a2_rmi4_f12_parser.h"

#include <string.h>

static int field_fits(uint8_t offset, uint8_t stride)
{
    return offset < stride;
}

int a2_rmi4_f12_parse(
    const struct a2_rmi4_f12_layout *layout,
    const uint8_t *data1,
    size_t data1_len,
    const uint8_t *data15,
    size_t data15_len,
    struct a2_rmi4_frame *out)
{
    size_t required_data1;
    size_t required_data15;
    unsigned int i;

    if (out == NULL)
        return A2_RMI4_PARSE_BAD_ARGUMENT;

    memset(out, 0, sizeof(*out));

    if (layout == NULL || data1 == NULL)
        return A2_RMI4_PARSE_BAD_ARGUMENT;

    if (layout->contact_count == 0 ||
        layout->contact_count > A2_RMI4_F12_MAX_CONTACTS ||
        layout->record_stride == 0 ||
        layout->status_mask == 0 ||
        (layout->active_status_value & (uint8_t)~layout->status_mask) != 0 ||
        !field_fits(layout->status_offset, layout->record_stride) ||
        !field_fits(layout->x_low_offset, layout->record_stride) ||
        !field_fits(layout->x_high_offset, layout->record_stride) ||
        !field_fits(layout->y_low_offset, layout->record_stride) ||
        !field_fits(layout->y_high_offset, layout->record_stride) ||
        layout->max_x == 0 || layout->max_y == 0)
        return A2_RMI4_PARSE_BAD_LAYOUT;

    required_data1 = (size_t)layout->contact_count *
                     (size_t)layout->record_stride;
    if (data1_len < required_data1)
        return A2_RMI4_PARSE_TRUNCATED_DATA1;

    if (layout->data15_enabled) {
        required_data15 = ((size_t)layout->contact_count + 7u) / 8u;
        if (data15 == NULL || data15_len < required_data15)
            return A2_RMI4_PARSE_TRUNCATED_DATA15;
    }

    out->contact_count = layout->contact_count;

    for (i = 0; i < layout->contact_count; ++i) {
        const uint8_t *record = data1 + ((size_t)i * layout->record_stride);
        uint8_t status = record[layout->status_offset];
        int attention = 1;
        uint16_t x;
        uint16_t y;

        out->contacts[i].slot = (uint8_t)i;

        if (layout->data15_enabled)
            attention = (data15[i / 8u] & (uint8_t)(1u << (i % 8u))) != 0;

        if (!attention ||
            (status & layout->status_mask) != layout->active_status_value) {
            out->contacts[i].active = 0;
            continue;
        }

        x = (uint16_t)record[layout->x_low_offset] |
            ((uint16_t)record[layout->x_high_offset] << 8);
        y = (uint16_t)record[layout->y_low_offset] |
            ((uint16_t)record[layout->y_high_offset] << 8);

        if (x > layout->max_x || y > layout->max_y) {
            memset(out, 0, sizeof(*out));
            return A2_RMI4_PARSE_COORDINATE_RANGE;
        }

        out->contacts[i].active = 1;
        out->contacts[i].x = x;
        out->contacts[i].y = y;
        ++out->active_count;
    }

    return A2_RMI4_PARSE_OK;
}

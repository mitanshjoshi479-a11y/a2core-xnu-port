#ifndef A2_RMI4_F12_PARSER_H
#define A2_RMI4_F12_PARSER_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define A2_RMI4_F12_MAX_CONTACTS 32u

enum a2_rmi4_parse_result {
    A2_RMI4_PARSE_OK = 0,
    A2_RMI4_PARSE_BAD_ARGUMENT = -1,
    A2_RMI4_PARSE_BAD_LAYOUT = -2,
    A2_RMI4_PARSE_TRUNCATED_DATA1 = -3,
    A2_RMI4_PARSE_TRUNCATED_DATA15 = -4,
    A2_RMI4_PARSE_COORDINATE_RANGE = -5
};

/*
 * Descriptor-driven layout. Populate these fields only from the actual
 * A2 panel's F12 query/control descriptors and the matching Samsung driver.
 * No register offsets, record stride, status values, or contact count are
 * assumed by this parser.
 */
struct a2_rmi4_f12_layout {
    uint8_t contact_count;
    uint8_t record_stride;
    uint8_t status_offset;
    uint8_t x_low_offset;
    uint8_t x_high_offset;
    uint8_t y_low_offset;
    uint8_t y_high_offset;
    uint8_t status_mask;
    uint8_t active_status_value;
    uint16_t max_x;
    uint16_t max_y;
    uint8_t data15_enabled;
};

struct a2_rmi4_contact {
    uint8_t slot;
    uint8_t active;
    uint16_t x;
    uint16_t y;
};

struct a2_rmi4_frame {
    uint8_t contact_count;
    uint8_t active_count;
    struct a2_rmi4_contact contacts[A2_RMI4_F12_MAX_CONTACTS];
};

/*
 * Parse one complete Data 1 frame and, when configured, its Data 15
 * attention bitmap. The output is cleared before parsing. A contact absent
 * from the attention bitmap or not in the configured active status is
 * returned as inactive, allowing the HID layer to generate releases.
 */
int a2_rmi4_f12_parse(
    const struct a2_rmi4_f12_layout *layout,
    const uint8_t *data1,
    size_t data1_len,
    const uint8_t *data15,
    size_t data15_len,
    struct a2_rmi4_frame *out);

#ifdef __cplusplus
}
#endif
#endif

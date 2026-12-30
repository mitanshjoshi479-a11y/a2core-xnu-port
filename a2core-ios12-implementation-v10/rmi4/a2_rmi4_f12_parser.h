#ifndef A2_RMI4_F12_PARSER_H
#define A2_RMI4_F12_PARSER_H
#include <stddef.h>
#include <stdint.h>
#define A2_RMI4_F12_MAX_CONTACTS 32u
enum a2_parse_result {
 A2_PARSE_OK=0, A2_PARSE_BAD_ARGUMENT=-1, A2_PARSE_BAD_LAYOUT=-2,
 A2_PARSE_TRUNCATED_DATA1=-3, A2_PARSE_TRUNCATED_DATA15=-4,
 A2_PARSE_COORDINATE_RANGE=-5
};
/* Values must come from the actual F12 descriptors; never guess them. */
struct a2_f12_layout {
 uint8_t count,stride,status_off,xlo_off,xhi_off,ylo_off,yhi_off;
 uint8_t status_mask,active_value,data15_enabled;
 uint16_t max_x,max_y;
};
struct a2_contact { uint8_t slot,active; uint16_t x,y; };
struct a2_frame { uint8_t count,active_count; struct a2_contact contacts[A2_RMI4_F12_MAX_CONTACTS]; };
int a2_f12_parse(const struct a2_f12_layout *,const uint8_t *,size_t,
                 const uint8_t *,size_t,struct a2_frame *);
#endif

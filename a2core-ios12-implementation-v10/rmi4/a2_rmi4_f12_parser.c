#include "a2_rmi4_f12_parser.h"
#include <string.h>
static int fits(uint8_t off,uint8_t stride){return off<stride;}
int a2_f12_parse(const struct a2_f12_layout *l,const uint8_t *d1,size_t n1,
 const uint8_t *d15,size_t n15,struct a2_frame *out){
 size_t need; unsigned i;
 if(!out)return A2_PARSE_BAD_ARGUMENT;
 memset(out,0,sizeof(*out));
 if(!l||!d1)return A2_PARSE_BAD_ARGUMENT;
 if(!l->count||l->count>A2_RMI4_F12_MAX_CONTACTS||!l->stride||
    !l->status_mask||(l->active_value&(uint8_t)~l->status_mask)||
    !fits(l->status_off,l->stride)||!fits(l->xlo_off,l->stride)||
    !fits(l->xhi_off,l->stride)||!fits(l->ylo_off,l->stride)||
    !fits(l->yhi_off,l->stride)||!l->max_x||!l->max_y)
    return A2_PARSE_BAD_LAYOUT;
 need=(size_t)l->count*l->stride;
 if(n1<need)return A2_PARSE_TRUNCATED_DATA1;
 if(l->data15_enabled){
  need=((size_t)l->count+7u)/8u;
  if(!d15||n15<need)return A2_PARSE_TRUNCATED_DATA15;
 }
 out->count=l->count;
 for(i=0;i<l->count;i++){
  const uint8_t *r=d1+(size_t)i*l->stride;
  int present=!l->data15_enabled||((d15[i/8u]>>(i%8u))&1u);
  uint16_t x,y; out->contacts[i].slot=(uint8_t)i;
  if(!present||((r[l->status_off]&l->status_mask)!=l->active_value))continue;
  x=(uint16_t)r[l->xlo_off]|((uint16_t)r[l->xhi_off]<<8);
  y=(uint16_t)r[l->ylo_off]|((uint16_t)r[l->yhi_off]<<8);
  if(x>l->max_x||y>l->max_y){memset(out,0,sizeof(*out));return A2_PARSE_COORDINATE_RANGE;}
  out->contacts[i].active=1;out->contacts[i].x=x;out->contacts[i].y=y;out->active_count++;
 }
 return A2_PARSE_OK;
}

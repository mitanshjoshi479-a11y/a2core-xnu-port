#include "../rmi4/a2_rmi4_f12_parser.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 struct a2_f12_layout l={3,5,0,1,2,3,4,0x0f,0x01,1,539,959};
 struct a2_frame f;
 uint8_t d1[15]={1,16,0,32,0, 1,43,0,0xbf,3, 0,0,0,0,0};
 uint8_t d15[1]={3};
 assert(a2_f12_parse(&l,d1,sizeof(d1),d15,1,&f)==A2_PARSE_OK);
 assert(f.count==3&&f.active_count==2);
 assert(f.contacts[0].active&&f.contacts[0].x==16&&f.contacts[0].y==32);
 assert(f.contacts[1].active&&f.contacts[1].x==43&&f.contacts[1].y==959);
 d15[0]=1;
 assert(a2_f12_parse(&l,d1,sizeof(d1),d15,1,&f)==A2_PARSE_OK);
 assert(f.active_count==1&&!f.contacts[1].active);
 assert(a2_f12_parse(&l,d1,14,d15,1,&f)==A2_PARSE_TRUNCATED_DATA1);
 assert(a2_f12_parse(&l,d1,sizeof(d1),d15,0,&f)==A2_PARSE_TRUNCATED_DATA15);
 d1[1]=0x1c;d1[2]=2;
 assert(a2_f12_parse(&l,d1,sizeof(d1),d15,1,&f)==A2_PARSE_COORDINATE_RANGE);
 l.xhi_off=l.stride;
 assert(a2_f12_parse(&l,d1,sizeof(d1),d15,1,&f)==A2_PARSE_BAD_LAYOUT);
 puts("RMI4 F12 parser tests: PASS");return 0;
}

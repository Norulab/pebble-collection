#include <pebble.h>
#include "edition.h"

// All coordinates are in a centred 144-unit design space.
static Window *win;
static Layer *layer;
static AppTimer *timer;
static int frame=12;
static GContext *gc;
static int w,h;
static GColor bg,ink,accent,sub;
static int s(int n){return n*w/144;}
static GPoint p(int x,int y){return GPoint(w/2+s(x),h/2+s(y));}
static void rect(int x,int y,int a,int b,GColor col){
  graphics_context_set_fill_color(gc,col);
  GPoint q=p(x,y);
  graphics_fill_rect(gc,GRect(q.x,q.y,s(a),s(b)),0,GCornerNone);
}
static void line(int x,int y,int a,int b,int thick,GColor col){
  graphics_context_set_stroke_color(gc,col);
  graphics_context_set_stroke_width(gc,s(thick)|1);
  graphics_draw_line(gc,p(x,y),p(a,b));
}
static void dot(int x,int y,int r,GColor col){
  graphics_context_set_fill_color(gc,col);
  graphics_fill_circle(gc,p(x,y),s(r));
}
static int dx(int n,int radius){return sin_lookup(n*TRIG_MAX_ANGLE/3600)*radius/TRIG_MAX_RATIO;}
static int dy(int n,int radius){return -cos_lookup(n*TRIG_MAX_ANGLE/3600)*radius/TRIG_MAX_RATIO;}
static void spoke(int n,int r,int end,int weight,GColor c){
  line(dx(n,r),dy(n,r),dx(n,end),dy(n,end),weight,c);
}
static void dial(int hh,int mm){
  for(int j=0;j<12;j++)spoke(j*300,57,65,3,ink);
  spoke((hh%12)*300+mm*5,-7,34,7,bg);
  spoke((hh%12)*300+mm*5,-7,34,5,ink);
  spoke(mm*60,-9,50,5,bg);spoke(mm*60,-9,50,3,accent);
  dot(0,0,5,ink);dot(0,0,2,bg);
}
static void pair(int n,int x,int y,int size,GColor col){
  static const uint16_t glyph[]={0x7b6f,0x2c97,0x73e7,0x73cf,0x5bc9,0x79cf,0x79ef,0x7249,0x7bef,0x7bcf};
  for(int i=0;i<2;i++){
    uint16_t bits=glyph[i?n%10:n/10];
    for(int j=0;j<15;j++){
      int a=x+(j%3+i*4-3)*size,b=y+(j/3-2)*size;
      if(FACE==10||FACE==15)a-=(j/3-2);
      if(FACE==6){
        int r=size/2-1;
        if(frame<12 && (j%3+i*4+j/3)==frame)r=1;
        dot(a,b,r,(bits&(1<<(14-j)))?col:sub);
      }else if(bits&(1<<(14-j))){
        rect(a-size/2,b-size/2,size,size,col);
      }
    }
  }
}
static void clock_row(int hh,int mm,int y,int z,GColor c){
  pair(hh,-4*z,y,z,c);pair(mm,4*z,y,z,c);
  dot(0,y-z,2,c);dot(0,y+z,2,c);
}
static void draw(Layer *l,GContext *ctx){
  gc=ctx;GRect area=layer_get_bounds(l);w=area.size.w;h=area.size.h;
  time_t now=time(NULL);struct tm t=*localtime(&now);
  int hh=t.tm_hour,mm=t.tm_min,dd=t.tm_mday,shift=12-frame;
  if(!clock_is_24h_style()){hh%=12;if(!hh)hh=12;}
  bg=GColorBlack;ink=GColorWhite;
#ifdef PBL_COLOR
  const uint32_t colors[]={0,0xff5555,0xaaff55,0xff5555,0x55ffff,0xffaa55,0xff5500,0xffaa00,0xff5555,0xff55aa,0xff5500,0xffcc55,0x55ffff,0x55ffff,0xff5500,0xff55aa};
  bg=GColorFromHEX(0x000055);accent=GColorFromHEX(colors[FACE]);sub=GColorFromHEX(0x5555aa);
  if(FACE==7||FACE==15)sub=GColorFromHEX(0xaa0055);
  if(FACE==2||FACE==8||FACE==13)bg=GColorFromHEX(0x005555);
#else
  accent=ink;sub=bg;
#endif
  rect(-80,-100,160,200,bg);
  switch(FACE){
  case 1:
    for(int i=-1;i<=1;i+=2){
      rect(i*32-30,-26,60,52,ink);
      pair(i<0?hh:mm,i*32,shift/2,8,bg);
      line(i*32-29,0,i*32+29,0,1,bg);
    }
    pair(dd,0,-45,4,ink);rect(-20,42,40,4,accent);break;
  case 2:
    clock_row(hh,mm,-19,8,ink);
    for(int i=0;i<7;i++){
      int day=(t.tm_wday+6)%7;
      int height=i<day?31:i==day?3+28*t.tm_hour/24:2;
      height=1+height*frame/12;
      rect(-47+14*i,42-height,10,height,i==day?ink:accent);
      if(i==day)rect(-47+14*i,45,10,2,ink);
    }break;
  case 3:
    rect(-26,-55,3,110,accent);pair(dd,-42,0,4,accent);
    pair(hh,14+shift,-26,9,ink);pair(mm,14-shift,26,9,ink);break;
  case 4:
    for(int i=0;i<60;i++)spoke(i*60,i%5?63:58,66,1,i%5?ink:accent);
    for(int i=0;i<12;i++)spoke(mm*60-shift*90-i*15,51-i,57,1,accent);
    clock_row(hh,mm,0,7,ink);rect(-17,28,34,13,ink);rect(-15,30,30,9,bg);rect(17,31,3,7,ink);rect(-14,31,28*battery_state_service_peek().charge_percent/100,7,accent);
    break;
  case 5:{
    int a=(t.tm_hour*60+mm)*5/2-1800-shift*15;
    dot(0,0,63,ink);dot(0,0,61,bg);
    for(int j=0;j<180;j++)spoke(a+j*10,52,60,2,accent);
    dot(dx(a,56),dy(a,56),6,ink);dot(dx(a,56),dy(a,56),3,bg);
    pair(hh,0,-22,7,ink);pair(mm,0,22,7,accent);break;}
  case 6:
    pair(hh,0,-30,10,ink);pair(mm,0,30,10,accent);break;
  case 7:
    dot(0,22+mm/4,24,accent);
    for(int i=0;i<6;i++)line(-72,6+i*10,-15,54+i*5,9,sub);
    for(int i=0;i<6;i++)line(72,3+i*10,9,60+i*5,9,sub);
    rect(-72,49,144,36,bg);
    for(int i=0;i<3;i++){int x=i*12-shift-10;dot(x,42,3,bg);rect(x+2,37,2,7,bg);rect(x-2,44,2,6,bg);}
    clock_row(hh,mm,-24,7,ink);break;
  case 8:
    for(int i=-15;i<=15;i++)line(0,74,dx(i*60+shift*5,170),74+dy(i*60+shift*5,170),1,sub);
    dial(hh,mm);break;
  case 9:
    for(int i=-1;i<=1;i+=2){line(-51,33*i+12,51,33*i-12,2,accent);
      int x=i*29,y=i*49;line(x-6,y,x+6,y,1,ink);line(x,y-6,x,y+6,1,ink);}
    pair(hh,-31,7,7,ink);pair(mm,31,-7,7,accent);dot(-29+frame*5,-33+7-frame,2,ink);
    dot(0,-6,2,ink);dot(0,6,2,ink);break;
  case 10:
    for(int j=-7;j<=7;j++){int x=j*10;line(x-shift,-65,x-7-shift,-51,3,accent);line(x+shift,65,x+7+shift,51,3,ink);}
    line(-70,16,70,-16,2,accent);pair(hh,-15,-24,8,ink);pair(mm,15,24,8,accent);break;
  case 11:
    for(int i=-1;i<=1;i+=2){line(-54,54*i,54,-54*i,9,sub);dot(-43,43*i,4,accent);dot(43,43*i,4,accent);}
    dot(0,36,16,accent);dot(0,36,14,bg);
    for(int i=0;i<3;i++){int a=i*1200+dx(frame*900,shift*55);line(0,36,dx(a,14),36+dy(a,14),2,accent);}
    dial(hh,mm);break;
  case 12:
    for(int i=-64;i<=64;i++){int a=i-mm*2+59;int y=dy(a*110,240/(12+abs(a)));dot(i,y,1,accent);}
    dot(mm*2-59-shift, -20,3,ink);
    pair(hh,0,-41,6,ink);pair(mm,0,41,6,accent);break;
  case 13:
#ifndef PBL_COLOR
    rect(-72,0,144,90,ink);rect(-4,9,58,47,bg);
#endif
    dot(31,-35,13,accent);line(-72,0,72,0,2,ink);
    for(int i=-50;i<0;i++)line(i,0,i,abs(i+23)-24,1,ink);
    pair(hh,-10,-42,6,ink);pair(mm,22,32,7,ink);
    {int y=13+mm/2-shift/2;line(-49,y-5,-24,y,9,GColorBlack);dot(-35,y,3,ink);line(-46,y,-34,y+3,1,ink);line(-41,y,-43,y-14,3,GColorBlack);dot(-25,y-10,2,ink);}
    break;
  case 14:{
    for(int i=0;i<12;i++)spoke(i*300,63,67,2,ink);
    int a=mm*60-shift*60;spoke(a,0,51,3,accent);
    dot(0,0,30,bg);pair(hh,0,0,7,ink);
    int x=dx(a,48),y=dy(a,48);dot(x,y,16,accent);pair(mm,x,y,3,bg);break;}
  case 15:
    dot(0,15,21,accent);for(int i=0;i<4;i++)rect(-22,15+i*4,44,2,bg);
    for(int i=-3;i<=3;i++)line(i*5,34,i*22,87,1,sub);
    rect(-28,33,56,14,ink);rect(-25,35,50,10,bg);
    for(int i=-1;i<=1;i+=2){line(9*i,23,23*i,33,3,ink);dot(16*i,39,frame%4+1,accent);}
    line(-11,23,11,23,2,ink);clock_row(hh,mm,-23,7,ink);break;
  }
}
static void animate(void *data){
  timer=NULL;frame++;layer_mark_dirty(layer);
  if(frame<12)timer=app_timer_register(90,animate,NULL);
}
static void tap(AccelAxisType axis,int32_t direction){
  if(timer)return;
  frame=0;timer=app_timer_register(90,animate,NULL);layer_mark_dirty(layer);
}
static void tick(struct tm *now,TimeUnits units){layer_mark_dirty(layer);}
int main(void){
  win=window_create();Layer *root=window_get_root_layer(win);
  layer=layer_create(layer_get_bounds(root));layer_set_update_proc(layer,draw);layer_add_child(root,layer);
  window_stack_push(win,false);tick_timer_service_subscribe(MINUTE_UNIT,tick);
  accel_tap_service_subscribe(tap);tap(ACCEL_AXIS_X,1);app_event_loop();accel_tap_service_unsubscribe();
  if(timer)app_timer_cancel(timer);
  tick_timer_service_unsubscribe();layer_destroy(layer);window_destroy(win);return 0;
}

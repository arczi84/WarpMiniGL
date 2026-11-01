#include "../Warp3D.library/w3d.h"
#ifdef WM_STATS
#include <devices/timer.h>
#include <proto/exec.h>
#include <proto/timer.h>
/* Time per frame part, logged every 60 presents. Slots: 0 program, 1 seed,
 * 2 present, 3 copy, 4 glFinish at unlock. Counters: 0 locks, 1 seeds, 2 presents. */
#define STATS_EVERY 60
#define STATS_REPORTS 200
extern void qt_debug(const char *);
struct Device *TimerBase;
static struct IORequest stats_io;
static ULONG stats_freq,stats_last,stats_ticks[5],stats_counts[3];
static unsigned stats_reports;
static void stats_number(const char *label,ULONG value){
    char buffer[12],*p=buffer+sizeof(buffer)-1;
    *p=0;do{*--p='0'+value%10;value/=10;}while(value);
    qt_debug(label);qt_debug(p);
}
static ULONG stats_ms(ULONG ticks){return (ULONG)((unsigned long long)ticks*1000/stats_freq);}
static ULONG stats_now(void){
    struct EClockVal now;
    if(!TimerBase){
        if(OpenDevice((CONST_STRPTR)TIMERNAME,UNIT_ECLOCK,&stats_io,0))return 0;
        TimerBase=stats_io.io_Device;
    }
    stats_freq=ReadEClock(&now);
    return now.ev_lo;
}
void wm_stats_mark(int slot){
    ULONG now=stats_now();
    if(!stats_freq)return;
    if(stats_last)stats_ticks[slot]+=now-stats_last;
    stats_last=now;
}
void wm_stats_count(int slot){
    int i;
    ++stats_counts[slot];
    if(slot!=2||stats_counts[2]<STATS_EVERY)return;
    if(stats_reports++<STATS_REPORTS&&stats_freq){
        stats_number("[WMSTATS] presents=",stats_counts[2]);
        stats_number(" locks=",stats_counts[0]);stats_number(" seeds=",stats_counts[1]);
        stats_number(" ms: program=",stats_ms(stats_ticks[0]));stats_number(" seed=",stats_ms(stats_ticks[1]));
        stats_number(" finish=",stats_ms(stats_ticks[4]));stats_number(" present=",stats_ms(stats_ticks[2]));
        stats_number(" copy=",stats_ms(stats_ticks[3]));qt_debug("\n");
    }
    for(i=0;i<5;++i)stats_ticks[i]=0;
    for(i=0;i<3;++i)stats_counts[i]=0;
}
#endif
#ifdef WM_FRAME_TRACE
#include <intuition/intuitionbase.h>
extern void qt_debug(const char *);
unsigned long wm_trace_draws,wm_trace_clears,wm_trace_depth;
static unsigned lines;
static void number(const char *label,ULONG value){
    char text[9];int i;
    for(i=7;i>=0;--i){text[i]="0123456789abcdef"[value&15];value>>=4;}
    text[8]=0;qt_debug(label);qt_debug(text);
}
void wm_trace_event(const char *event,W3D_Context *context){
    if(lines++>=256)return;
    qt_debug("[WMTRACE] ");qt_debug(event);
    number(" bitmap=",context?(ULONG)context->drawregion:0);
    if(context){number(" yoffset=",context->yoffset);number(" width=",context->width);
        number(" height=",context->height);number(" state=",context->state);}
    number(" dirty=",wm_dirty);
    number(" draws=",wm_trace_draws);number(" clears=",wm_trace_clears);
    number(" zclears=",wm_trace_depth);
    number(" active=",(ULONG)IntuitionBase->ActiveWindow);
    qt_debug("\n");
    if(lines==256)qt_debug("[WMTRACE] event limit reached\n");
}
void wm_trace_start(struct BitMap *bitmap){
    lines=0;wm_trace_draws=wm_trace_clears=wm_trace_depth=0;
    qt_debug("[WMTRACE] WarpMiniGL 4.18 TARGET COPY TRACE\n");
    qt_debug("[WMTRACE] MiniGL: ");
    qt_debug(MiniGLBase->lib_IdString?(const char *)MiniGLBase->lib_IdString:"unknown");
    number("\n[WMTRACE] dispatch-size=",MiniGLDispatch->structSize);
    number(" flags=",MiniGLDispatch->backendFlags);
    number(" game-bitmap=",(ULONG)bitmap);qt_debug("\n");
    wm_trace_event("before-create",NULL);
}
#endif

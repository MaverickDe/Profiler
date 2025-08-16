#include "profiler.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
static double freq;
static uint64_t now_ns(void) __attribute__((no_instrument_function));
static void clock_init(void) __attribute__((no_instrument_function));
static void clock_init(void){ LARGE_INTEGER f; QueryPerformanceFrequency(&f); freq = (double)f.QuadPart; }
static uint64_t now_ns(void){ LARGE_INTEGER c; QueryPerformanceCounter(&c); return (uint64_t)((double)c.QuadPart * 1e9 / freq); }
#else
#include <time.h>
static void clock_init(void) __attribute__((no_instrument_function));
static uint64_t now_ns(void) __attribute__((no_instrument_function));
static void clock_init(void) { /* nothing */ }
static uint64_t now_ns(void){ 
    struct timespec ts; 
    clock_gettime(CLOCK_MONOTONIC, &ts); 
    return (uint64_t)ts.tv_sec*1000000000ull + (uint64_t)ts.tv_nsec; }
#endif

typedef struct Entry {
    void *fn;
    uint64_t total_ns;
    uint64_t last_in;
    uint32_t calls;
    struct Entry *next;
} Entry;

#define BUCKETS 4096u
static Entry *tab[BUCKETS] __attribute__((no_instrument_function));
static int ok = 0;

static uint32_t hptr(void *p) __attribute__((no_instrument_function));
static uint32_t hptr(void *p){ uintptr_t x=(uintptr_t)p; x^=x>>33; x*=0xff51afd7ed558ccdULL; x^=x>>33; return (uint32_t)x & (BUCKETS-1); }

static Entry* slot(void *fn) __attribute__((no_instrument_function));
static Entry* slot(void *fn){
    uint32_t h=hptr(fn);
    for(Entry*e=tab[h]; e; e=e->next) if(e->fn==fn) return e;
    Entry*e=(Entry*)calloc(1,sizeof(Entry));
    e->fn=fn; e->next=tab[h]; tab[h]=e; return e;
}

void prof_init(void){ if(!ok){ clock_init(); ok=1; } }
void prof_fini(void){
    FILE*f=fopen("profile.raw","w"); if(!f) return;
    fprintf(f,"#addr,total_ns,calls\n");
    for(size_t i=0;i<BUCKETS;i++) for(Entry*e=tab[i]; e; e=e->next)
        if(e->calls) fprintf(f,"%p,%llu,%u\n", e->fn, (unsigned long long)e->total_ns, e->calls);
    fclose(f);
}

void __attribute__((constructor,no_instrument_function)) _ctor(){ prof_init(); }
void __attribute__((destructor, no_instrument_function))  _dtor(){ prof_fini(); }

void __cyg_profile_func_enter(void *this_fn, void *call_site){
    (void)call_site; if(!ok) return;
    Entry*e=slot(this_fn); e->calls++; e->last_in=now_ns();
}
void __cyg_profile_func_exit(void *this_fn, void *call_site){
    (void)call_site; if(!ok) return;
    Entry*e=slot(this_fn); uint64_t t=now_ns(); if(e->last_in) e->total_ns += (t - e->last_in);
}
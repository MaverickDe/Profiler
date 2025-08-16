#pragma once
void __cyg_profile_func_enter(void *this_fn, void *call_site) __attribute__((no_instrument_function));
void __cyg_profile_func_exit(void *this_fn, void *call_site)  __attribute__((no_instrument_function));
void prof_init(void)  __attribute__((no_instrument_function));
void prof_fini(void)  __attribute__((no_instrument_function));
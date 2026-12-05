// Statically linked Massive ad client SDK (the library behind
// z:\rtw\depts\prog\libraries\middleware\massive\source\massivesubscriberobject.cpp). No symbols survive for the SDK,
// so its entry points have PROVISIONAL names taken from their strings.
#ifndef MASSIVEADCLIENT_H
#define MASSIVEADCLIENT_H

// retail 82A9A988 PROVISIONAL name: the SDK's tick ("MAX Time between Ticks", "Flush Impressions Failed"); bForce
// skips the minimum interval. Long-running loaders call it to keep the client alive.
int MassiveAdClientTick(int bForce);

#endif // MASSIVEADCLIENT_H

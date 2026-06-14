#ifndef SETUP_H
#define SETUP_H

#include <cstdio>

void setup() {
    #ifndef ONLINE_JUDGE
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
        freopen("error.txt", "w", stderr);
    #endif
}

#endif
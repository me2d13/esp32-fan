#ifndef WEB_H
#define WEB_H

#include <Arduino.h>

void webInit();     // register routes (call before webStart)
void webStart();    // start listening; safe to call once WiFi is up
void webHandle();   // serve pending requests

#endif // WEB_H

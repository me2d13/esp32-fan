#ifndef NET_H
#define NET_H

#include <Arduino.h>
#include <WiFi.h>

bool netConfigured();   // SSID/password filled in config.h
bool netConnected();
void netConnect();      // blocking first attempt, prints the address
void netMaintain();     // reconnect in the background after a drop

#endif // NET_H

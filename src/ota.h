#ifndef OTA_H
#define OTA_H

void otaInit();    // register handlers (before otaStart)
void otaStart();   // start listening; call once WiFi is up
void otaHandle();  // service the OTA socket

#endif // OTA_H

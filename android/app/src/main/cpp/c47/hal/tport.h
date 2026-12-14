// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/********************************************//**
 * \file tport.h
 * The port calls used by usbcon.c. src/c47-gtk/hal/tport.c provides them over a pseudo-terminal and a TCP port.
 ***********************************************/
#if !defined(TPORT_H)
  #define TPORT_H

  #include <stdint.h>

  int  tport_start    (void);                           // 0 when started, -1 when neither the pseudo-terminal nor the TCP port can be opened
  void tport_stop     (void);
  int  tport_mounted  (void);                           // 1 while the port is on; the simulator treats this as the USB device being enumerated by the PC
  int  tport_connected(void);                           // 1 when the PC has the port open (DTR)
  void tport_task     (void);                           // Accepts a TCP connection and sends the bytes waiting in the send buffers
  int  tport_rx       (uint8_t *p, int max);            // Copies up to max received bytes; returns their number, 0 when there are none
  int  tport_tx_room  (void);                           // Number of bytes that fit in the send FIFO now
  int  tport_tx       (const void *p, int n);           // Writes n <= tport_tx_room() bytes to the send FIFO and flushes it

#endif // !TPORT_H

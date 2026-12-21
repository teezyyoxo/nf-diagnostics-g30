// SPDX-License-Identifier: MPL-2.0
// Offline bridge fixture for the actual scanner worker and SDK.
#include "scanner.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace diagnostics;
static int fd;
static void reply(int target, int service, int status, const uint8_t* data = NULL, size_t size = 0) {
  uint8_t p[256];
  ssize_t n = recv(fd, p, sizeof(p), 0);
  assert(n >= 7 && p[1] == target && p[6] == service);
  p[0] = 0x81; p[4] = status; p[5] = 2;
  if (size) memcpy(p+6, data, size);
  assert(send(fd,p,size+6,0) == ssize_t(size+6));
}
int main() {
  alarm(8);
  int pair[2];
  assert(socketpair(AF_UNIX,SOCK_DGRAM,0,pair)==0);
  fd=pair[0];
  assert(dup2(pair[1],10)==10);
  setenv("NBT_DIAG_FD","10",1);
  Scanner s;
  assert(s.start());
  s.read(2);
  reply(0x63,0x22,1);
  reply(0x18,0x19,3);
  const uint8_t good[] = {0x59,0x02,0xff};
  reply(0x18,0x19,0,good,sizeof(good));
  reply(0x18,0x03,2);
  while(s.busy()) usleep(1000);
  UnitResult out[kUnitCount];
  s.snapshot(out);
  assert(out[2].state==UnitResult::kRead && !out[2].total);
  s.read(2);
  reply(0x18,0x19,1);
  reply(0x18,0x19,1);
  while(s.busy()) usleep(1000);
  s.snapshot(out);
  assert(out[2].state==UnitResult::kNoAnswer);
  s.read(2);
  reply(0x18,0x19,2);
  while(s.busy()) usleep(1000);
  s.snapshot(out);
  assert(out[2].state==UnitResult::kRefused);
  s.read(2);
  reply(0x18,0x19,3);
  reply(0x18,0x19,3);
  while(s.busy()) usleep(1000);
  s.snapshot(out);
  assert(out[2].state==UnitResult::kNoRoute);
  assert(s.stop(1000));
  close(fd);
  return 0;
}

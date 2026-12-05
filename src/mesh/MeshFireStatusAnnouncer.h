#pragma once

#include "concurrency/OSThread.h"

/**
 * Announces the node shortly after boot, a few times, so the backend sees it
 * as online soon after flashing and registration (see meshFire::statusAnnounceSecs).
 */
class MeshFireStatusAnnouncer : private concurrency::OSThread
{
  public:
    MeshFireStatusAnnouncer();

  protected:
    int32_t runOnce() override;

  private:
    size_t next = 0;
};

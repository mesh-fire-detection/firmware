#include "configuration.h"

#if defined(MESH_FIRE_DETECTION) && HAS_TELEMETRY

#include "Channels.h"
#include "MeshFireDefaults.h"
#include "MeshFireStatusAnnouncer.h"
#include "NodeDB.h"
#include "modules/NodeInfoModule.h"
#include "modules/Telemetry/DeviceTelemetry.h"

MeshFireStatusAnnouncer::MeshFireStatusAnnouncer() : concurrency::OSThread("MeshFireStatus")
{
    setIntervalFromNow(meshFire::statusAnnounceDelaySecs(0) * 1000);
}

int32_t MeshFireStatusAnnouncer::runOnce()
{
    if (meshFire::mayAnnounceStatus(config, channels.hasDefaultChannel())) {
        LOG_INFO("MFD status announcement %u of %u", (unsigned)(next + 1), (unsigned)meshFire::statusAnnounceCount);
        if (nodeInfoModule)
            nodeInfoModule->sendOurNodeInfo(NODENUM_BROADCAST, false, 0, true);
        // A Notecard gateway forwards only telemetry, so NodeInfo alone would not reach the backend.
        if (deviceTelemetryModule)
            deviceTelemetryModule->announceStatus();
    } else {
        LOG_DEBUG("MFD status announcement skipped: node not provisioned");
    }

    next++;
    const uint32_t delaySecs = meshFire::statusAnnounceDelaySecs(next);
    return delaySecs == 0 ? disable() : static_cast<int32_t>(delaySecs * 1000);
}

#endif

#include "MeshFireCapabilities.h"

#ifdef MESH_FIRE_DETECTION
#include "NodeDB.h"
#include "main.h"
#include "notecard/NotecardGateway.h"

#if !MESHTASTIC_EXCLUDE_I2C
extern std::pair<uint8_t, TwoWire *> nodeTelemetrySensorsMap[_meshtastic_TelemetrySensorType_MAX + 1];
#endif

meshtastic_MeshPacket *MeshFireCapabilitiesModule::allocReply()
{
    // The client's own requests arrive with no sender; anything with one came over the mesh.
    if (!currentRequest || currentRequest->from != 0) {
        ignoreRequest = true;
        return nullptr;
    }
    uint8_t flags = 0;
#if defined(ARCH_NRF52) && !MESHTASTIC_EXCLUDE_I2C
    if (notecardPresent())
        flags |= meshFire::hasNotecard;
#endif
#if !MESHTASTIC_EXCLUDE_I2C
    if (nodeTelemetrySensorsMap[meshtastic_TelemetrySensorType_BME680].first)
        flags |= meshFire::hasEnvironmentSensor;
    if (nodeTelemetrySensorsMap[meshtastic_TelemetrySensorType_PMSA003I].first)
        flags |= meshFire::hasParticulateSensor;
#endif
#if HAS_WIFI
    if (config.network.wifi_enabled && moduleConfig.mqtt.enabled)
        flags |= meshFire::isWifiGateway;
#endif
    auto *reply = allocDataPacket();
    reply->decoded.payload.bytes[0] = meshFire::capabilitiesVersion;
    reply->decoded.payload.bytes[1] = flags;
    reply->decoded.payload.size = 2;
    return reply;
}
#endif

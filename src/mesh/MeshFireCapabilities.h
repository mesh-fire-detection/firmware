#pragma once

#include "configuration.h"

#ifdef MESH_FIRE_DETECTION
#include "SinglePortModule.h"

namespace meshFire
{
/** A private port: the request carries nothing, the answer is `capabilitiesVersion` then the flags below. */
constexpr meshtastic_PortNum capabilitiesPort = static_cast<meshtastic_PortNum>(288);
constexpr uint8_t capabilitiesVersion = 1;
constexpr uint8_t hasNotecard = 1 << 0;
constexpr uint8_t hasEnvironmentSensor = 1 << 1;
constexpr uint8_t hasParticulateSensor = 1 << 2;
/** Wi-Fi and the MQTT uplink are both enabled: the node forwards the mesh to the server itself. */
constexpr uint8_t isWifiGateway = 1 << 3;
} // namespace meshFire

/**
 * Tells the app on USB or Bluetooth what hardware the node found, so setup can
 * tell a cellular gateway and a sensor from a base without asking the builder.
 * Answers only its own client: other nodes get nothing.
 */
class MeshFireCapabilitiesModule : public SinglePortModule
{
  public:
    MeshFireCapabilitiesModule() : SinglePortModule("MeshFireCapabilities", meshFire::capabilitiesPort) {}

  protected:
    meshtastic_MeshPacket *allocReply() override;
};
#endif

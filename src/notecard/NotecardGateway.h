#pragma once

#include "configuration.h"

#if defined(MESH_FIRE_DETECTION) && defined(ARCH_NRF52) && !MESHTASTIC_EXCLUDE_I2C
#include "mesh/generated/meshtastic/mesh.pb.h"

void initNotecardGateway();
/** Whether a Notecard answered on I2C at the last check, which runs every 5 to 60 seconds. */
bool notecardPresent();
void queueNotecardTelemetry(const meshtastic_MeshPacket &encrypted, const meshtastic_MeshPacket &decoded, uint8_t channelIndex);
#endif

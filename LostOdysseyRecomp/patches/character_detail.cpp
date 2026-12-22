#include <stdafx.h>
#include <os/logger.h>
#include "settings/config.h"

// Full character detail: skeletal meshes (characters, monsters and other
// animated models) use their most detailed model at every distance.
//
// sub_82758168 (FSkeletalMeshObject::UpdateMinDesiredLODLevel) runs for each
// view that draws a skeletal mesh: r3 the mesh object, r4 the view, r5 the
// bounds, r6 the frame number. From the mesh's screen size it sets the object's
// MaxDistanceFactor (+8) and MinDesiredLODLevel (+4), the last LODInfo entry
// whose DisplayFactor is above that size. The game then draws and animates that
// level. Writing 0 keeps the most detailed one; the rest is left as the game
// computed it.
extern "C" PPC_FUNC(__imp__sub_82758168);

namespace
{
// Render thread only. GetConfig copies the whole config, so read it once a frame.
uint32_t lastFrame = 0;
bool full = false;
}

PPC_FUNC(sub_82758168)
{
    const uint32_t meshObject = ctx.r3.u32;
    const uint32_t frame = ctx.r6.u32;
    __imp__sub_82758168(ctx, base);
    if (frame != lastFrame)
    {
        lastFrame = frame;
        const bool wanted = settings::GetConfig().fullCharacterDetail;
        if (wanted != full)
            LOG_INFO("graphics effects: full character detail {}", wanted ? "on" : "off");
        full = wanted;
    }
    if (full)
        PPC_STORE_U32(meshObject + 4, 0);
}

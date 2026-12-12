/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_VECTORGFX_CSPHEREGPULAYOUT_H
#define GUCEF_VECTORGFX_CSPHEREGPULAYOUT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_CSPHERESHADINGSETTINGS_H
#include "gucefVECTORGFX_CSphereShadingSettings.h"
#define GUCEF_VECTORGFX_CSPHERESHADINGSETTINGS_H
#endif /* GUCEF_VECTORGFX_CSPHERESHADINGSETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Where the channels that the shading of a sphere reads are in the textures for a GPU: byte slots, 4 per texture */
class CSphereGpuLayout
{
    public:

    /** No channel in a texture */
    CSphereGpuLayout( void );

    /** Places the channels that the shading with these settings reads; the wide channels first */
    void Build( const CSphereShadingSettings& settings );

    /** The first byte of the channel, -1 when the shading does not read it */
    Int32 GetSlot( UInt32 channel ) const;

    /** Whether the channel takes 16 bits over two bytes: high, then low */
    bool IsWide( UInt32 channel ) const;

    UInt32 GetTextureCount( void ) const;

    private:

    Int32 m_slot[ CH_COUNT ];
    bool m_wide[ CH_COUNT ];
    UInt32 m_textureCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSPHEREGPULAYOUT_H ? */

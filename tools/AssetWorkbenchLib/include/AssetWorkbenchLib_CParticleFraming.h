/*
 *  AssetWorkbenchLib: the framing of a captured particle effect, robust to particles far from the rest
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

#ifndef ASSETWORKBENCHLIB_CPARTICLEFRAMING_H
#define ASSETWORKBENCHLIB_CPARTICLEFRAMING_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The sphere a camera frames for a particle effect. A box around all particles grows with the farthest one, so a few
 *  particles that are thrown far shrink the effect to a few pixels. This takes the median of the positions per axis as the
 *  centre and the 90th percentile of the distances to that centre as the extent: the outer tenth of the particles may lie
 *  outside of the picture.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CParticleFraming
{
    public:

    CParticleFraming( void );

    void Clear( void );

    /** A particle in world space; 'size' is its largest dimension */
    void Add( Float32 x, Float32 y, Float32 z, Float32 size );

    UInt32 GetParticleCount( void ) const;

    /**
     *  The centre is the median per axis; the radius is the 90th percentile of the distances of the particles to the centre plus
     *  half of the median size, at least 0.1. False when there are no particles
     */
    bool Compute( Float32& cx, Float32& cy, Float32& cz, Float32& radius ) const;

    private:

    struct SEntry
    {
        Float32 x, y, z, size;
    };
    typedef GUCEF::vector< SEntry > TEntryVector;

    TEntryVector m_entries;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPARTICLEFRAMING_H ? */

/*
 *  assetpluginBLEND: The instancing bits of Object.transflag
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "assetpluginBLEND_CBlendInstanceFlags.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Object.transflag */
static const Int64 NegScale = 1 << 2;
static const Int64 InstanceFrames = 1 << 8;
static const Int64 InstanceVertices = 1 << 9;
static const Int64 InstanceRotation = 1 << 10;
static const Int64 InstanceNoSpeciality = 1 << 11;
static const Int64 InstanceGroup = 1 << 12;
static const Int64 InstanceFaces = 1 << 13;
static const Int64 InstanceFacesScale = 1 << 14;
static const Int64 InstanceParticles = 1 << 15;
static const Int64 InstanceCollection = 1 << 8;
static const Int64 InstanceFramesModern = 1 << 12;

/** Blender 2.80 is the first version with collections */
static const UInt32 FirstModernVersion = 280;

}

/*-------------------------------------------------------------------------*/

CBlendInstanceFlags::CBlendInstanceFlags( UInt32 fileVersion )
    : m_isLegacy( fileVersion < FirstModernVersion )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBlendInstanceFlags::EKind
CBlendInstanceFlags::GetKind( Int64 transflag ) const
{GUCEF_TRACE;

    if ( 0 != ( transflag & InstanceVertices ) )
        return KIND_VERTICES;
    if ( 0 != ( transflag & InstanceFaces ) )
        return KIND_FACES;
    if ( 0 != ( transflag & ( m_isLegacy ? InstanceGroup : InstanceCollection ) ) )
        return KIND_COLLECTION;
    if ( 0 != ( transflag & ( m_isLegacy ? InstanceFrames : InstanceFramesModern ) ) )
        return KIND_FRAMES;
    return KIND_NONE;
}

/*-------------------------------------------------------------------------*/

bool
CBlendInstanceFlags::IsRotationUsed( Int64 transflag ) const
{GUCEF_TRACE;

    return 0 != ( transflag & InstanceRotation );
}

/*-------------------------------------------------------------------------*/

bool
CBlendInstanceFlags::IsFaceScaleUsed( Int64 transflag ) const
{GUCEF_TRACE;

    return 0 != ( transflag & InstanceFacesScale );
}

/*-------------------------------------------------------------------------*/

bool
CBlendInstanceFlags::IsParticleInstancing( Int64 transflag ) const
{GUCEF_TRACE;

    return 0 != ( transflag & InstanceParticles );
}

/*-------------------------------------------------------------------------*/

Int64
CBlendInstanceFlags::GetUnknownBits( Int64 transflag ) const
{GUCEF_TRACE;

    const Int64 known = NegScale | InstanceVertices | InstanceRotation | InstanceNoSpeciality | InstanceFaces | InstanceFacesScale | InstanceParticles |
                        ( m_isLegacy ? ( InstanceFrames | InstanceGroup ) : ( InstanceCollection | InstanceFramesModern ) );
    return transflag & ~known;
}

/*-------------------------------------------------------------------------*/

const char*
CBlendInstanceFlags::GetGenerationName( void ) const
{GUCEF_TRACE;

    return m_isLegacy ? "up to 2.7x" : "2.8 and later";
}

/*-------------------------------------------------------------------------*/

bool
CBlendInstanceFlags::IsLegacy( void ) const
{GUCEF_TRACE;

    return m_isLegacy;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

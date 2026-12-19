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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDINSTANCEFLAGS_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDINSTANCEFLAGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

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
//      CLASSES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The meaning of the bits of Object.transflag that choose how an object instances other objects, for the generation of
 *  Blender that wrote the file. The numbers are NOT verified by any file at hand (the 1826 local files hold no instancing
 *  object; only OB_NEG_SCALE = 1 << 2 is confirmed, by 122 of 122 objects with a mirrored matrix in files up to 2.7x). They are taken
 *  from the DNA headers of Blender: files up to 2.7x use frames 1 << 8, vertices 1 << 9, rotation 1 << 10, no speciality 1 << 11,
 *  group 1 << 12, faces 1 << 13, faces scale 1 << 14, particles 1 << 15; files from 2.80 use collection 1 << 8 in place of the
 *  group, the others as before. Every bit outside of the table is reported by the scene builder, so a wrong table gives
 *  report lines and not silent misbehaviour.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendInstanceFlags
{
    public:

    enum EKind
    {
        KIND_NONE = 0,
        KIND_VERTICES,
        KIND_FACES,
        KIND_COLLECTION,
        KIND_FRAMES,
        KIND_PARTICLES
    };

    /** 'fileVersion' is the version of the file as BHEAD numbers it (279 for 2.79, 402 for 4.2) */
    explicit CBlendInstanceFlags( UInt32 fileVersion );

    /** The way the object instances: the first of vertices, faces, collection, frames that its transflag sets */
    EKind GetKind( Int64 transflag ) const;

    /** Whether the instances are turned to the vertex normal (vertices) */
    bool IsRotationUsed( Int64 transflag ) const;

    /** Whether the instances are scaled to the size of the face (faces) */
    bool IsFaceScaleUsed( Int64 transflag ) const;

    /** Whether the object also instances through its particle systems */
    bool IsParticleInstancing( Int64 transflag ) const;

    /** The bits of the transflag that this table does not know: they are reported */
    Int64 GetUnknownBits( Int64 transflag ) const;

    /** "up to 2.7x" or "2.8 and later" */
    const char* GetGenerationName( void ) const;

    bool IsLegacy( void ) const;

    private:

    bool m_isLegacy;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDINSTANCEFLAGS_H ? */

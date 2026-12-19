/*
 *  pluginglueOGRE: The description of a baked impostor atlas (".gupimpostor.<codec>")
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CIMPOSTORDEFINITION_H
#define GUCEF_PLUGINGLUE_OGRE_CIMPOSTORDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CIMPOSTORMATH_H
#include "pluginglueOGRE_CImpostorMath.h"
#define GUCEF_PLUGINGLUE_OGRE_CIMPOSTORMATH_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CIMPOSTORMATH_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The document "<name>.gupimpostor.<codec>" (the codec is the last extension) next to a baked impostor atlas, format
 *  "gupimpostor" version 1:
 *      format "gupimpostor", version 1, name,
 *      mapping "hemiOctahedral" | "octahedral", framesPerSide (>= 1), atlasSize (texels per side of both atlases, 0 = not
 *      stated), albedoAlpha (texture resource), normalDepth (texture resource, may be empty: unlit only),
 *      centre [ x, y, z ] and radius (> 0) in the units of the mesh, alphaCutoff (0..1, 0 = no discard)
 *  The frames, the atlas layout and the texel contents are those of CImpostorMath. Engine neutral: the material script
 *  "gucef_impostor definition <resource>" of the runtime reads it, the cooker writes it.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CImpostorDefinition
{
    public:

    static const char* const FormatName;
    static const UInt32 FormatVersion = 1;

    CImpostorDefinition( void );

    /** Writes the document; false when a value cannot be stored */
    bool Serialize( CORE::CDataNode& document ) const;

    /** Reads the document; false (and the reason) when it is no "gupimpostor" document of a known version */
    bool Deserialize( const CORE::CDataNode& document, CORE::CString& problem );

    /** Whether the values can be drawn; the problem when not */
    bool IsValid( CORE::CString& problem ) const;

    void SetName( const CORE::CString& name );
    const CORE::CString& GetName( void ) const;

    void SetMapping( CImpostorMath::TMapping mapping );
    CImpostorMath::TMapping GetMapping( void ) const;

    void SetFramesPerSide( UInt32 frames );
    UInt32 GetFramesPerSide( void ) const;

    void SetAtlasSize( UInt32 texels );
    UInt32 GetAtlasSize( void ) const;

    void SetAlbedoAlphaTexture( const CORE::CString& texture );
    const CORE::CString& GetAlbedoAlphaTexture( void ) const;

    void SetNormalDepthTexture( const CORE::CString& texture );
    const CORE::CString& GetNormalDepthTexture( void ) const;

    void SetCentre( const CImpostorMath::TVector3& centre );
    const CImpostorMath::TVector3& GetCentre( void ) const;

    void SetRadius( Float32 radius );
    Float32 GetRadius( void ) const;

    void SetAlphaCutoff( Float32 cutoff );
    Float32 GetAlphaCutoff( void ) const;

    private:

    CORE::CString m_name;
    CImpostorMath::TMapping m_mapping;
    UInt32 m_framesPerSide;
    UInt32 m_atlasSize;
    CORE::CString m_albedoAlpha;
    CORE::CString m_normalDepth;
    CImpostorMath::TVector3 m_centre;
    Float32 m_radius;
    Float32 m_alphaCutoff;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CIMPOSTORDEFINITION_H ? */

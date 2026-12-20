/*
 *  gucefSFX: The description of a baked impostor atlas (".gupimpostor.<codec>")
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

#ifndef GUCEF_SFX_CIMPOSTORDEFINITION_H
#define GUCEF_SFX_CIMPOSTORDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_SFX_CIMPOSTORMATH_H
#include "gucefSFX_CImpostorMath.h"
#define GUCEF_SFX_CIMPOSTORMATH_H
#endif /* GUCEF_SFX_CIMPOSTORMATH_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SFX {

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
 *      centre [ x, y, z ] and radius (> 0) in the units of the mesh, alphaCutoff (0..1, 0 = no discard),
 *      body (optional) { centre [ x, y, z ], halfSize [ x, y, z ], colour [ r, g, b ] }: the box that covers as much of the view as the
 *      mesh does, as the mean of all frames, with its mean linear base colour. It stands for the mesh where a picture that turns
 *      with the camera cannot, as in the voxels of indirect light
 *  The frames, the atlas layout and the texel contents are those of CImpostorMath. Engine neutral: the material script
 *  "gucef_impostor definition <resource>" of the runtime reads it, the cooker writes it.
 */
class GUCEF_SFX_PUBLIC_CPP CImpostorDefinition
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

    /** The box that stands for the mesh; a half size of 0 along an axis is a box that is flat there */
    void SetBody( const CImpostorMath::TVector3& centre, const CImpostorMath::TVector3& halfSize, const CImpostorMath::TVector3& linearColour );
    bool HasBody( void ) const;
    const CImpostorMath::TVector3& GetBodyCentre( void ) const;
    const CImpostorMath::TVector3& GetBodyHalfSize( void ) const;
    const CImpostorMath::TVector3& GetBodyColour( void ) const;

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
    bool m_hasBody;
    CImpostorMath::TVector3 m_bodyCentre;
    CImpostorMath::TVector3 m_bodyHalfSize;
    CImpostorMath::TVector3 m_bodyColour;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SFX_CIMPOSTORDEFINITION_H ? */

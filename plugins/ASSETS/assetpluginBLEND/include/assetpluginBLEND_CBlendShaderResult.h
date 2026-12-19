/*
 *  assetpluginBLEND: The surface that the shader nodes of a material describe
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSHADERRESULT_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSHADERRESULT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEVALUE_H
#include "assetpluginBLEND_CBlendNodeValue.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEVALUE_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEVALUE_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the shader nodes of a material say about its surface, as values per slot of a metallic-roughness material: the
 *  values are constants or textures (CBlendNodeValue), not yet textures of the scene. A slot that no shader set is
 *  empty. A value type.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendShaderResult
{
    public:

    enum ESlot
    {
        SLOT_BASECOLOR = 0,
        SLOT_ALPHA,
        SLOT_METALLIC,
        SLOT_ROUGHNESS,
        SLOT_NORMALMAP,                 /**< the colour that a Normal Map node reads */
        SLOT_NORMALSTRENGTH,
        SLOT_OCCLUSION,
        SLOT_EMISSIONCOLOR,
        SLOT_EMISSIONSTRENGTH,
        SLOT_IOR,
        SLOT_SPECULAR,
        SLOT_SPECULARTINT,
        SLOT_TRANSMISSION,
        SLOT_COAT,
        SLOT_COATROUGHNESS,
        SLOT_SHEEN,
        SLOT_SHEENROUGHNESS,
        SLOT_SHEENTINT,
        SLOT_ANISOTROPIC,
        SLOT_ANISOTROPICROTATION,
        SLOT_SUBSURFACE,
        SLOT_DISPLACEMENT,              /**< the height that a Displacement node reads */
        SLOT_DISPLACEMENTSCALE,
        SLOT_DISPLACEMENTMIDLEVEL,

        SLOT_COUNT
    };

    CBlendShaderResult( void );

    const CBlendNodeValue& GetSlot( ESlot slot ) const;
    void SetSlot( ESlot slot, const CBlendNodeValue& value );

    /** Whether a shader node gave the slot a value */
    bool HasSlot( ESlot slot ) const;

    /** The name of the shader node that the result comes from ("ShaderNodeBsdfPrincipled") */
    const CORE::CString& GetShaderName( void ) const;
    void SetShaderName( const CORE::CString& name );

    /** Whether the shader is only a transparent shader (it contributes no surface, only the see-through) */
    bool IsTransparentOnly( void ) const;
    void SetTransparentOnly( bool isTransparentOnly );

    /** The space of the normal map: 0 tangent, 1 object, 2 world, 3 Blender object, 4 Blender world */
    Int32 GetNormalSpace( void ) const;
    void SetNormalSpace( Int32 space );

    /** The name of the UV map that the normal map reads, empty for the first */
    const CORE::CString& GetNormalUvMap( void ) const;
    void SetNormalUvMap( const CORE::CString& name );

    /** The nodes (with the reason) that the shader tree has and that are not carried over; every one once */
    void AddUnsupported( const CORE::CString& description );
    const CORE::CString::StringVector& GetUnsupported( void ) const;

    /** The changes that were made to carry the shader over, every one once */
    void AddApproximation( const CORE::CString& description );
    const CORE::CString::StringVector& GetApproximations( void ) const;

    private:

    CBlendNodeValue m_slots[ SLOT_COUNT ];
    CORE::CString m_shaderName;
    bool m_isTransparentOnly;
    Int32 m_normalSpace;
    CORE::CString m_normalUvMap;
    CORE::CString::StringVector m_unsupported;
    CORE::CString::StringVector m_approximations;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSHADERRESULT_H ? */

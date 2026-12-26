/*
 *  assetpluginUNREAL: Maps the resolved parameters of a material to a metal-roughness material of the scene by a table of rules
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALSLOTPROBE_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALSLOTPROBE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H
#include "assetpluginUNREAL_CUnrealMaterialGraphEvaluator.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALSLOT_H
#include "assetpluginUNREAL_CUnrealMaterialSlot.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALSLOT_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALSLOT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Finds which texture an output of a material graph takes, and what the graph does to its texels, without reading a
 *  picture: the graph is evaluated (CUnrealMaterialGraphEvaluator, with the parameters and static switches of the
 *  instance) with textures of one value, and the texture whose value the output follows is the one of the output. The
 *  names of the parameters play no part, except to choose between textures that drive the output equally.
 *
 *  The response to a texture depends on the values of the others (a mask that blends two layers, an occlusion that
 *  darkens the colour), so it is taken with the others at 0, one half and 1, and the strongest one that stays within
 *  0 and 1 counts. A graph can cover the surface by its direction (snow, moss or dust on what faces up): when no texture
 *  drives the output on a surface that faces up, one that faces sideways is taken.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealMaterialSlotProbe
{
    public:

    /** More textures than this in an output are not told apart */
    static const UInt32 MaxTextures = 48;

    /** Keeps a reference to the material */
    explicit CUnrealMaterialSlotProbe( const CUnrealResolvedMaterial& material );

    /** Whether the graph gives the output */
    bool HasOutput( const CORE::CString& output ) const;

    /**
     *  @param output       "BaseColor", "EmissiveColor", "Roughness", "Metallic", "AmbientOcclusion", "Normal", "Opacity", "OpacityMask"
     *  @param preferred    the object paths whose parameter names tell the output: they win over a texture with the same response
     *  @return the slot, not known when the output is not connected or the graph cannot be evaluated
     */
    CUnrealMaterialSlot Probe( const CORE::CString& output, const CORE::CString::StringSet& preferred );

    /** What made evaluations fail, for the report; empty when nothing did */
    CORE::CString GetProblem( void ) const;

    private:

    /** Textures of one value each */
    class CFlatTextures : public CUnrealMaterialGraphEvaluator::CITextureSampler
    {
        public:

        Float32 others;                 /**< every channel of the textures but 'texture' */
        CORE::CString texture;
        Float32 texel[ 4 ];             /**< of 'texture' */

        CFlatTextures( void );
        virtual ~CFlatTextures() GUCEF_VIRTUAL_OVERRIDE;
        virtual bool Sample( const CORE::CString& objectPath, Float32 u, Float32 v, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE;
    };

    /** Probe() for the surface normal the evaluator has */
    CUnrealMaterialSlot ProbeSurface( const CORE::CString& output, const CORE::CString::StringSet& preferred );

    /** The output with 'texture' at the texel and the others at 'others'; false when it cannot be evaluated */
    bool Evaluate( const CORE::CString& output, const CORE::CString& texture, const Float32 texel[ 4 ], Float32 others, Float32 value[ 3 ] );

    CUnrealMaterialSlotProbe( const CUnrealMaterialSlotProbe& src );                /**< not implemented */
    CUnrealMaterialSlotProbe& operator=( const CUnrealMaterialSlotProbe& src );     /**< not implemented */

    private:

    CFlatTextures m_textures;
    CUnrealMaterialGraphEvaluator m_evaluator;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALSLOTPROBE_H ? */

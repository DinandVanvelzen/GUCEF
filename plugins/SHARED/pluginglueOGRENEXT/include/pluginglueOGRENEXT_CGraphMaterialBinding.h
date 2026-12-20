/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CGRAPHMATERIALBINDING_H
#define GUCEF_PLUGINGLUE_OGRENEXT_CGRAPHMATERIALBINDING_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreHlmsPbsPrerequisites.h>

#ifndef GUCEF_MATERIAL_CSUBSURFACEPROFILE_H
#include "gucefMATERIAL_CSubsurfaceProfile.h"
#define GUCEF_MATERIAL_CSUBSURFACEPROFILE_H
#endif /* GUCEF_MATERIAL_CSUBSURFACEPROFILE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CMATERIALGRAPHPIECEWRITER_H
#include "pluginglueOGRENEXT_CMaterialGraphPieceWriter.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_CMATERIALGRAPHPIECEWRITER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CMATERIALGRAPHPIECEWRITER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Draws a datablock with a material graph: it sets the text of the graph, the blending, the textures and their samplers, and has the parameters
 *  of the material in the parameter buffer of the HLMS. Changing a parameter changes values and makes no shader.
 *
 *  The binding takes these of the datablock: all textures except the reflection, the first user value, the fourth component of the third one, the workflow, the alpha test, the
 *  blend block, the transparency, the culling with two sided lighting, and the clear coat.
 *
 *  A cube that is not in the slot of the environment map (CMaterialGraphPieceWriter::IsCubeInCubeSlot()) is drawn from a copy with its faces as slices, the
 *  texture '<name>#faces'. The copy is made when the texture is set: a cube that is drawn anew has to be set again.
 *
 *  Destroy the binding before its datablock. The datablock draws with its own values then.
 *
 *  Not thread safe: it belongs to the thread that renders.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP CGraphMaterialBinding
{
    public:

    typedef GUCEF::map< CORE::CString, Ogre::TextureGpu* >  TTextureMap;    /**< by the name in the graph */

    CGraphMaterialBinding( COgreNextHlmsPbs& hlms, Ogre::HlmsPbsDatablock& datablock );

    ~CGraphMaterialBinding();

    /**
     *  Draws the datablock with the graph. The textures that are not in 'textures' are loaded by their default resource from 'resourceGroup'.
     *  False with the reason when the graph is not valid, has nodes that cannot be written, or names a texture or a subsurface profile that is not
     *  there; the datablock stays as it was then.
     */
    bool Create( const MATERIAL::CMaterialGraph& graph, const TTextureMap& textures, const CORE::CString& resourceGroup, CORE::CString& problem );

    /** Sets a parameter of the graph; a scalar for a vector is repeated. False when no output uses a parameter of that name */
    bool SetParameter( const CORE::CString& name, const Float32* values, UInt32 count );

    /** The value of a parameter of the graph. False when no output uses a parameter of that name */
    bool GetParameter( const CORE::CString& name, Float32 values[ 4 ], UInt32& width ) const;

    /** Sets an entry of a parameter collection. False when no output uses it */
    bool SetCollectionValue( const CORE::CString& collection, const CORE::CString& name, const Float32* values, UInt32 count );

    /** The value of an entry of a parameter collection. False when no output uses it */
    bool GetCollectionValue( const CORE::CString& collection, const CORE::CString& name, Float32 values[ 4 ], UInt32& width ) const;

    /** Sets the values of the subsurface profile in place of those of the resource that the graph names. False with the reason when the profile is
     *  not valid or the graph has another shading model than subsurfaceProfile */
    bool SetSubsurfaceProfile( const MATERIAL::CSubsurfaceProfile& profile, CORE::CString& problem );

    /** Sets a texture of the graph. False when no output uses a texture of that name */
    bool SetTexture( const CORE::CString& name, Ogre::TextureGpu* texture );

    /** The offset of the values of the material in the parameter buffer in float4 values, 0 when the graph has none. An object with other values
     *  than the material has a range of its own (COgreNextObjectData::SetParameterOffset()) of the size of GetValues(), with a copy of them in
     *  which the values of GetPlan() are changed */
    UInt32 GetParameterOffset( void ) const;

    /** What the material has in the parameter buffer: the values of GetPlan(), and behind them the sizes of textures and the subsurface profile */
    const GUCEF::vector< Float32 >& GetValues( void ) const;

    const MATERIAL::CMaterialGraphStagePlan& GetPlan( void ) const;

    /** What the graph has and the surface does not (CMaterialGraphPieceWriter::GetIgnoredOutputs()) */
    const CMaterialGraphPieceWriter::TNameVector& GetIgnoredOutputs( void ) const;

    /** The texture '<name>#faces' with the faces of a cube as slices, which the texture manager of the cube owns; a texture that is no cube is given back.
     *  Each call copies the texels */
    static Ogre::TextureGpu* GetFaces( Ogre::TextureGpu& cube );

    /** Gives the values back and leaves the datablock as it is: for a datablock that is gone already */
    void Abandon( void );

    private:

    void Release( void );
    void ApplySettings( void );
    void ApplyProfile( const MATERIAL::CSubsurfaceProfile& profile );
    void ApplyTexture( UInt32 index, Ogre::TextureGpu* texture );
    void SetValue( const MATERIAL::CMaterialGraphStagePlan::SValue& value, const Float32* values, UInt32 count );
    void WriteValues( void );
    Ogre::TextureGpu* LoadTexture( const MATERIAL::CMaterialGraphStagePlan::STexture& texture, const CORE::CString& resourceGroup ) const;

    CGraphMaterialBinding( const CGraphMaterialBinding& src );              /**< not implemented */
    CGraphMaterialBinding& operator=( const CGraphMaterialBinding& src );   /**< not implemented */

    private:

    COgreNextHlmsPbs& m_hlms;
    Ogre::HlmsPbsDatablock& m_datablock;
    MATERIAL::CMaterialGraphStagePlan m_plan;
    CMaterialGraphPieceWriter m_writer;
    GUCEF::vector< Float32 > m_values;
    UInt32 m_offset;                /**< the range in the parameter buffer in float4 values, 0 for none */
    UInt32 m_size;
    bool m_isCreated;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CGRAPHMATERIALBINDING_H ? */

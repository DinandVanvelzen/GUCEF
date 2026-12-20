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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreHlmsPbs.h>
#include <OgreHlmsPbsDatablock.h>

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHPASSDATA_H
#include "pluginglueOGRENEXT_COgreNextGraphPassData.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHPASSDATA_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHPASSDATA_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSLISTENER_H
#include "pluginglueOGRENEXT_COgreNextHlmsListener.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSLISTENER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSLISTENER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H
#include "pluginglueOGRENEXT_COgreNextMaterialExtension.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSUBSURFACEKERNELS_H
#include "pluginglueOGRENEXT_COgreNextSubsurfaceKernels.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSUBSURFACEKERNELS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSUBSURFACEKERNELS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATABUFFER_H
#include "pluginglueOGRENEXT_COgreNextObjectDataBuffer.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATABUFFER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATABUFFER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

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

class COgreNextGraphMaterials;
class COgreNextDecals;
class COgreNextLightProfiles;

/**
 *  The PBS of OgreNext with what GUCEF adds to it. Its type is HLMS_PBS, so datablocks, material files and scenes are those of
 *  the stock HLMS. A datablock that uses nothing of GUCEF gives the shaders of the stock HLMS.
 *
 *  The additions are pieces of the library folder "Hlms/Gucef/Any" in the data files of this module, which goes behind the
 *  libraries of the stock HLMS and replaces pieces of them, each only when a property with the prefix "gucef_" is set.
 *
 *  Occlusion map: the red channel of a texture tells how much of the light from around reaches the surface. It
 *  lowers the light of the environment: the ambient light and the diffuse light of probes, voxel cone tracing and irradiance, and,
 *  by the view angle and the roughness, their reflections. The light of light sources and the emission stay as they are. The
 *  PBS has no slot for it. The map is in the slot of the fourth detail map, with a weight of 0, a scale of
 *  0, 0 and the strength (0 to 1) as the offset in x:
 *
 *      "detail_diffuse3" : { "offset" : [ 1, 0 ], "sampler" : "...", "scale" : [ 0, 0 ], "texture" : "...", "uv" : 0, "value" : 0 }
 *
 *  A detail map with a scale of 0 shows one texel everywhere, so no material uses that for a detail map. The stock HLMS adds nothing for a
 *  detail map of weight 0: an application with that HLMS draws the material without its occlusion. A datablock with an occlusion map
 *  has three detail maps left.
 *
 *  Material extension: properties and pieces that GUCEF adds to a datablock (COgreNextMaterialExtension). The pieces of the library
 *  that insert them have the property "gucef_extension", so that they are not in the shaders of other datablocks.
 *
 *  Object data: a record per object (COgreNextObjectDataBuffer) for the shaders of the datablocks whose extension uses it. Its index is
 *  in the third component of the values that the HLMS writes for each draw, which the stock HLMS leaves unwritten in a build
 *  without light masks per object (OGRE_NO_FINE_LIGHT_MASK_GRANULARITY). Automatic instancing stays as it is. The slot 1 of the read
 *  only buffers is that of the object data and the slot 2 that of the parameters, in all shaders of this HLMS; the stock
 *  buffers and textures follow behind them.
 *
 *  Material graphs: the first user value of a datablock with parameters (SetUserValue( 0, ... )) has their offset in the parameter
 *  buffer. CGraphMaterialBinding makes a datablock from a graph; GetGraphMaterials() has those of material files, which name a graph in the
 *  member "gucef".
 *
 *  Textures in the vertex shader: a datablock with SetHasVertexTextures() has its textures and samplers in the vertex shader as well, and in shadow maps
 *  also without an alpha test. It takes the fourth component of the third user value.
 *
 *  Pass features: what adds something to a whole pass is in the list of GetListener(). setListener() of the base class takes them all out.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextHlmsPbs : public Ogre::HlmsPbs
{
    public:

    /** The detail map whose slot an occlusion map has: "detail_diffuse3" */
    static const Ogre::uint8 OcclusionDetailMap = 3;

    /** The folder with the pieces of GUCEF below the data files of the module pluginglueOGRENEXT */
    static const char* const LibraryFolder;

    COgreNextHlmsPbs( Ogre::Archive* dataFolder, Ogre::ArchiveVec* libraryFolders );

    virtual ~COgreNextHlmsPbs();

    /** The PBS of GUCEF that a HLMS manager has, NULL when it has none or the stock one */
    static COgreNextHlmsPbs* Get( Ogre::HlmsManager* hlmsManager );

    /** Whether occlusion maps are drawn (default true). To be set before the shaders are made: it does not change those that there are */
    void SetOcclusionEnabled( bool isEnabled );

    bool IsOcclusionEnabled( void ) const;

    /** Makes the texture in the slot of the fourth detail map the occlusion map of the datablock; 'strength' from 0 (none) to 1 */
    static void SetOcclusionStrength( Ogre::HlmsPbsDatablock& datablock, Ogre::Real strength );

    static bool HasOcclusionMap( const Ogre::HlmsPbsDatablock& datablock );

    /** Tells that the vertex shader of a datablock samples its textures; its extension needs the property "gucef_graph_vs_textures" as well */
    static void SetHasVertexTextures( Ogre::HlmsPbsDatablock& datablock, bool hasVertexTextures );

    static bool HasVertexTextures( const Ogre::HlmsPbsDatablock& datablock );

    /** Sets what GUCEF adds to the shaders of a datablock, a copy of 'extension'; an empty one takes it away. The objects that are drawn
     *  with the datablock get their new shaders. A clone of the datablock has no extension until it is given one */
    void SetMaterialExtension( const Ogre::HlmsDatablock& datablock, const COgreNextMaterialExtension& extension );

    /** NULL when the datablock has none */
    const COgreNextMaterialExtension* GetMaterialExtension( const Ogre::HlmsDatablock& datablock ) const;

    typedef GUCEF::vector< Ogre::IdString > TDatablockNameVector;

    /** The names of the datablocks whose extension has a property with a value in the colour passes */
    void GetDatablocksWithProperty( const CORE::CString& property, Int32 value, TDatablockNameVector& names ) const;

    /** The datablock 'name' when it is there and has an extension, else NULL */
    const Ogre::HlmsDatablock* GetDatablockWithExtension( Ogre::IdString name ) const;

    /** Another number after each change of the extensions */
    UInt32 GetExtensionChangeCount( void ) const;

    /** The kernels of the subsurface profiles of the materials */
    COgreNextSubsurfaceKernels& GetSubsurfaceKernels( void );
    const COgreNextSubsurfaceKernels& GetSubsurfaceKernels( void ) const;

    /** The profiles and mask channels of the spot and point lights */
    COgreNextLightProfiles& GetLightProfiles( void );

    /** The settings of decals */
    COgreNextDecals& GetDecals( void );

    /** The records of the objects. Changes are sent to the render system before the next pass */
    COgreNextObjectDataBuffer& GetObjectData( void );

    /** The parameters of the materials, for all of them in one buffer */
    COgreNextVectorBuffer& GetParameterBuffer( void );

    /** What the material graphs read of a pass: time, sun and exposure are set here */
    COgreNextGraphPassData& GetGraphPassData( void );

    /** The datablocks that have a graph from a resource group or a material file */
    COgreNextGraphMaterials& GetGraphMaterials( void );

    /** The list of the pass features. That of the material graphs is always in it */
    COgreNextHlmsListener& GetListener( void );

    virtual void _changeRenderSystem( Ogre::RenderSystem* newRs ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void analyzeBarriers( Ogre::BarrierSolver& barrierSolver, Ogre::ResourceTransitionArray& resourceTransitions, Ogre::Camera* renderingCamera, const bool bCasterPass ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Ogre::HlmsCache preparePassHash( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager* sceneManager ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Ogre::uint32 fillBuffersForV1( const Ogre::HlmsCache* cache, const Ogre::QueuedRenderable& queuedRenderable, bool casterPass, Ogre::uint32 lastCacheHash, Ogre::CommandBuffer* commandBuffer ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Ogre::uint32 fillBuffersForV2( const Ogre::HlmsCache* cache, const Ogre::QueuedRenderable& queuedRenderable, bool casterPass, Ogre::uint32 lastCacheHash, Ogre::CommandBuffer* commandBuffer ) GUCEF_VIRTUAL_OVERRIDE;

    /** Reads the member "gucef" of a material file as well (COgreNextGraphMaterials) */
    virtual void _loadJson( const rapidjson::Value& jsonValue, const Ogre::HlmsJson::NamedBlocks& blocks, Ogre::HlmsDatablock* datablock, const Ogre::String& resourceGroup, Ogre::HlmsJsonListener* listener,
                            const Ogre::String& additionalTextureExtension ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void _saveJson( const Ogre::HlmsDatablock* datablock, Ogre::String& outString, Ogre::HlmsJsonListener* listener, const Ogre::String& additionalTextureExtension ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Sends the changes of the object data and of the parameters to the render system. Not between the start and the end of a
     *  render pass; the scene passes of the compositor do it before they start */
    void UploadChanges( void );

    protected:

    virtual void setupRootLayout( Ogre::RootLayout& rootLayout ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool bindsTexturesInCaster( const Ogre::HlmsPbsDatablock* datablock ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void notifyPropertiesMergedPreGenerationStep( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Ogre::HlmsDatablock* createDatablockImpl( Ogre::IdString datablockName, const Ogre::HlmsMacroblock* macroblock, const Ogre::HlmsBlendblock* blendblock, const Ogre::HlmsParamVec& paramVec ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void calculateHashForPreCreate( Ogre::Renderable* renderable, Ogre::PiecesMap* inOutPieces ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void calculateHashForPreCaster( Ogre::Renderable* renderable, Ogre::PiecesMap* inOutPieces, const Ogre::PiecesMap* normalPassPieces ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::map< const Ogre::HlmsDatablock*, COgreNextMaterialExtension >   TExtensionMap;
    typedef GUCEF::vector< std::pair< Ogre::IdString, Ogre::int32 > >               TPropertyVector;

    static const Ogre::uint8 VertexTextureUserValue = 2;

    /** Sets the properties of the occlusion map for the colour passes */
    void ApplyOcclusion( const Ogre::HlmsPbsDatablock& datablock, Ogre::PiecesMap* inOutPieces );

    /** Sets the properties of the stock HLMS that a material graph needs in the colour passes */
    void ApplyGraph( const Ogre::HlmsPbsDatablock& datablock );

    /** Whether the colour of the vertices multiplies the base colour: the mesh has it, and no graph of the material reads it or makes the surface */
    bool IsVertexColourApplied( Ogre::int32 hasColour ) const;

    /** Sets the properties that let the colour of the vertices multiply the base colour and the opacity, in a colour pass */
    void ApplyVertexColour( const Ogre::HlmsPbsDatablock& datablock );

    /** Gives a graph that reads the bounds of its object those of the mesh as a piece of the shader stages */
    void ApplyBounds( const Ogre::Renderable& renderable, Ogre::PiecesMap* inOutPieces );

    /** The properties of the slots of the textures, which the base class takes out for shadow maps */
    void GetTextureProperties( TPropertyVector& properties ) const;

    /** Binds the textures of a datablock with SetHasVertexTextures() for the vertex shader where the base class does not */
    void BindVertexTextures( const Ogre::QueuedRenderable& queuedRenderable, Ogre::CommandBuffer* commandBuffer );

    /** Binds the buffers of GUCEF when the draw before was not one of this HLMS */
    void BindBuffers( Ogre::uint32 lastCacheHash, Ogre::CommandBuffer* commandBuffer );

    /** Writes the index of the object record into the values of the draw that the base class has written, and in shadow maps, which
     *  are drawn without the buffer of the materials, the offset of the parameters of the material */
    void WriteObjectIndex( const Ogre::QueuedRenderable& queuedRenderable, bool casterPass );

    /** Takes the occlusion map out of the detail maps that the stock HLMS has set the properties for */
    void RemoveOcclusionFromDetailMaps( const Ogre::HlmsPbsDatablock& datablock, Ogre::PiecesMap* inOutPieces );

    COgreNextHlmsPbs( const COgreNextHlmsPbs& src );              /**< not implemented */
    COgreNextHlmsPbs& operator=( const COgreNextHlmsPbs& src );   /**< not implemented */

    private:

    bool m_occlusionEnabled;
    COgreNextHlmsListener m_listener;
    COgreNextGraphPassData m_graphPassData;
    COgreNextObjectDataBuffer m_objectData;
    COgreNextVectorBuffer m_parameterBuffer;
    TExtensionMap m_extensions;
    UInt32 m_extensionChangeCount;
    COgreNextSubsurfaceKernels m_subsurfaceKernels;
    COgreNextLightProfiles* m_lightProfiles;
    COgreNextDecals* m_decals;
    COgreNextGraphMaterials* m_graphMaterials;      /**< never NULL, a pointer because its bindings need this class */
    bool m_bindsPerStage;                           /**< the render system binds the textures of a datablock for the pixel shader only */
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

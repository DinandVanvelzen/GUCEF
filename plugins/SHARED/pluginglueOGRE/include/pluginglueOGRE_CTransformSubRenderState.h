/*
 *  pluginglueOGRE: the run time shader system sub render state that transforms the vertices: instancing, per instance
 *  visible range and level of detail, dithered level of detail crossfade, hardware skinning and the vertex stage of
 *  material graphs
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#define GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreShaderSubRenderState.h"
#include "OgreShaderParameter.h"

#ifndef GUCEF_MATERIAL_CMATERIALGRAPH_H
#include "gucefMATERIAL_CMaterialGraph.h"
#define GUCEF_MATERIAL_CMATERIALGRAPH_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPH_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHUNIFORMS_H
#include "pluginglueOGRE_CMaterialGraphUniforms.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHUNIFORMS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHUNIFORMS_H ? */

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
 *  The sub render state "GUCEF_Transform" of the run time shader system. Its execution order is FFP_TRANSFORM, so in a render
 *  state it takes the place of Ogre's FFP_Transform. The shader libraries are "GucefCommon.glsl" and "GucefInstancing.glsl"
 *  in the data of the module.
 *
 *  Not instanced: the vertex goes to the world with the world matrix and from there to the screen with the view projection
 *  matrix; the other states see the vertex in the space of the mesh as with FFP_Transform.
 *
 *  Instanced ('instanced' N above 0): texture coordinates N, N + 1 and N + 2 of every instance hold the rows of its 3x4 world
 *  matrix (CInstancedCellRenderable writes them); the world matrix of the renderable is the identity. The vertex position
 *  (and, when the pass is lit, the normal) is put in the world in place, as FFP_Transform does, so the states after it work
 *  with the identity world matrix. Per instance it then:
 *  - culls by distance: from the instance translation to the level of detail camera ('visible from' and 'visible to' of the
 *    custom parameter RangeParameterIndex of the renderable, x and y, 0: no limit);
 *  - keeps the instance to the region of a level of detail (custom parameter LodParameterIndex: upper value, lower value,
 *    dither band, factor; see GucefInstancing.glsl, GUCEF_InstanceCull; factor 0 leaves the level to the renderable);
 *  - makes the local values "gucefInstanceFade" (1 at 'visible from' to 0 at 'visible to') and "gucefInstanceRandom" (a
 *    stable number in [0, 1) per instance) of the vertex program, for the shader graphs of the world position offset.
 *  An instance that is culled gets all its vertices on one point. Shadow caster passes with the state cull and place the
 *  instances in the same way: the distance is that to the level of detail camera, the camera of the scene.
 *  'lod_dither' adds the dithered crossfade of the level of detail band to the fragment program (interleaved gradient noise).
 *  'sway' bends every instance in the wind (custom parameters SwayShapeParameterIndex and SwayWindParameterIndex of the
 *  renderable, GUCEF_InstanceSway in GucefInstancing.glsl), in shadow caster passes too.
 *  'instance_data' M reads a fourth float4 per instance: x replaces the random value when it is 0 or more, yzw multiply
 *  the output colour.
 *
 *  'graph' names a material graph resource ("<name>.gupmatgraph.<codec>", CMaterialGraphLibrary of COgreGlobal): the state
 *  runs its vertex stage (CMaterialGraphCompiler) in this order:
 *  1. positionOS: the graph output replaces the position in the space of the mesh;
 *  2. hardware skinning (see below);
 *  3. the vertex to the world (the instance matrix or the world matrix);
 *  4. per instance culling, fade and random number (instanced);
 *  5. worldPositionOffset: added to the world position, times 0 when the pivot (the translation of the instance or of
 *     the world matrix) is further than 'wind_disable' metres from the level of detail camera (0: no limit); the local
 *     "gucefWorldPosition" of the vertex program holds the result for later states;
 *  6. view projection. Not instanced, the moved position also goes back to the space of the mesh (inverse world matrix),
 *     so the lighting of later states sees the moved vertex, as Ogre's hardware skinning does.
 *  The graph parameters take their defaults or the values of 'graph_param' ("<name>=<v0> [v1 v2 v3]", once per
 *  parameter); the collection entries take the values of CMaterialParameterCollectionRegistry (the default of the entry
 *  while it has none); the time is the clock of the registry. The bounds of the mesh come from the custom parameters
 *  BoundsParameterIndex and SizeParameterIndex of the renderable when it has them, else from the mesh of a sub entity.
 *  A graph that cannot be loaded or compiled is logged and the vertex is transformed without it.
 *
 *  Hardware skinning: Ogre's HardwareSkinning has the execution order of this state, so a render state keeps only one of
 *  them. When the pass (its custom render state in the shader generator) or the scheme has a HardwareSkinning state, this
 *  state takes it over: it makes a copy, which reads the skinning settings of the material as Ogre's state does
 *  (HardwareSkinningFactory::prepareEntityForSkinning or the hardware_skinning script property), and adds its program code
 *  (Ogre's linear or dual quaternion skinning into the position and normal in the space of the mesh) before its own. In a
 *  pass script, hardware_skinning has to come before gucef_transform: of two states of one order the later one stays.
 *  Skinning of GUCEF_Skinning (CGucefSkinningSubRenderState) also combines with instancing: the skinning runs in the space of
 *  the mesh before this state puts the vertex in the world, and reads the palette base of every instance from the first
 *  instance attribute (texture coordinate 'instanced' + 3, CInstancedCellRenderable::SetPaletteBases()). Ogre's own
 *  HardwareSkinning is not drawn instanced.
 *
 *  Material script: rtshader_system { gucef_transform [instanced <texcoord>] [instance_data <texcoord>] [graph <resource>]
 *  [graph_param "<name>=<values>"] [wind_disable <metres>] [lod_dither <true|false>] [sway <true|false>] } (CTransformSubRenderStateFactory).
 *
 *  Instancing needs mat3x4 in the shader language: GLSL ES 1.0 has none, the state is not used there when instanced.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CTransformSubRenderState : public Ogre::RTShader::SubRenderState
{
    public:

    /** The custom parameter of a renderable with the visible range: x from, y to (metres from the camera, 0: no limit) */
    static const UInt32 RangeParameterIndex = 380;

    /** The custom parameter of a renderable with the level of detail region: x upper value, y lower value, z dither band, w factor */
    static const UInt32 LodParameterIndex = 381;

    /** The custom parameter of a renderable with the bounds of its mesh: xyz the centre (mesh space), w the radius */
    static const UInt32 BoundsParameterIndex = 382;

    /** The custom parameter of a renderable with the size of the bounds of its mesh (xyz, mesh space) */
    static const UInt32 SizeParameterIndex = 383;

    /** The custom parameters of a renderable that hold the groups 0 to 3 of the input dynamicParameter of a graph: this index + the group */
    static const UInt32 DynamicParameterIndex = 384;

    /** The custom parameter of a renderable with what bends in the wind: x the height of the foot of the mesh, y the height above it (mesh space), z the way of the top as a part of its height in a wind of strength 1, w 1 for an impostor */
    static const UInt32 SwayShapeParameterIndex = 388;

    /** The custom parameter of a renderable with the wind: xy the level direction (x and z of the world), z the strength, w the time times the speed */
    static const UInt32 SwayWindParameterIndex = 389;

    typedef CMaterialGraphUniforms::TFloatVector TFloatVector;
    typedef CMaterialGraphUniforms::TGraphParameterMap TGraphParameterMap;

    /** The type name of the state and of its factory: "GUCEF_Transform" */
    static const Ogre::String& GetTypeName( void );

    /** The name of the local vertex program value with the fade of the visible range: "gucefInstanceFade" */
    static const Ogre::String& GetInstanceFadeName( void );

    /** The name of the local vertex program value with the random number of the instance: "gucefInstanceRandom" */
    static const Ogre::String& GetInstanceRandomName( void );

    /** The name of the local vertex program value with the world position after the graph: "gucefWorldPosition" */
    static const Ogre::String& GetWorldPositionName( void );

    /**
     *  The names of the local vertex program matrices of a graph material for the states after this one: the object to
     *  world matrix of the graph ("gucefObjectToWorld") and the matrix that takes the normal input of the vertex program
     *  to the world ("gucefNormalToWorld")
     */
    static const Ogre::String& GetObjectToWorldName( void );
    static const Ogre::String& GetNormalToWorldName( void );

    CTransformSubRenderState( void );

    virtual ~CTransformSubRenderState();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual int getExecutionOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void copyFrom( const Ogre::RTShader::SubRenderState& rhs ) GUCEF_VIRTUAL_OVERRIDE;

    /** Names and values: instanced <texcoord, 0: not>, instance_data <texcoord, 0: none>, graph <resource>, graph_param "<name>=<v0> [v1 v2 v3]", wind_disable <metres>, lod_dither true|false, sway true|false */
    virtual bool setParameter( const Ogre::String& name, const Ogre::String& value ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void updateGpuProgramsParams( Ogre::Renderable* rend, const Ogre::Pass* pass, const Ogre::AutoParamDataSource* source, const Ogre::LightList* lightList ) GUCEF_VIRTUAL_OVERRIDE;

    void SetInstanceTexCoord( UInt32 texCoord );
    UInt32 GetInstanceTexCoord( void ) const;
    bool IsInstanced( void ) const;

    void SetInstanceDataTexCoord( UInt32 texCoord );
    UInt32 GetInstanceDataTexCoord( void ) const;

    void SetGraph( const Ogre::String& graph );
    const Ogre::String& GetGraph( void ) const;

    /** Sets the value of a parameter of the graph (1 to 4 floats); no values removes it, so the default of the graph applies */
    void SetGraphParameter( const Ogre::String& name, const TFloatVector& values );
    const TGraphParameterMap& GetGraphParameters( void ) const;

    /** Whether the last program this state made runs a graph, and whether it took over hardware skinning */
    bool IsGraphApplied( void ) const;
    bool IsSkinningTakenOver( void ) const;

    void SetWindDisableDistance( Float32 metres );
    Float32 GetWindDisableDistance( void ) const;

    void SetLodDither( bool isDithered );
    bool IsLodDithered( void ) const;

    /** Whether an instance bends in the wind */
    void SetSway( bool isSwaying );
    bool IsSwaying( void ) const;

    private:

    bool CreateInstancedTransform( Ogre::RTShader::ProgramSet& programSet );
    bool CreatePlainTransform( Ogre::RTShader::ProgramSet& programSet );
    bool CreatePointSize( Ogre::RTShader::ProgramSet& programSet );
    bool CompileGraphOutput( Ogre::RTShader::ProgramSet& programSet, Int32 output, int stage, const Ogre::RTShader::ParameterPtr& worldPosition,
                             const Ogre::RTShader::ParameterPtr& objectToWorld, const Ogre::RTShader::ParameterPtr& normalMatrix,
                             const Ogre::RTShader::ParameterPtr& random, const Ogre::RTShader::ParameterPtr& fade, Ogre::RTShader::ParameterPtr out );
    void DestroySkinning( void );
    const Ogre::RTShader::SubRenderState* FindSkinningTemplate( Ogre::Pass* srcPass, Ogre::Pass* dstPass ) const;

    UInt32 m_instanceTexCoord;
    UInt32 m_instanceDataTexCoord;
    Ogre::String m_graph;
    TGraphParameterMap m_graphParameters;
    const MATERIAL::CMaterialGraph* m_graphObject;
    GUCEF::map< CORE::CString, UInt32 > m_textureUnits;
    Ogre::RTShader::SubRenderState* m_skinning;
    CMaterialGraphUniforms m_graphUniforms;
    Ogre::RTShader::UniformParameterPtr m_objectToWorldUniform;
    bool m_isGraphApplied;
    Float32 m_windDisableDistance;
    bool m_isLodDithered;
    bool m_isSwaying;
    bool m_isLit;
    bool m_setsPointSize;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H ? */

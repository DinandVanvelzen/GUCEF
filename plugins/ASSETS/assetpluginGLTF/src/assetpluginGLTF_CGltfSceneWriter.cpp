/*
 *  assetpluginGLTF: builds the glTF text and binary buffer of a scene of the converter model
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
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef GUCEF_ASSETPLUGIN_GLTF_CGLTFURI_H
#include "assetpluginGLTF_CGltfUri.h"
#define GUCEF_ASSETPLUGIN_GLTF_CGLTFURI_H
#endif /* GUCEF_ASSETPLUGIN_GLTF_CGLTFURI_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMORPHWEIGHTBINDER_H
#include "AssetConverterLib_CAssetMorphWeightBinder.h"
#define ASSETCONVERTERLIB_CASSETMORPHWEIGHTBINDER_H
#endif /* ASSETCONVERTERLIB_CASSETMORPHWEIGHTBINDER_H ? */

#include "assetpluginGLTF_CGltfSceneWriter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace GLTF {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "gltf";

static const char* const ExtLights = "KHR_lights_punctual";
static const char* const ExtTextureTransform = "KHR_texture_transform";
static const char* const ExtEmissiveStrength = "KHR_materials_emissive_strength";
static const char* const ExtUnlit = "KHR_materials_unlit";
static const char* const ExtLod = "MSFT_lod";
static const char* const ExtPhysicsShape = "OMI_physics_shape";
static const char* const ExtPhysicsBody = "OMI_physics_body";
static const char* const ExtPhysicsRigidBodies = "KHR_physics_rigid_bodies";
static const char* const ExtTangentFrame = "GUCEF_materials_tangent_frame";
static const char* const ExtMasks = "GUCEF_materials_masks";
static const char* const ExtInstanceBatch = "GUCEF_instance_batch";
static const char* const ExtDecal = "GUCEF_decal";
static const char* const ExtCloth = "GUCEF_cloth";
static const char* const ExtGroom = "GUCEF_groom";
static const char* const ExtRigLogic = "GUCEF_rig_logic";
static const char* const ExtBakedLighting = "GUCEF_baked_lighting";

typedef CGltfBufferBuilder TBuilder;

/** The element type that groups 'components' values of a stream: a stream that does not divide into elements is written as scalars */
TBuilder::EElementType
GetElementType( size_t valueCount, UInt32 components )
{
    if ( components >= 2 && components <= 4 && 0 == valueCount % components )
        return (TBuilder::EElementType) ( components - 1 );
    return TBuilder::ELEMENT_SCALAR;
}

/** Adds the stream as an accessor of the buffer and records its index as the attribute 'name' of 'owner'; an empty stream is not written */
void
AddFloatStream( TBuilder& binary, CORE::CDataNode& owner, const char* name, const GUCEF::vector< Float32 >& values, UInt32 components )
{
    if ( values.empty() )
        return;
    const TBuilder::EElementType type = GetElementType( values.size(), components );
    const UInt32 count = (UInt32) ( TBuilder::ELEMENT_SCALAR == type ? values.size() : values.size() / components );
    owner.SetAttribute( name, binary.AddFloats( &values[ 0 ], count, type, TBuilder::TARGET_NONE, false ) );
}

/** As AddFloatStream() for unsigned integers of the component type that the vector type has */
template< typename T >
void
AddIntegerStream( TBuilder& binary, CORE::CDataNode& owner, const char* name, const GUCEF::vector< T >& values, UInt32 components )
{
    if ( values.empty() )
        return;
    const TBuilder::EComponentType componentType = 1 == sizeof( T ) ? TBuilder::COMPONENT_UBYTE : ( 2 == sizeof( T ) ? TBuilder::COMPONENT_USHORT : TBuilder::COMPONENT_UINT );
    const TBuilder::EElementType type = GetElementType( values.size(), components );
    const UInt32 count = (UInt32) ( TBuilder::ELEMENT_SCALAR == type ? values.size() : values.size() / components );
    owner.SetAttribute( name, binary.AddAccessor( &values[ 0 ], count, componentType, type, TBuilder::TARGET_NONE, GUCEF_NULL, GUCEF_NULL ) );
}

/** The conditional table of a rig logic: the six streams */
void
AddConditionalTable( TBuilder& binary, CORE::CDataNode& owner, const char* name, const ASSETCONVERTER::CAssetRigLogic::SConditionalTable& table )
{
    CORE::CDataNode* node = owner.AddChild( name, GUCEF_DATATYPE_OBJECT );
    AddIntegerStream( binary, *node, "inputs", table.inputs, 1 );
    AddIntegerStream( binary, *node, "outputs", table.outputs, 1 );
    AddFloatStream( binary, *node, "from", table.from, 1 );
    AddFloatStream( binary, *node, "to", table.to, 1 );
    AddFloatStream( binary, *node, "slope", table.slope, 1 );
    AddFloatStream( binary, *node, "cut", table.cut, 1 );
}

bool
IsIdentity( const MATH::TFloat32Transform3D& transform )
{
    return 0.0f == transform.position.x && 0.0f == transform.position.y && 0.0f == transform.position.z &&
           0.0f == transform.rotation.x && 0.0f == transform.rotation.y && 0.0f == transform.rotation.z && 1.0f == transform.rotation.w &&
           1.0f == transform.scale.x && 1.0f == transform.scale.y && 1.0f == transform.scale.z;
}

UInt32
GetWrapNumber( IMAGE::TWrapMode mode )
{
    switch ( mode )
    {
        case IMAGE::WRAPMODE_CLAMP : return 33071;
        case IMAGE::WRAPMODE_MIRROR : return 33648;
        default : return 10497;
    }
}

bool
IsOne( const Float32* values, UInt32 count )
{
    for ( UInt32 i=0; i<count; ++i )
        if ( 1.0f != values[ i ] )
            return false;
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGltfSceneWriter::CGltfSceneWriter( const ASSETCONVERTER::CAssetScene& scene  ,
                                    const CORE::CString& folder               ,
                                    const CORE::CString& binaryUri            ,
                                    ASSETCONVERTER::CConversionReport& report )
    : m_scene( scene )
    , m_folder( folder )
    , m_binaryUri( binaryUri )
    , m_report( report )
    , m_writer()
    , m_binary()
    , m_extensionsUsed()
    , m_imageUris()
    , m_lowerLodNodes()
    , m_lodGroupOfFirstLevel()
    , m_firstColliderNode()
    , m_colliders()
    , m_samplerWraps()
    , m_carriage( "carriage", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGltfSceneWriter::~CGltfSceneWriter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CGltfSceneWriter::GetVersion( void )
{GUCEF_TRACE;

    // 2: the masks of the vertices as the attribute _MASK_0
    // 3: the hidden face sets (extras of the scene "gucefHiddenFaceSets", of the primitives "gucefHiddenBy")
    // 4: the arrays of cloths, grooms and rig logics (extensions GUCEF_cloth, GUCEF_groom, GUCEF_rig_logic) and of baked lighting
    //    (extension GUCEF_baked_lighting, the extras "gucefLightmapBinding" of nodes and the lightmap facts of meshes)
    // 5: vertex colours that are not for the base colour as the attribute _COLOR_0
    // 6: the second normal map of materials (extension GUCEF_materials_tangent_frame)
    // 7: the further textures of materials (extension GUCEF_materials_masks)
    return 7;
}

/*-------------------------------------------------------------------------*/

const CORE::CDynamicBuffer&
CGltfSceneWriter::GetText( void ) const
{GUCEF_TRACE;

    return m_writer.GetText();
}

/*-------------------------------------------------------------------------*/

const CORE::CDynamicBuffer&
CGltfSceneWriter::GetBinary( void ) const
{GUCEF_TRACE;

    return m_binary.GetBinary();
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CGltfSceneWriter::GetImageUris( void ) const
{GUCEF_TRACE;

    return m_imageUris;
}

/*-------------------------------------------------------------------------*/

bool
CGltfSceneWriter::IsLowerLodLevel( UInt32 node ) const
{GUCEF_TRACE;

    return m_lowerLodNodes.find( node ) != m_lowerLodNodes.end();
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneWriter::Prepare( void )
{GUCEF_TRACE;

    for ( size_t g=0; g<m_scene.lodGroups.size(); ++g )
    {
        const ASSETCONVERTER::CAssetLodGroup& group = m_scene.lodGroups[ g ];
        if ( group.levels.empty() || group.levels[ 0 ].node >= m_scene.nodes.size() )
            continue;
        m_lodGroupOfFirstLevel[ group.levels[ 0 ].node ] = (UInt32) g;
        for ( size_t l=1; l<group.levels.size(); ++l )
            if ( group.levels[ l ].node < m_scene.nodes.size() )
                m_lowerLodNodes.insert( group.levels[ l ].node );
    }

    UInt32 next = (UInt32) m_scene.nodes.size();
    for ( size_t n=0; n<m_scene.nodes.size(); ++n )
    {
        if ( m_scene.nodes[ n ].colliders.empty() )
            continue;
        m_firstColliderNode[ (UInt32) n ] = next;
        for ( size_t c=0; c<m_scene.nodes[ n ].colliders.size(); ++c )
        {
            SColliderEntry entry;
            entry.owner = (UInt32) n;
            entry.index = (UInt32) c;
            entry.node = next++;
            m_colliders.push_back( entry );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CGltfSceneWriter::Write( void )
{GUCEF_TRACE;

    if ( m_scene.coordinateSystem != MATH::CCoordinateSystem::GucefDefault() )
        m_report.AddWarning( SourceName, m_scene.name, "the scene is not in the coordinate system of glTF (" + m_scene.coordinateSystem.ToString() + "): it is written as it is" );

    Prepare();
    m_writer.BeginObject();
    WriteAsset();
    WriteScenes();
    WriteNodes();
    WriteMeshes();
    WriteSkins();
    WriteAnimations();
    WriteMaterials();
    WriteTextures();
    WriteCameras();
    AddCarriageBuffers();
    if ( m_binary.GetAccessorCount() > 0 )
    {
        m_binary.WriteTo( m_writer );
        m_writer.Key( "buffers" );
        m_writer.BeginArray();
        m_writer.BeginObject();
        m_writer.Member( "uri", m_binaryUri );
        m_writer.Member( "byteLength", m_binary.GetByteLength() );
        m_writer.EndObject();
        m_writer.EndArray();
    }
    WriteExtensions();
    m_writer.EndObject();
    m_writer.EndDocument();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneWriter::WriteAsset( void )
{GUCEF_TRACE;

    m_writer.Key( "asset" );
    m_writer.BeginObject();
    m_writer.Member( "version", "2.0" );
    m_writer.Member( "generator", "GUCEF asset converter, assetpluginGLTF " + CORE::UInt32ToString( GetVersion() ) );
    m_writer.EndObject();
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneWriter::WriteScenes( void )
{GUCEF_TRACE;

    TUInt32Vector roots;
    for ( size_t r=0; r<m_scene.rootNodes.size(); ++r )
        if ( m_scene.rootNodes[ r ] < m_scene.nodes.size() && !IsLowerLodLevel( m_scene.rootNodes[ r ] ) )
            roots.push_back( m_scene.rootNodes[ r ] );

    m_writer.Member( "scene", (Int32) 0 );
    m_writer.Key( "scenes" );
    m_writer.BeginArray();
    m_writer.BeginObject();
    if ( !m_scene.name.IsNULLOrEmpty() )
        m_writer.Member( "name", m_scene.name );
    if ( !roots.empty() )
        m_writer.MemberIntArray( "nodes", &roots[ 0 ], (UInt32) roots.size() );

    // the facts about the source that an importer keeps in the extras are not part of the scene
    CORE::CDataNode extras( m_scene.extras );
    extras.DelChild( "gltf" );
    extras.DelChild( "fbx" );
    // the outfits whose faces of a body the primitives name in "gucefHiddenBy"
    extras.DelChild( ASSETCONVERTER::CAssetHiddenFaceSet::SceneExtrasKey );
    if ( !m_scene.hiddenFaceSets.empty() )
        ASSETCONVERTER::CAssetHiddenFaceSet::SerializeList( m_scene.hiddenFaceSets, *extras.AddChild( ASSETCONVERTER::CAssetHiddenFaceSet::SceneExtrasKey, GUCEF_DATATYPE_ARRAY ) );
    if ( extras.GetAttCount() > 0 || extras.HasChildren() )
        m_writer.MemberNode( "extras", extras );
    m_writer.EndObject();
    m_writer.EndArray();
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneWriter::WriteNodeTransform( const ASSETCONVERTER::CAssetNode& node )
{GUCEF_TRACE;

    const MATH::TFloat32Transform3D& t = node.transform;
    if ( 0.0f != t.position.x || 0.0f != t.position.y || 0.0f != t.position.z )
    {
        const Float32 values[ 3 ] = { t.position.x, t.position.y, t.position.z };
        m_writer.MemberFloatArray( "translation", values, 3 );
    }
    if ( 0.0f != t.rotation.x || 0.0f != t.rotation.y || 0.0f != t.rotation.z || 1.0f != t.rotation.w )
    {
        const Float32 values[ 4 ] = { t.rotation.x, t.rotation.y, t.rotation.z, t.rotation.w };
        m_writer.MemberFloatArray( "rotation", values, 4 );
    }
    if ( 1.0f != t.scale.x || 1.0f != t.scale.y || 1.0f != t.scale.z )
    {
        const Float32 values[ 3 ] = { t.scale.x, t.scale.y, t.scale.z };
        m_writer.MemberFloatArray( "scale", values, 3 );
    }
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneWriter::WriteInstanceBatch( UInt32 batchIndex )
{GUCEF_TRACE;

    // the transforms as three accessors of the shape of EXT_mesh_gpu_instancing; the mesh is in another asset, so the
    // extension of the specification cannot be used
    typedef CGltfBufferBuilder TBuilder;
    const ASSETCONVERTER::CAssetInstanceBatch& batch = m_scene.instanceBatches[ batchIndex ];
    m_extensionsUsed.insert( ExtInstanceBatch );
    m_writer.Key( ExtInstanceBatch );
    m_writer.BeginObject();
    m_writer.Member( "batch", batchIndex );
    const UInt32 count = batch.GetInstanceCount();
    if ( count > 0 )
    {
        GUCEF::vector< Float32 > translations, rotations, scales;
        translations.reserve( (size_t) count * 3 );
        rotations.reserve( (size_t) count * 4 );
        scales.reserve( (size_t) count * 3 );
        for ( UInt32 i=0; i<count; ++i )
        {
            const Float32* values = &batch.transforms[ (size_t) i * ASSETCONVERTER::CAssetInstanceBatch::FloatsPerInstance ];
            translations.insert( translations.end(), values, values + 3 );
            rotations.insert( rotations.end(), values + 3, values + 7 );
            scales.insert( scales.end(), values + 7, values + 10 );
        }
        m_writer.Member( "TRANSLATION", m_binary.AddFloats( &translations[ 0 ], count, TBuilder::ELEMENT_VEC3, TBuilder::TARGET_NONE, true ) );
        m_writer.Member( "ROTATION", m_binary.AddFloats( &rotations[ 0 ], count, TBuilder::ELEMENT_VEC4, TBuilder::TARGET_NONE, false ) );
        m_writer.Member( "SCALE", m_binary.AddFloats( &scales[ 0 ], count, TBuilder::ELEMENT_VEC3, TBuilder::TARGET_NONE, false ) );
    }
    m_writer.EndObject();
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneWriter::WriteNodes( void )
{GUCEF_TRACE;

    if ( m_scene.nodes.empty() )
        return;

    // the instance batch of each node: the first one that names it, a node holds one
    GUCEF::map< UInt32, UInt32 > batchOfNode;
    for ( size_t b=0; b<m_scene.instanceBatches.size(); ++b )
    {
        const UInt32 batchNode = m_scene.instanceBatches[ b ].node;
        if ( batchNode >= m_scene.nodes.size() || !batchOfNode.insert( GUCEF::map< UInt32, UInt32 >::value_type( batchNode, (UInt32) b ) ).second )
            m_report.AddWarning( SourceName, m_scene.instanceBatches[ b ].name, "the instance batch has no node of its own: its instances are not written" );
    }

    // the first lightmap binding of each node: the extras of the node name it
    GUCEF::map< UInt32, UInt32 > bindingOfNode;
    for ( size_t b=0; b<m_scene.bakedLighting.bindings.size(); ++b )
    {
        const Int32 bindingNode = m_scene.bakedLighting.bindings[ b ].node;
        if ( bindingNode >= 0 && (size_t) bindingNode < m_scene.nodes.size() )
            bindingOfNode.insert( GUCEF::map< UInt32, UInt32 >::value_type( (UInt32) bindingNode, (UInt32) b ) );
    }

    m_writer.Key( "nodes" );
    m_writer.BeginArray();
    for ( size_t n=0; n<m_scene.nodes.size(); ++n )
    {
        const ASSETCONVERTER::CAssetNode& node = m_scene.nodes[ n ];
        m_writer.BeginObject();
        if ( !node.name.IsNULLOrEmpty() )
            m_writer.Member( "name", node.name );

        TUInt32Vector kids;
        for ( size_t c=0; c<node.children.size(); ++c )
            if ( node.children[ c ] < m_scene.nodes.size() && !IsLowerLodLevel( node.children[ c ] ) )
                kids.push_back( node.children[ c ] );
        GUCEF::map< UInt32, UInt32 >::const_iterator firstCollider = m_firstColliderNode.find( (UInt32) n );
        if ( firstCollider != m_firstColliderNode.end() )
            for ( size_t c=0; c<node.colliders.size(); ++c )
                kids.push_back( (*firstCollider).second + (UInt32) c );
        if ( !kids.empty() )
            m_writer.MemberIntArray( "children", &kids[ 0 ], (UInt32) kids.size() );

        const bool hasMesh = node.mesh >= 0 && (size_t) node.mesh < m_scene.meshes.size();
        if ( hasMesh )
        {
            m_writer.Member( "mesh", (Int32) node.mesh );
            if ( node.skin >= 0 && (size_t) node.skin < m_scene.skins.size() )
                m_writer.Member( "skin", (Int32) node.skin );
            if ( !node.morphWeights.empty() )
            {
                const ASSETCONVERTER::CAssetSubMesh::TMorphTargetVector* targets = ASSETCONVERTER::CAssetMorphWeightBinder::GetTargets( m_scene, node.mesh );
                if ( GUCEF_NULL != targets && !targets->empty() )
                {
                    // one weight per target of the mesh: missing weights are the defaults of the targets, extra weights are dropped
                    GUCEF::vector< Float32 > weights;
                    for ( size_t w=0; w<targets->size(); ++w )
                        weights.push_back( w < node.morphWeights.size() ? node.morphWeights[ w ] : (*targets)[ w ].defaultWeight );
                    m_writer.MemberFloatArray( "weights", &weights[ 0 ], (UInt32) weights.size() );
                }
            }
        }
        else
        if ( node.skin >= 0 )
        {
            m_report.AddWarning( SourceName, node.name, "the node has a skin but no mesh: the skin is not written for it" );
        }
        if ( node.camera >= 0 && (size_t) node.camera < m_scene.cameras.size() )
            m_writer.Member( "camera", (Int32) node.camera );
        WriteNodeTransform( node );

        // extensions
        const bool hasLight = node.light >= 0 && (size_t) node.light < m_scene.lights.size();
        GUCEF::map< UInt32, UInt32 >::const_iterator lodGroup = m_lodGroupOfFirstLevel.find( (UInt32) n );
        const bool hasLod = lodGroup != m_lodGroupOfFirstLevel.end() && m_scene.lodGroups[ (*lodGroup).second ].levels.size() > 1;
        GUCEF::map< UInt32, UInt32 >::const_iterator instanceBatch = batchOfNode.find( (UInt32) n );
        const bool hasInstanceBatch = instanceBatch != batchOfNode.end();
        const bool hasDecal = node.decal >= 0 && (size_t) node.decal < m_scene.decals.size();
        if ( hasLight || hasLod || hasInstanceBatch || hasDecal )
        {
            m_writer.Key( "extensions" );
            m_writer.BeginObject();
            if ( hasInstanceBatch )
                WriteInstanceBatch( (*instanceBatch).second );
            if ( hasDecal )
            {
                // the decal itself is in the "decals" list of the sidecar: the extension holds the index
                m_extensionsUsed.insert( ExtDecal );
                m_writer.Key( ExtDecal );
                m_writer.BeginObject();
                m_writer.Member( "decal", (Int32) node.decal );
                m_writer.EndObject();
            }
            if ( hasLight )
            {
                m_extensionsUsed.insert( ExtLights );
                m_writer.Key( ExtLights );
                m_writer.BeginObject();
                m_writer.Member( "light", (Int32) node.light );
                m_writer.EndObject();
            }
            if ( hasLod )
            {
                const ASSETCONVERTER::CAssetLodGroup& group = m_scene.lodGroups[ (*lodGroup).second ];
                TUInt32Vector ids;
                for ( size_t l=1; l<group.levels.size(); ++l )
                    ids.push_back( group.levels[ l ].node );
                m_extensionsUsed.insert( ExtLod );
                m_writer.Key( ExtLod );
                m_writer.BeginObject();
                m_writer.MemberIntArray( "ids", &ids[ 0 ], (UInt32) ids.size() );
                m_writer.EndObject();
            }
            m_writer.EndObject();
        }

        // extras: those of the node and what the glTF structure cannot hold
        CORE::CDataNode extras( node.extras );
        extras.SetName( "extras" );
        if ( !node.prefabInstance.IsNULLOrEmpty() )
            extras.SetAttribute( "prefabInstance", node.prefabInstance );
        if ( node.lodGroup >= 0 && (size_t) node.lodGroup < m_scene.lodGroups.size() && !m_scene.lodGroups[ node.lodGroup ].levels.empty() )
        {
            const ASSETCONVERTER::CAssetLodGroup& group = m_scene.lodGroups[ node.lodGroup ];
            CORE::CDataNode* holder = extras.AddChild( "gucefLodGroup", GUCEF_DATATYPE_OBJECT );
            holder->SetAttribute( "name", group.name );
            holder->SetAttribute( "first", (Int32) group.levels[ 0 ].node );
        }
        if ( hasLod )
        {
            const ASSETCONVERTER::CAssetLodGroup& group = m_scene.lodGroups[ (*lodGroup).second ];
            CORE::CDataNode::TVariantVector coverage;
            for ( size_t l=0; l<group.levels.size(); ++l )
                coverage.push_back( CORE::CVariant( group.levels[ l ].screenRelativeHeight ) );
            extras.SetValuesOfChildByName( "MSFT_screencoverage", coverage );
        }
        if ( IsLowerLodLevel( (UInt32) n ) )
            extras.SetAttribute( "gucefParent", (Int32) node.parent );
        // glTF has no particles: the system is in the "particles" list of the sidecar
        if ( node.particleSystem >= 0 )
            extras.SetAttribute( "gucefParticleSystem", node.particleSystem );
        // glTF has no terrains: the terrain is in the "terrains" list of the sidecar
        if ( node.terrain >= 0 )
            extras.SetAttribute( "gucefTerrain", node.terrain );
        // the lightmap binding of the node: the index into "bindings" of the baked lighting of the sidecar
        GUCEF::map< UInt32, UInt32 >::const_iterator binding = bindingOfNode.find( (UInt32) n );
        if ( binding != bindingOfNode.end() )
            extras.SetAttribute( "gucefLightmapBinding", (*binding).second );
        if ( extras.GetAttCount() > 0 || extras.HasChildren() )
            m_writer.MemberNode( "extras", extras );
        m_writer.EndObject();
    }

    // the colliders, each a node of its own below its owner
    for ( size_t c=0; c<m_colliders.size(); ++c )
    {
        const ASSETCONVERTER::CAssetCollider& collider = m_scene.nodes[ m_colliders[ c ].owner ].colliders[ m_colliders[ c ].index ];
        ASSETCONVERTER::CAssetNode carrier;
        carrier.transform = collider.transform;
        m_writer.BeginObject();
        if ( !collider.name.IsNULLOrEmpty() )
            m_writer.Member( "name", collider.name );
        WriteNodeTransform( carrier );
        m_extensionsUsed.insert( ExtPhysicsBody );
        m_writer.Key( "extensions" );
        m_writer.BeginObject();
        m_writer.Key( ExtPhysicsBody );
        m_writer.BeginObject();
        m_writer.Key( collider.trigger ? "trigger" : "collider" );
        m_writer.BeginObject();
        m_writer.Member( "shape", (UInt32) c );
        if ( collider.physicalMaterial >= 0 && (size_t) collider.physicalMaterial < m_scene.physicalMaterials.size() )
            m_writer.Member( "physicsMaterial", (UInt32) collider.physicalMaterial );
        m_writer.EndObject();
        m_writer.EndObject();
        m_writer.EndObject();
        m_writer.Key( "extras" );
        m_writer.BeginObject();
        m_writer.Member( "gucefCollider", true );
        m_writer.EndObject();
        m_writer.EndObject();
    }
    m_writer.EndArray();
}

/*-------------------------------------------------------------------------*/

bool
CGltfSceneWriter::WritePrimitive( const ASSETCONVERTER::CAssetSubMesh& subMesh, UInt32 morphTargetCount )
{GUCEF_TRACE;

    const UInt32 count = (UInt32) ( subMesh.positions.size() / 3 );
    if ( 0 == count || 0 != subMesh.positions.size() % 3 )
    {
        m_report.AddWarning( SourceName, m_scene.name, "a submesh without vertices (or with a broken position stream) is left out" );
        return false;
    }

    typedef CGltfBufferBuilder TBuilder;
    m_writer.BeginObject();
    m_writer.Key( "attributes" );
    m_writer.BeginObject();
    m_writer.Member( "POSITION", m_binary.AddFloats( &subMesh.positions[ 0 ], count, TBuilder::ELEMENT_VEC3, TBuilder::TARGET_ARRAY, true ) );
    if ( subMesh.normals.size() == (size_t) count * 3 )
        m_writer.Member( "NORMAL", m_binary.AddFloats( &subMesh.normals[ 0 ], count, TBuilder::ELEMENT_VEC3, TBuilder::TARGET_ARRAY, false ) );
    if ( subMesh.tangents.size() == (size_t) count * 4 )
        m_writer.Member( "TANGENT", m_binary.AddFloats( &subMesh.tangents[ 0 ], count, TBuilder::ELEMENT_VEC4, TBuilder::TARGET_ARRAY, false ) );
    for ( UInt32 uv=0; uv<ASSETCONVERTER::CAssetSubMesh::MaxUvSets; ++uv )
    {
        if ( subMesh.uvSets[ uv ].size() == (size_t) count * 2 )
            m_writer.Member( ( "TEXCOORD_" + CORE::UInt32ToString( uv ) ).C_String(), m_binary.AddFloats( &subMesh.uvSets[ uv ][ 0 ], count, TBuilder::ELEMENT_VEC2, TBuilder::TARGET_ARRAY, false ) );
        else
        if ( !subMesh.uvSets[ uv ].empty() )
            m_report.AddWarning( SourceName, m_scene.name, "UV set " + CORE::UInt32ToString( uv ) + " does not have two values per vertex and is left out" );
    }
    // a consumer of glTF multiplies the base colour with COLOR_0: colours that are data have an attribute of the application
    if ( subMesh.colours.size() == (size_t) count * 4 )
        m_writer.Member( subMesh.coloursAreBaseColour ? "COLOR_0" : "_COLOR_0", m_binary.AddFloats( &subMesh.colours[ 0 ], count, TBuilder::ELEMENT_VEC4, TBuilder::TARGET_ARRAY, false ) );
    // masks are data of the materials, not colours: an attribute of the application (a name with an underscore), RGBA
    if ( subMesh.masks.size() == (size_t) count * 4 )
        m_writer.Member( "_MASK_0", m_binary.AddFloats( &subMesh.masks[ 0 ], count, TBuilder::ELEMENT_VEC4, TBuilder::TARGET_ARRAY, false ) );
    else
    if ( !subMesh.masks.empty() )
        m_report.AddWarning( SourceName, m_scene.name, "the masks of a submesh do not have four values per vertex and are left out" );

    const UInt32 influences = subMesh.influencesPerVertex;
    const bool skinned = influences > 0 && subMesh.joints.size() == (size_t) count * influences && subMesh.weights.size() == (size_t) count * influences;
    if ( skinned )
    {
        const UInt32 sets = ( influences + 3 ) / 4;
        for ( UInt32 s=0; s<sets; ++s )
        {
            GUCEF::vector< UInt32 > joints;
            GUCEF::vector< Float32 > weights;
            joints.resize( (size_t) count * 4, 0 );
            weights.resize( (size_t) count * 4, 0.0f );
            for ( UInt32 v=0; v<count; ++v )
            {
                for ( UInt32 j=0; j<4; ++j )
                {
                    const UInt32 slot = s * 4 + j;
                    if ( slot < influences )
                    {
                        joints[ (size_t) v * 4 + j ] = subMesh.joints[ (size_t) v * influences + slot ];
                        weights[ (size_t) v * 4 + j ] = subMesh.weights[ (size_t) v * influences + slot ];
                    }
                }
            }
            m_writer.Member( ( "JOINTS_" + CORE::UInt32ToString( s ) ).C_String(), m_binary.AddUInt16Vec4( &joints[ 0 ], count, TBuilder::TARGET_ARRAY ) );
            m_writer.Member( ( "WEIGHTS_" + CORE::UInt32ToString( s ) ).C_String(), m_binary.AddFloats( &weights[ 0 ], count, TBuilder::ELEMENT_VEC4, TBuilder::TARGET_ARRAY, false ) );
        }
    }
    else
    if ( influences > 0 )
    {
        m_report.AddWarning( SourceName, m_scene.name, "the joints and weights of a submesh do not match its vertices: they are left out" );
    }
    m_writer.EndObject();

    if ( !subMesh.indices.empty() )
    {
        bool inRange = 0 == subMesh.indices.size() % 3;
        for ( size_t i=0; i<subMesh.indices.size() && inRange; ++i )
            inRange = subMesh.indices[ i ] < count;
        if ( inRange )
            m_writer.Member( "indices", m_binary.AddIndices( &subMesh.indices[ 0 ], (UInt32) subMesh.indices.size() ) );
        else
            m_report.AddWarning( SourceName, m_scene.name, "the indices of a submesh are not triangles of its vertices: they are left out" );
    }
    if ( subMesh.materialIndex >= 0 && (size_t) subMesh.materialIndex < m_scene.materials.size() )
        m_writer.Member( "material", (Int32) subMesh.materialIndex );

    if ( morphTargetCount > 0 )
        WriteMorphTargets( subMesh, morphTargetCount, count );

    // the hidden face sets that hide the triangles of the primitive, by name (the sets are in the extras of the scene)
    CORE::CString::StringVector hiddenBy;
    for ( size_t h=0; h<m_scene.hiddenFaceSets.size(); ++h )
        if ( 0 != ( subMesh.hiddenBy & ASSETCONVERTER::CAssetHiddenFaceSet::BitOf( (UInt32) h ) ) )
            hiddenBy.push_back( m_scene.hiddenFaceSets[ h ].name );
    if ( skinned || !hiddenBy.empty() )
    {
        m_writer.Key( "extras" );
        m_writer.BeginObject();
        if ( skinned )
            m_writer.Member( "gucefInfluences", influences );
        if ( !hiddenBy.empty() )
        {
            m_writer.Key( ASSETCONVERTER::CAssetHiddenFaceSet::SubMeshExtrasKey.C_String() );
            m_writer.BeginArray();
            for ( size_t h=0; h<hiddenBy.size(); ++h )
                m_writer.String( hiddenBy[ h ] );
            m_writer.EndArray();
        }
        m_writer.EndObject();
    }
    m_writer.EndObject();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneWriter::WriteMorphTargets( const ASSETCONVERTER::CAssetSubMesh& subMesh, UInt32 morphTargetCount, UInt32 vertexCount )
{GUCEF_TRACE;

    typedef CGltfBufferBuilder TBuilder;
    m_writer.Key( "targets" );
    m_writer.BeginArray();
    for ( UInt32 t=0; t<morphTargetCount; ++t )
    {
        const ASSETCONVERTER::CAssetMorphTarget* target = t < subMesh.morphTargets.size() ? &subMesh.morphTargets[ t ] : GUCEF_NULL;
        const size_t expected = (size_t) vertexCount * 3;
        m_writer.BeginObject();
        if ( GUCEF_NULL != target && target->positionDeltas.size() == expected )
        {
            m_writer.Member( "POSITION", m_binary.AddFloats( &target->positionDeltas[ 0 ], vertexCount, TBuilder::ELEMENT_VEC3, TBuilder::TARGET_ARRAY, true ) );
        }
        else
        {
            // a target holds at least a position: one that does not move it
            GUCEF::vector< Float32 > zero;
            zero.resize( expected, 0.0f );
            m_writer.Member( "POSITION", m_binary.AddFloats( &zero[ 0 ], vertexCount, TBuilder::ELEMENT_VEC3, TBuilder::TARGET_ARRAY, true ) );
        }
        if ( GUCEF_NULL != target && target->normalDeltas.size() == expected )
            m_writer.Member( "NORMAL", m_binary.AddFloats( &target->normalDeltas[ 0 ], vertexCount, TBuilder::ELEMENT_VEC3, TBuilder::TARGET_ARRAY, false ) );
        if ( GUCEF_NULL != target && target->tangentDeltas.size() == expected )
            m_writer.Member( "TANGENT", m_binary.AddFloats( &target->tangentDeltas[ 0 ], vertexCount, TBuilder::ELEMENT_VEC3, TBuilder::TARGET_ARRAY, false ) );
        m_writer.EndObject();
    }
    m_writer.EndArray();
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneWriter::WriteMeshes( void )
{GUCEF_TRACE;

    if ( m_scene.meshes.empty() )
        return;

    m_writer.Key( "meshes" );
    m_writer.BeginArray();
    for ( size_t m=0; m<m_scene.meshes.size(); ++m )
    {
        const ASSETCONVERTER::CAssetMesh& mesh = m_scene.meshes[ m ];
        UInt32 targetCount = 0;
        const ASSETCONVERTER::CAssetSubMesh* withTargets = GUCEF_NULL;
        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        {
            if ( mesh.subMeshes[ s ].morphTargets.size() > targetCount )
                targetCount = (UInt32) mesh.subMeshes[ s ].morphTargets.size();
            if ( GUCEF_NULL == withTargets && !mesh.subMeshes[ s ].morphTargets.empty() )
                withTargets = &mesh.subMeshes[ s ];
        }

        bool hasTargetNames = false;
        m_writer.BeginObject();
        if ( !mesh.name.IsNULLOrEmpty() )
            m_writer.Member( "name", mesh.name );
        m_writer.Key( "primitives" );
        m_writer.BeginArray();
        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
            WritePrimitive( mesh.subMeshes[ s ], targetCount );
        m_writer.EndArray();
        if ( targetCount > 0 )
        {
            GUCEF::vector< Float32 > weights;
            weights.resize( targetCount, 0.0f );
            bool named = false;
            for ( UInt32 t=0; t<targetCount; ++t )
            {
                if ( t < withTargets->morphTargets.size() )
                {
                    weights[ t ] = withTargets->morphTargets[ t ].defaultWeight;
                    named = named || !withTargets->morphTargets[ t ].name.IsNULLOrEmpty();
                }
            }
            m_writer.MemberFloatArray( "weights", &weights[ 0 ], targetCount );
            hasTargetNames = named;
        }
        if ( hasTargetNames || mesh.HasLightmapFacts() )
        {
            m_writer.Key( "extras" );
            m_writer.BeginObject();
            if ( hasTargetNames )
            {
                m_writer.Key( "targetNames" );
                m_writer.BeginArray();
                for ( UInt32 t=0; t<targetCount; ++t )
                    m_writer.String( t < withTargets->morphTargets.size() ? withTargets->morphTargets[ t ].name : CORE::CString::Empty );
                m_writer.EndArray();
            }
            // the facts of the lightmap uv set of the mesh
            if ( mesh.lightmapUvSet >= 0 )
                m_writer.Member( "gucefLightmapUvSet", mesh.lightmapUvSet );
            if ( 0 != mesh.lightmapResolution )
                m_writer.Member( "gucefLightmapResolution", mesh.lightmapResolution );
            if ( mesh.lightmapUvGenerated )
                m_writer.Member( "gucefLightmapUvGenerated", true );
            m_writer.EndObject();
        }
        m_writer.EndObject();
    }
    m_writer.EndArray();
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneWriter::WriteSkins( void )
{GUCEF_TRACE;

    if ( m_scene.skins.empty() )
        return;

    m_writer.Key( "skins" );
    m_writer.BeginArray();
    for ( size_t s=0; s<m_scene.skins.size(); ++s )
    {
        const ASSETCONVERTER::CAssetSkin& skin = m_scene.skins[ s ];
        m_writer.BeginObject();
        if ( !skin.name.IsNULLOrEmpty() )
            m_writer.Member( "name", skin.name );
        if ( !skin.joints.empty() && skin.inverseBindMatrices.size() == skin.joints.size() )
        {
            GUCEF::vector< Float32 > matrices;
            matrices.reserve( skin.inverseBindMatrices.size() * 16 );
            for ( size_t m=0; m<skin.inverseBindMatrices.size(); ++m )
                matrices.insert( matrices.end(), skin.inverseBindMatrices[ m ].GetData(), skin.inverseBindMatrices[ m ].GetData() + 16 );
            m_writer.Member( "inverseBindMatrices", m_binary.AddFloats( &matrices[ 0 ], (UInt32) skin.inverseBindMatrices.size(), CGltfBufferBuilder::ELEMENT_MAT4, CGltfBufferBuilder::TARGET_NONE, false ) );
        }
        if ( skin.skeletonRoot >= 0 && (size_t) skin.skeletonRoot < m_scene.nodes.size() )
            m_writer.Member( "skeleton", (Int32) skin.skeletonRoot );
        if ( !skin.joints.empty() )
            m_writer.MemberIntArray( "joints", &skin.joints[ 0 ], (UInt32) skin.joints.size() );
        m_writer.EndObject();
    }
    m_writer.EndArray();
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneWriter::WriteAnimations( void )
{GUCEF_TRACE;

    if ( m_scene.animations.empty() )
        return;

    typedef CGltfBufferBuilder TBuilder;
    m_writer.Key( "animations" );
    m_writer.BeginArray();
    for ( size_t a=0; a<m_scene.animations.size(); ++a )
    {
        const ASSETCONVERTER::CAssetAnimation& animation = m_scene.animations[ a ];

        // the channels that can be written: keys of the right number, a node that is there
        GUCEF::vector< const ASSETCONVERTER::CAssetAnimationChannel* > channels;
        GUCEF::vector< const ASSETCONVERTER::CAssetAnimationChannel* > namedChannels;
        for ( size_t c=0; c<animation.channels.size(); ++c )
        {
            const ASSETCONVERTER::CAssetAnimationChannel& channel = animation.channels[ c ];
            const UInt32 keys = (UInt32) channel.times.size();
            const UInt32 multiplier = ASSETCONVERTER::ANIMATIONINTERPOLATION_CUBICSPLINE == channel.interpolation ? 3 : 1;
            if ( ASSETCONVERTER::ANIMATIONPATH_WEIGHTS == channel.path && !channel.targetNames.empty() )
            {
                // weights by name are no glTF channel: they travel in the extras of the animation
                if ( keys > 0 && channel.targetNode < m_scene.nodes.size() && channel.values.size() == (size_t) keys * multiplier * channel.targetNames.size() )
                    namedChannels.push_back( &channel );
                else
                    m_report.AddWarning( SourceName, animation.name, "a channel of the animation does not match its keys and is left out" );
                continue;
            }
            bool valid = keys > 0 && channel.targetNode < m_scene.nodes.size() && !channel.values.empty();
            if ( valid )
            {
                if ( ASSETCONVERTER::ANIMATIONPATH_WEIGHTS == channel.path )
                    valid = 0 == channel.values.size() % ( (size_t) keys * multiplier );
                else
                    valid = channel.values.size() == (size_t) keys * multiplier * ( ASSETCONVERTER::ANIMATIONPATH_ROTATION == channel.path ? 4 : 3 );
            }
            if ( valid )
                channels.push_back( &channel );
            else
                m_report.AddWarning( SourceName, animation.name, "a channel of the animation does not match its keys and is left out" );
        }

        m_writer.BeginObject();
        if ( !animation.name.IsNULLOrEmpty() )
            m_writer.Member( "name", animation.name );
        m_writer.Key( "samplers" );
        m_writer.BeginArray();
        for ( size_t c=0; c<channels.size(); ++c )
        {
            const ASSETCONVERTER::CAssetAnimationChannel& channel = *channels[ c ];
            const UInt32 keys = (UInt32) channel.times.size();
            TBuilder::EElementType element = TBuilder::ELEMENT_VEC3;
            UInt32 elementCount = keys;
            if ( ASSETCONVERTER::ANIMATIONPATH_ROTATION == channel.path )
                element = TBuilder::ELEMENT_VEC4;
            if ( ASSETCONVERTER::ANIMATIONPATH_WEIGHTS == channel.path )
            {
                element = TBuilder::ELEMENT_SCALAR;
                elementCount = (UInt32) channel.values.size();
            }
            else
            if ( ASSETCONVERTER::ANIMATIONINTERPOLATION_CUBICSPLINE == channel.interpolation )
            {
                elementCount = keys * 3;
            }
            m_writer.BeginObject();
            m_writer.Member( "input", m_binary.AddFloats( &channel.times[ 0 ], keys, TBuilder::ELEMENT_SCALAR, TBuilder::TARGET_NONE, true ) );
            m_writer.Member( "interpolation", ASSETCONVERTER::ToString( channel.interpolation ) );
            m_writer.Member( "output", m_binary.AddFloats( &channel.values[ 0 ], elementCount, element, TBuilder::TARGET_NONE, false ) );
            m_writer.EndObject();
        }
        m_writer.EndArray();
        m_writer.Key( "channels" );
        m_writer.BeginArray();
        for ( size_t c=0; c<channels.size(); ++c )
        {
            m_writer.BeginObject();
            m_writer.Member( "sampler", (UInt32) c );
            m_writer.Key( "target" );
            m_writer.BeginObject();
            m_writer.Member( "node", channels[ c ]->targetNode );
            m_writer.Member( "path", ASSETCONVERTER::ToString( channels[ c ]->path ) );
            m_writer.EndObject();
            m_writer.EndObject();
        }
        m_writer.EndArray();
        m_writer.Key( "extras" );
        m_writer.BeginObject();
        m_writer.Member( "frameRate", animation.frameRate );
        m_writer.Member( "firstFrame", animation.firstFrame );
        m_writer.Member( "lastFrame", animation.lastFrame );
        m_writer.Member( "loop", animation.loop );
        m_writer.Member( "sampled", animation.sampled );
        if ( !animation.sourceTake.IsNULLOrEmpty() )
            m_writer.Member( "sourceTake", animation.sourceTake );
        if ( !animation.events.empty() )
        {
            m_writer.Key( "events" );
            m_writer.BeginArray();
            for ( size_t e=0; e<animation.events.size(); ++e )
            {
                const ASSETCONVERTER::CAssetAnimationEvent& event = animation.events[ e ];
                m_writer.BeginObject();
                m_writer.Member( "time", event.time );
                m_writer.Member( "name", event.name );
                if ( 0 != event.intValue )
                    m_writer.Member( "int", event.intValue );
                if ( 0.0f != event.floatValue )
                    m_writer.Member( "float", event.floatValue );
                if ( !event.stringValue.IsNULLOrEmpty() )
                    m_writer.Member( "string", event.stringValue );
                if ( event.IsState() )
                    m_writer.Member( "duration", event.duration );
                m_writer.EndObject();
            }
            m_writer.EndArray();
        }
        if ( !animation.syncMarkers.empty() )
        {
            m_writer.Key( "syncMarkers" );
            m_writer.BeginArray();
            for ( size_t m=0; m<animation.syncMarkers.size(); ++m )
            {
                m_writer.BeginObject();
                m_writer.Member( "name", animation.syncMarkers[ m ].name );
                m_writer.Member( "time", animation.syncMarkers[ m ].time );
                m_writer.EndObject();
            }
            m_writer.EndArray();
        }
        if ( animation.extras.GetAttCount() > 0 || animation.extras.HasChildren() )
            m_writer.MemberNode( "clipExtras", animation.extras );
        if ( !namedChannels.empty() )
        {
            m_writer.Key( "namedWeights" );
            m_writer.BeginArray();
            for ( size_t c=0; c<namedChannels.size(); ++c )
            {
                const ASSETCONVERTER::CAssetAnimationChannel& channel = *namedChannels[ c ];
                m_writer.BeginObject();
                m_writer.Member( "node", channel.targetNode );
                m_writer.Key( "names" );
                m_writer.BeginArray();
                for ( size_t n=0; n<channel.targetNames.size(); ++n )
                    m_writer.String( channel.targetNames[ n ] );
                m_writer.EndArray();
                m_writer.Member( "interpolation", ASSETCONVERTER::ToString( channel.interpolation ) );
                m_writer.MemberFloatArray( "times", &channel.times[ 0 ], (UInt32) channel.times.size() );
                m_writer.MemberFloatArray( "values", &channel.values[ 0 ], (UInt32) channel.values.size() );
                m_writer.EndObject();
            }
            m_writer.EndArray();
        }
        m_writer.EndObject();
        m_writer.EndObject();
    }
    m_writer.EndArray();
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneWriter::WriteTextureInfo( const char* key, const ASSETCONVERTER::CAssetTextureReference& reference, bool isNormal, bool isOcclusion )
{GUCEF_TRACE;

    if ( !reference.IsUsed() || (size_t) reference.textureIndex >= m_scene.textures.size() )
        return;

    m_writer.Key( key );
    m_writer.BeginObject();
    m_writer.Member( "index", (Int32) reference.textureIndex );
    if ( 0 != reference.texCoord )
        m_writer.Member( "texCoord", reference.texCoord );
    if ( isNormal && 1.0f != reference.scale )
        m_writer.Member( "scale", reference.scale );
    if ( isOcclusion && 1.0f != reference.scale )
        m_writer.Member( "strength", reference.scale );
    if ( reference.hasTransform )
    {
        m_extensionsUsed.insert( ExtTextureTransform );
        m_writer.Key( "extensions" );
        m_writer.BeginObject();
        m_writer.Key( ExtTextureTransform );
        m_writer.BeginObject();
        m_writer.MemberFloatArray( "offset", reference.offset, 2 );
        m_writer.Member( "rotation", reference.rotation );
        m_writer.MemberFloatArray( "scale", reference.tiling, 2 );
        m_writer.EndObject();
        m_writer.EndObject();
    }
    m_writer.EndObject();
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneWriter::WriteMaterials( void )
{GUCEF_TRACE;

    if ( m_scene.materials.empty() )
        return;

    m_writer.Key( "materials" );
    m_writer.BeginArray();
    for ( size_t m=0; m<m_scene.materials.size(); ++m )
    {
        const ASSETCONVERTER::CAssetMaterial& material = m_scene.materials[ m ];
        m_writer.BeginObject();
        if ( !material.name.IsNULLOrEmpty() )
            m_writer.Member( "name", material.name );

        m_writer.Key( "pbrMetallicRoughness" );
        m_writer.BeginObject();
        if ( !IsOne( material.baseColorFactor, 4 ) )
            m_writer.MemberFloatArray( "baseColorFactor", material.baseColorFactor, 4 );
        WriteTextureInfo( "baseColorTexture", material.baseColorTexture, false, false );
        if ( 1.0f != material.metallicFactor )
            m_writer.Member( "metallicFactor", material.metallicFactor );
        if ( 1.0f != material.roughnessFactor )
            m_writer.Member( "roughnessFactor", material.roughnessFactor );
        WriteTextureInfo( "metallicRoughnessTexture", material.metallicRoughnessTexture, false, false );
        m_writer.EndObject();

        WriteTextureInfo( "normalTexture", material.normalTexture, true, false );
        WriteTextureInfo( "occlusionTexture", material.occlusionTexture, false, true );
        WriteTextureInfo( "emissiveTexture", material.emissiveTexture, false, false );
        if ( 0.0f != material.emissiveFactor[ 0 ] || 0.0f != material.emissiveFactor[ 1 ] || 0.0f != material.emissiveFactor[ 2 ] )
            m_writer.MemberFloatArray( "emissiveFactor", material.emissiveFactor, 3 );
        if ( ASSETCONVERTER::ALPHAMODE_OPAQUE != material.alphaMode )
            m_writer.Member( "alphaMode", ASSETCONVERTER::ToString( material.alphaMode ) );
        if ( ASSETCONVERTER::ALPHAMODE_MASK == material.alphaMode && 0.5f != material.alphaCutoff )
            m_writer.Member( "alphaCutoff", material.alphaCutoff );
        if ( material.doubleSided )
            m_writer.Member( "doubleSided", true );

        // the extensions: the ones the model has values for, and the rest as the source gave them
        GUCEF::vector< const CORE::CDataNode* > passThrough;
        CORE::CDataNode::const_iterator e = material.extensions.ConstBegin();
        while ( e != material.extensions.ConstEnd() )
        {
            const CORE::CString& name = (*e)->GetName();
            if ( !name.IsNULLOrEmpty() && name != ExtEmissiveStrength && name != ExtUnlit && name != ExtTextureTransform && name != ExtTangentFrame && name != ExtMasks )
                passThrough.push_back( *e );
            ++e;
        }
        const bool strength = 1.0f != material.emissiveStrength;
        const bool hasBothFrames = material.normalisedNormalTexture.IsUsed() && (size_t) material.normalisedNormalTexture.textureIndex < m_scene.textures.size();
        if ( strength || material.unlit || hasBothFrames || !material.masks.empty() || !passThrough.empty() )
        {
            m_writer.Key( "extensions" );
            m_writer.BeginObject();
            if ( strength )
            {
                m_extensionsUsed.insert( ExtEmissiveStrength );
                m_writer.Key( ExtEmissiveStrength );
                m_writer.BeginObject();
                m_writer.Member( "emissiveStrength", material.emissiveStrength );
                m_writer.EndObject();
            }
            if ( material.unlit )
            {
                m_extensionsUsed.insert( ExtUnlit );
                m_writer.Key( ExtUnlit );
                m_writer.BeginObject();
                m_writer.EndObject();
            }
            if ( hasBothFrames )
            {
                m_extensionsUsed.insert( ExtTangentFrame );
                m_writer.Key( ExtTangentFrame );
                m_writer.BeginObject();
                WriteTextureInfo( "normalisedNormalTexture", material.normalisedNormalTexture, true, false );
                m_writer.EndObject();
            }
            if ( !material.masks.empty() )
            {
                m_extensionsUsed.insert( ExtMasks );
                m_writer.Key( ExtMasks );
                m_writer.BeginObject();
                m_writer.Key( "masks" );
                m_writer.BeginArray();
                for ( size_t k=0; k<material.masks.size(); ++k )
                {
                    m_writer.BeginObject();
                    m_writer.Member( "name", material.masks[ k ].name );
                    WriteTextureInfo( "texture", material.masks[ k ].texture, false, false );
                    m_writer.EndObject();
                }
                m_writer.EndArray();
                m_writer.EndObject();
            }
            for ( size_t p=0; p<passThrough.size(); ++p )
            {
                m_extensionsUsed.insert( passThrough[ p ]->GetName() );
                m_writer.Key( passThrough[ p ]->GetName().C_String() );
                m_writer.Node( *passThrough[ p ] );
            }
            m_writer.EndObject();
        }

        // the domain and the decal facts of a decal material, and the exposure weight of the emissive light
        CORE::CDataNode extras( "extras", GUCEF_DATATYPE_OBJECT );
        if ( ASSETCONVERTER::CAssetMaterial::DOMAIN_DECAL == material.domain )
        {
            extras.SetAttribute( "domain", "decal" );
            extras.SetAttribute( "decalBlend", ASSETCONVERTER::CAssetMaterial::GetDecalBlendName( material.decalBlend ) );
            extras.SetAttribute( "decalAffects", material.decalAffects );
        }
        if ( 1.0f != material.emissiveExposureWeight )
            extras.SetAttribute( "emissiveExposureWeight", material.emissiveExposureWeight );
        if ( extras.GetAttCount() > 0 )
            m_writer.MemberNode( "extras", extras );
        m_writer.EndObject();
    }
    m_writer.EndArray();
}

/*-------------------------------------------------------------------------*/

UInt32
CGltfSceneWriter::GetSamplerIndex( const ASSETCONVERTER::CAssetTexture& texture )
{GUCEF_TRACE;

    const UInt32 key = GetWrapNumber( texture.wrapS ) * 65536 + GetWrapNumber( texture.wrapT ) % 65536;
    for ( size_t i=0; i<m_samplerWraps.size(); ++i )
        if ( m_samplerWraps[ i ] == key )
            return (UInt32) i;
    m_samplerWraps.push_back( key );
    return (UInt32) m_samplerWraps.size() - 1;
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneWriter::WriteTextures( void )
{GUCEF_TRACE;

    if ( m_scene.textures.empty() )
        return;

    GUCEF::vector< UInt32 > samplerOfTexture;
    for ( size_t t=0; t<m_scene.textures.size(); ++t )
        samplerOfTexture.push_back( GetSamplerIndex( m_scene.textures[ t ] ) );

    for ( size_t t=0; t<m_scene.textures.size(); ++t )
    {
        const ASSETCONVERTER::CAssetTexture& texture = m_scene.textures[ t ];
        CORE::CString uri;
        if ( !texture.bakedPath.IsNULLOrEmpty() )
        {
            uri = CGltfUri::MakeRelative( m_folder, texture.bakedPath );
        }
        else
        if ( texture.IsCube() )
        {
            // glTF has no cube image: the entry stays so that texture indices hold, its extras name the shape and the faces
        }
        else
        if ( !texture.sources.empty() )
        {
            uri = CGltfUri::MakeRelative( m_folder, texture.sources[ 0 ] );
            m_report.AddWarning( SourceName, texture.name, "the texture is not baked: its image names the source of the texture" );
        }
        else
        {
            m_report.AddWarning( SourceName, texture.name, "the texture has no source: its image has no file" );
        }
        m_imageUris.push_back( uri );
    }

    m_writer.Key( "textures" );
    m_writer.BeginArray();
    for ( size_t t=0; t<m_scene.textures.size(); ++t )
    {
        m_writer.BeginObject();
        if ( !m_scene.textures[ t ].name.IsNULLOrEmpty() )
            m_writer.Member( "name", m_scene.textures[ t ].name );
        m_writer.Member( "sampler", samplerOfTexture[ t ] );
        m_writer.Member( "source", (UInt32) t );
        m_writer.Key( "extras" );
        m_writer.BeginObject();
        m_writer.Member( "usage", ASSETCONVERTER::ToString( m_scene.textures[ t ].usage ) );
        if ( ASSETCONVERTER::TEXTURESHAPE_2D != m_scene.textures[ t ].shape )
        {
            m_writer.Member( "shape", ASSETCONVERTER::ToString( m_scene.textures[ t ].shape ) );
            m_writer.Key( "faces" );
            m_writer.BeginArray();
            for ( size_t f=0; f<m_scene.textures[ t ].faceFiles.size(); ++f )
                m_writer.String( CGltfUri::MakeRelative( m_folder, m_scene.textures[ t ].faceFiles[ f ] ) );
            m_writer.EndArray();
        }
        m_writer.EndObject();
        m_writer.EndObject();
    }
    m_writer.EndArray();

    m_writer.Key( "images" );
    m_writer.BeginArray();
    for ( size_t t=0; t<m_scene.textures.size(); ++t )
    {
        m_writer.BeginObject();
        if ( !m_imageUris[ t ].IsNULLOrEmpty() )
            m_writer.Member( "uri", m_imageUris[ t ] );
        m_writer.EndObject();
    }
    m_writer.EndArray();

    m_writer.Key( "samplers" );
    m_writer.BeginArray();
    for ( size_t s=0; s<m_samplerWraps.size(); ++s )
    {
        m_writer.BeginObject();
        m_writer.Member( "wrapS", m_samplerWraps[ s ] / 65536 );
        m_writer.Member( "wrapT", m_samplerWraps[ s ] % 65536 );
        m_writer.EndObject();
    }
    m_writer.EndArray();
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneWriter::WriteCameras( void )
{GUCEF_TRACE;

    if ( m_scene.cameras.empty() )
        return;

    // the aspect ratio that glTF needs to give a vertical field of view when the camera does not constrain it
    static const Float32 defaultAspectRatio = 1.777778f;

    m_writer.Key( "cameras" );
    m_writer.BeginArray();
    for ( size_t c=0; c<m_scene.cameras.size(); ++c )
    {
        const ASSETCONVERTER::CAssetCamera& camera = m_scene.cameras[ c ];
        const Float32 aspect = camera.aspectRatio > 0.0f ? camera.aspectRatio : defaultAspectRatio;
        const bool isOrthographic = ASSETCONVERTER::CAssetCamera::PROJECTION_ORTHOGRAPHIC == camera.projection;

        // what glTF has no place for goes to the extras of the camera, with the extras of the source
        CORE::CDataNode extras( camera.extras );
        extras.SetName( "extras" );
        extras.SetAttribute( "horizontalFov", camera.horizontalFov );
        extras.SetAttribute( "constrainAspectRatio", camera.constrainAspectRatio );
        if ( camera.focalLength != 0.0f )
            extras.SetAttribute( "focalLength", camera.focalLength );
        if ( camera.sensorWidth != 0.0f )
            extras.SetAttribute( "sensorWidth", camera.sensorWidth );
        if ( camera.sensorHeight != 0.0f )
            extras.SetAttribute( "sensorHeight", camera.sensorHeight );
        if ( camera.aperture != 0.0f )
            extras.SetAttribute( "aperture", camera.aperture );
        if ( camera.focusDistance != 0.0f )
            extras.SetAttribute( "focusDistance", camera.focusDistance );

        m_writer.BeginObject();
        if ( !camera.name.IsNULLOrEmpty() )
            m_writer.Member( "name", camera.name );
        if ( isOrthographic )
        {
            // glTF requires a far plane for an orthographic camera: an infinite one is written as a distant plane and marked
            const bool hasFar = camera.farClip > 0.0f;
            const Float32 xmag = camera.orthoWidth * 0.5f;
            m_writer.Member( "type", "orthographic" );
            m_writer.Key( "orthographic" );
            m_writer.BeginObject();
            m_writer.Member( "xmag", xmag );
            m_writer.Member( "ymag", xmag / aspect );
            m_writer.Member( "zfar", hasFar ? camera.farClip : 1000000.0f );
            m_writer.Member( "znear", camera.nearClip );
            m_writer.EndObject();
            if ( !hasFar )
                extras.SetAttribute( "infiniteFar", true );
        }
        else
        {
            m_writer.Member( "type", "perspective" );
            m_writer.Key( "perspective" );
            m_writer.BeginObject();
            if ( camera.constrainAspectRatio )
                m_writer.Member( "aspectRatio", aspect );
            m_writer.Member( "yfov", camera.GetVerticalFov( aspect ) );
            if ( camera.farClip > 0.0f )
                m_writer.Member( "zfar", camera.farClip );
            m_writer.Member( "znear", camera.nearClip );
            m_writer.EndObject();
        }
        m_writer.MemberNode( "extras", extras );
        m_writer.EndObject();
    }
    m_writer.EndArray();
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneWriter::AddCarriageBuffers( void )
{GUCEF_TRACE;

    // every cloth, groom, group and weight map has an entry, so the entries are the elements of the scene by position
    m_carriage = CORE::CDataNode( "carriage", GUCEF_DATATYPE_OBJECT );

    if ( !m_scene.cloths.empty() )
    {
        CORE::CDataNode* extension = m_carriage.AddChild( ExtCloth, GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode* list = extension->AddChild( "cloths", GUCEF_DATATYPE_ARRAY );
        for ( size_t c=0; c<m_scene.cloths.size(); ++c )
        {
            const ASSETCONVERTER::CAssetCloth& cloth = m_scene.cloths[ c ];
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            AddFloatStream( m_binary, *entry, "simPositions", cloth.simPositions, 3 );
            AddFloatStream( m_binary, *entry, "simNormals", cloth.simNormals, 3 );
            AddFloatStream( m_binary, *entry, "simPatternPositions", cloth.simPatternPositions, 2 );
            AddIntegerStream( m_binary, *entry, "simTriangles", cloth.simTriangles, 3 );
            AddIntegerStream( m_binary, *entry, "simPatternTriangles", cloth.simPatternTriangles, 3 );
            AddIntegerStream( m_binary, *entry, "simPatternToSim", cloth.simPatternToSim, 1 );
            AddIntegerStream( m_binary, *entry, "simJoints", cloth.simJoints, cloth.simInfluencesPerVertex );
            AddFloatStream( m_binary, *entry, "simWeights", cloth.simWeights, cloth.simInfluencesPerVertex );
            AddIntegerStream( m_binary, *entry, "tetherStarts", cloth.tetherStarts, 1 );
            AddIntegerStream( m_binary, *entry, "tetherAnchors", cloth.tetherAnchors, 1 );
            AddFloatStream( m_binary, *entry, "tetherLengths", cloth.tetherLengths, 1 );
            AddIntegerStream( m_binary, *entry, "renderToSim", cloth.renderToSim, 1 );
            AddIntegerStream( m_binary, *entry, "proxyTriangles", cloth.proxyTriangles, 1 );
            AddFloatStream( m_binary, *entry, "proxyData", cloth.proxyData, 1 );
            CORE::CDataNode* maps = entry->AddChild( "weightMaps", GUCEF_DATATYPE_ARRAY );
            for ( size_t w=0; w<cloth.weightMaps.size(); ++w )
                AddFloatStream( m_binary, *maps->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ), "values", cloth.weightMaps[ w ].values, 1 );
        }
    }

    if ( !m_scene.grooms.empty() )
    {
        CORE::CDataNode* extension = m_carriage.AddChild( ExtGroom, GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode* list = extension->AddChild( "grooms", GUCEF_DATATYPE_ARRAY );
        for ( size_t g=0; g<m_scene.grooms.size(); ++g )
        {
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            CORE::CDataNode* groups = entry->AddChild( "groups", GUCEF_DATATYPE_ARRAY );
            for ( size_t k=0; k<m_scene.grooms[ g ].groups.size(); ++k )
            {
                const ASSETCONVERTER::CAssetGroomGroup& group = m_scene.grooms[ g ].groups[ k ];
                CORE::CDataNode* groupEntry = groups->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                AddIntegerStream( m_binary, *groupEntry, "strandFirstPoint", group.strandFirstPoint, 1 );
                AddIntegerStream( m_binary, *groupEntry, "strandPointCount", group.strandPointCount, 1 );
                AddFloatStream( m_binary, *groupEntry, "rootUVs", group.rootUVs, 2 );
                AddIntegerStream( m_binary, *groupEntry, "guide", group.guide, 1 );
                AddFloatStream( m_binary, *groupEntry, "points", group.points, 3 );
                AddFloatStream( m_binary, *groupEntry, "widths", group.widths, 1 );
                AddFloatStream( m_binary, *groupEntry, "colours", group.colours, 3 );
                AddIntegerStream( m_binary, *groupEntry, "bindTriangles", group.bindTriangles, 1 );
                AddFloatStream( m_binary, *groupEntry, "bindBarycentrics", group.bindBarycentrics, 3 );
                AddIntegerStream( m_binary, *groupEntry, "bindJoints", group.bindJoints, group.bindInfluences );
                AddFloatStream( m_binary, *groupEntry, "bindWeights", group.bindWeights, group.bindInfluences );
            }
        }
    }

    if ( !m_scene.rigLogics.empty() )
    {
        CORE::CDataNode* extension = m_carriage.AddChild( ExtRigLogic, GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode* list = extension->AddChild( "rigLogics", GUCEF_DATATYPE_ARRAY );
        for ( size_t r=0; r<m_scene.rigLogics.size(); ++r )
        {
            const ASSETCONVERTER::CAssetRigLogic& rig = m_scene.rigLogics[ r ];
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            AddFloatStream( m_binary, *entry, "neutralTranslations", rig.neutralTranslations, 3 );
            AddFloatStream( m_binary, *entry, "neutralRotations", rig.neutralRotations, rig.neutralRotationsAreQuaternions ? 4 : 3 );
            AddConditionalTable( m_binary, *entry, "guiToRaw", rig.guiToRaw );
            AddConditionalTable( m_binary, *entry, "rawToAnimatedMaps", rig.rawToAnimatedMaps );
            AddIntegerStream( m_binary, *entry, "psdRows", rig.psdRows, 1 );
            AddIntegerStream( m_binary, *entry, "psdColumns", rig.psdColumns, 1 );
            AddFloatStream( m_binary, *entry, "psdValues", rig.psdValues, 1 );
            AddIntegerStream( m_binary, *entry, "blendShapeLods", rig.blendShapeLods, 1 );
            AddIntegerStream( m_binary, *entry, "blendShapeInputs", rig.blendShapeInputs, 1 );
            AddIntegerStream( m_binary, *entry, "blendShapeOutputs", rig.blendShapeOutputs, 1 );
            AddIntegerStream( m_binary, *entry, "animatedMapLods", rig.animatedMapLods, 1 );
            CORE::CDataNode* groups = entry->AddChild( "jointGroups", GUCEF_DATATYPE_ARRAY );
            for ( size_t j=0; j<rig.jointGroups.size(); ++j )
            {
                const ASSETCONVERTER::CAssetRigLogic::SJointGroup& group = rig.jointGroups[ j ];
                CORE::CDataNode* groupEntry = groups->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                AddIntegerStream( m_binary, *groupEntry, "lods", group.lods, 1 );
                AddIntegerStream( m_binary, *groupEntry, "inputs", group.inputs, 1 );
                AddIntegerStream( m_binary, *groupEntry, "outputs", group.outputs, 1 );
                AddFloatStream( m_binary, *groupEntry, "values", group.values, 1 );
                AddIntegerStream( m_binary, *groupEntry, "joints", group.joints, 1 );
            }
            CORE::CDataNode* solvers = entry->AddChild( "rbfSolvers", GUCEF_DATATYPE_ARRAY );
            for ( size_t s=0; s<rig.rbfSolvers.size(); ++s )
            {
                const ASSETCONVERTER::CAssetRigLogic::SRbfSolver& solver = rig.rbfSolvers[ s ];
                CORE::CDataNode* solverEntry = solvers->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                AddIntegerStream( m_binary, *solverEntry, "rawControls", solver.rawControls, 1 );
                AddIntegerStream( m_binary, *solverEntry, "poses", solver.poses, 1 );
                AddFloatStream( m_binary, *solverEntry, "targetValues", solver.targetValues, 1 );
            }
            CORE::CDataNode* poses = entry->AddChild( "rbfPoses", GUCEF_DATATYPE_ARRAY );
            for ( size_t p=0; p<rig.rbfPoses.size(); ++p )
            {
                const ASSETCONVERTER::CAssetRigLogic::SRbfPose& pose = rig.rbfPoses[ p ];
                CORE::CDataNode* poseEntry = poses->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                AddIntegerStream( m_binary, *poseEntry, "inputControls", pose.inputControls, 1 );
                AddIntegerStream( m_binary, *poseEntry, "outputControls", pose.outputControls, 1 );
                AddFloatStream( m_binary, *poseEntry, "outputWeights", pose.outputWeights, 1 );
            }
            AddIntegerStream( m_binary, *entry, "jointRotationRepresentations", rig.jointRotationRepresentations, 1 );
            AddFloatStream( m_binary, *entry, "rotationSigns", rig.rotationSigns, 1 );
            AddFloatStream( m_binary, *entry, "quaternionSpace", rig.quaternionSpace, 1 );
            entry->SetAttribute( "quaternionSpaceDeterminant", rig.quaternionSpaceDeterminant );
            for ( int pass=0; pass<2; ++pass )
            {
                const ASSETCONVERTER::CAssetRigLogic::SRotationSetup::TVector& setups = 0 == pass ? rig.twists : rig.swings;
                CORE::CDataNode* setupList = entry->AddChild( 0 == pass ? "twists" : "swings", GUCEF_DATATYPE_ARRAY );
                for ( size_t s=0; s<setups.size(); ++s )
                {
                    CORE::CDataNode* setupEntry = setupList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                    setupEntry->SetAttribute( "twistAxis", (UInt32) setups[ s ].twistAxis );
                    AddFloatStream( m_binary, *setupEntry, "blendWeights", setups[ s ].blendWeights, 1 );
                    AddIntegerStream( m_binary, *setupEntry, "outputJoints", setups[ s ].outputJoints, 1 );
                    AddIntegerStream( m_binary, *setupEntry, "inputControls", setups[ s ].inputControls, 1 );
                }
            }
        }
    }

    // the bindings and probe fields of baked lighting: entry i is element i; the probe tetrahedra hold -1 for a missing neighbour, which is
    // written as the 32 bit pattern of the value
    const ASSETCONVERTER::CAssetBakedLighting& baked = m_scene.bakedLighting;
    if ( !baked.bindings.empty() || !baked.probeFields.empty() )
    {
        CORE::CDataNode* extension = m_carriage.AddChild( ExtBakedLighting, GUCEF_DATATYPE_OBJECT );
        if ( !baked.bindings.empty() )
        {
            CORE::CDataNode* list = extension->AddChild( "bindings", GUCEF_DATATYPE_ARRAY );
            for ( size_t b=0; b<baked.bindings.size(); ++b )
            {
                CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                entry->SetAttribute( "node", baked.bindings[ b ].node );
                entry->SetAttribute( "instanceBatch", baked.bindings[ b ].instanceBatch );
                AddFloatStream( m_binary, *entry, "instanceBiases", baked.bindings[ b ].instanceBiases, 4 );
            }
        }
        if ( !baked.probeFields.empty() )
        {
            CORE::CDataNode* list = extension->AddChild( "probeFields", GUCEF_DATATYPE_ARRAY );
            for ( size_t f=0; f<baked.probeFields.size(); ++f )
            {
                const ASSETCONVERTER::CAssetLightProbeField& field = baked.probeFields[ f ];
                CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                AddFloatStream( m_binary, *entry, "positions", field.positions, 3 );
                AddFloatStream( m_binary, *entry, "sh", field.sh, 1 );
                GUCEF::vector< UInt32 > cells;
                cells.reserve( field.tetrahedra.size() );
                for ( size_t t=0; t<field.tetrahedra.size(); ++t )
                    cells.push_back( (UInt32) field.tetrahedra[ t ] );
                AddIntegerStream( m_binary, *entry, "tetrahedra", cells, 1 );
                AddFloatStream( m_binary, *entry, "tetraMatrices", field.tetraMatrices, 1 );
                AddFloatStream( m_binary, *entry, "hullRays", field.hullRays, 3 );
                AddFloatStream( m_binary, *entry, "sampleRadii", field.sampleRadii, 1 );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CGltfSceneWriter::WriteExtensions( void )
{GUCEF_TRACE;

    const bool hasLights = !m_scene.lights.empty();
    const bool hasShapes = !m_colliders.empty();
    const bool hasPhysicalMaterials = !m_scene.physicalMaterials.empty();
    const bool hasCarriage = m_carriage.HasChildren();
    if ( hasLights || hasShapes || hasPhysicalMaterials || hasCarriage )
    {
        m_writer.Key( "extensions" );
        m_writer.BeginObject();
        if ( hasLights )
        {
            m_extensionsUsed.insert( ExtLights );
            m_writer.Key( ExtLights );
            m_writer.BeginObject();
            m_writer.Key( "lights" );
            m_writer.BeginArray();
            for ( size_t l=0; l<m_scene.lights.size(); ++l )
            {
                const ASSETCONVERTER::CAssetLight& light = m_scene.lights[ l ];
                m_writer.BeginObject();
                if ( !light.name.IsNULLOrEmpty() )
                    m_writer.Member( "name", light.name );
                // glTF has no area light: a rect light is written as a spot over the half space, the sidecar keeps its type and size
                const bool isRect = ASSETCONVERTER::LIGHTTYPE_RECT == light.type;
                m_writer.Member( "type", isRect ? CORE::CString( "spot" ) : ASSETCONVERTER::ToString( light.type ) );
                m_writer.MemberFloatArray( "color", light.colour, 3 );
                m_writer.Member( "intensity", light.intensity );
                if ( light.range > 0.0f )
                    m_writer.Member( "range", light.range );
                if ( ASSETCONVERTER::LIGHTTYPE_SPOT == light.type || isRect )
                {
                    m_writer.Key( "spot" );
                    m_writer.BeginObject();
                    m_writer.Member( "innerConeAngle", isRect ? 0.0f : light.innerConeAngle );
                    m_writer.Member( "outerConeAngle", isRect ? 1.57079633f : light.outerConeAngle );
                    m_writer.EndObject();
                }
                m_writer.EndObject();
            }
            m_writer.EndArray();
            m_writer.EndObject();
        }
        if ( hasShapes )
        {
            m_extensionsUsed.insert( ExtPhysicsShape );
            m_writer.Key( ExtPhysicsShape );
            m_writer.BeginObject();
            m_writer.Key( "shapes" );
            m_writer.BeginArray();
            for ( size_t c=0; c<m_colliders.size(); ++c )
            {
                const ASSETCONVERTER::CAssetCollider& collider = m_scene.nodes[ m_colliders[ c ].owner ].colliders[ m_colliders[ c ].index ];
                ASSETCONVERTER::TColliderShape shape = collider.shape;
                if ( collider.IsMeshShape() && ( collider.meshIndex < 0 || (size_t) collider.meshIndex >= m_scene.meshes.size() ) )
                {
                    m_report.AddWarning( SourceName, collider.name, "the collider has no mesh: it is written as a box" );
                    shape = ASSETCONVERTER::COLLIDERSHAPE_BOX;
                }
                const CORE::CString typeName = ASSETCONVERTER::ToString( shape );
                m_writer.BeginObject();
                m_writer.Member( "type", typeName );
                m_writer.Key( typeName.C_String() );
                m_writer.BeginObject();
                switch ( shape )
                {
                    case ASSETCONVERTER::COLLIDERSHAPE_BOX :
                    {
                        const Float32 size[ 3 ] = { collider.halfExtents[ 0 ] * 2.0f, collider.halfExtents[ 1 ] * 2.0f, collider.halfExtents[ 2 ] * 2.0f };
                        m_writer.MemberFloatArray( "size", size, 3 );
                        break;
                    }
                    case ASSETCONVERTER::COLLIDERSHAPE_SPHERE :
                    {
                        m_writer.Member( "radius", collider.radius );
                        break;
                    }
                    case ASSETCONVERTER::COLLIDERSHAPE_CAPSULE :
                    case ASSETCONVERTER::COLLIDERSHAPE_CYLINDER :
                    {
                        m_writer.Member( "height", collider.height );
                        m_writer.Member( "radius", collider.radius );
                        break;
                    }
                    default :
                    {
                        m_writer.Member( "mesh", (Int32) collider.meshIndex );
                        break;
                    }
                }
                m_writer.EndObject();
                m_writer.EndObject();
            }
            m_writer.EndArray();
            m_writer.EndObject();
        }
        if ( hasPhysicalMaterials )
        {
            // the contact properties of the colliders; the density (kg/m3) and the surface type have no member in the extension
            m_extensionsUsed.insert( ExtPhysicsRigidBodies );
            m_writer.Key( ExtPhysicsRigidBodies );
            m_writer.BeginObject();
            m_writer.Key( "physicsMaterials" );
            m_writer.BeginArray();
            for ( size_t p=0; p<m_scene.physicalMaterials.size(); ++p )
            {
                const ASSETCONVERTER::CAssetPhysicalMaterial& material = m_scene.physicalMaterials[ p ];
                m_writer.BeginObject();
                if ( !material.name.IsNULLOrEmpty() )
                    m_writer.Member( "name", material.name );
                m_writer.Member( "staticFriction", material.staticFriction );
                m_writer.Member( "dynamicFriction", material.dynamicFriction );
                m_writer.Member( "restitution", material.restitution );
                m_writer.Member( "frictionCombine", material.frictionCombine );
                m_writer.Member( "restitutionCombine", material.restitutionCombine );
                m_writer.Key( "extras" );
                m_writer.BeginObject();
                m_writer.Member( "density", material.density );
                if ( !material.surfaceType.IsNULLOrEmpty() )
                    m_writer.Member( "surfaceType", material.surfaceType );
                if ( !material.source.IsNULLOrEmpty() )
                    m_writer.Member( "source", material.source );
                m_writer.EndObject();
                m_writer.EndObject();
            }
            m_writer.EndArray();
            m_writer.EndObject();
        }
        // the arrays of cloths, grooms and rig logics: the extension objects were made when the buffer was filled
        for ( CORE::CDataNode::const_iterator c = m_carriage.ConstBegin(); c != m_carriage.ConstEnd(); ++c )
        {
            m_extensionsUsed.insert( (*c)->GetName() );
            m_writer.MemberNode( (*c)->GetName().C_String(), *(*c) );
        }
        m_writer.EndObject();
    }

    if ( !m_extensionsUsed.empty() )
    {
        m_writer.Key( "extensionsUsed" );
        m_writer.BeginArray();
        CORE::CString::StringSet::const_iterator i = m_extensionsUsed.begin();
        while ( i != m_extensionsUsed.end() )
        {
            m_writer.String( *i );
            ++i;
        }
        m_writer.EndArray();
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GLTF */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

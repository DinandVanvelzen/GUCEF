/*
 *  assetcookerOGRENEXT: Asset converter plugin: the cooker for OgreNext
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

#include <math.h>
#include <algorithm>

#include "OgreVisibilityFlags.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CSCENEMATH_H
#include "AssetConverterLib_CSceneMath.h"
#define ASSETCONVERTERLIB_CSCENEMATH_H
#endif /* ASSETCONVERTERLIB_CSCENEMATH_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H
#include "assetcookerOGRECOMMON_CCookedAssetNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#include "assetcookerOGRECOMMON_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#include "assetcookerOGRENEXT_COgreNextCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H ? */

#include "assetcookerOGRENEXT_CSceneFormatWriter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/** The factor of the quadratic attenuation and the power scale: the 0.5 of the PBS counts within 1 cm of the light */
static const Float32 InverseSquareScale = 5000.0f;

/** The illuminance below which a light without a range counts no more */
static const Float32 NegligibleIlluminance = 0.002f;

static const Float32 LongestLightRange = 100000.0f;

/*-------------------------------------------------------------------------*/

namespace {

CORE::CString
FloatList( const Float32* values, UInt32 count )
{
    CORE::CString text = "[";
    for ( UInt32 i=0; i<count; ++i )
        text += ( 0 == i ? "" : ", " ) + CSceneFormatWriter::FormatFloat( values[ i ] );
    return text + "]";
}

CORE::CString
JoinEntries( const CORE::CString::StringVector& entries )
{
    CORE::CString text = "[";
    for ( size_t i=0; i<entries.size(); ++i )
        text += ( 0 == i ? "\n        " : ",\n        " ) + entries[ i ];
    return text + ( entries.empty() ? "]" : "\n    ]" );
}

}

/*-------------------------------------------------------------------------*/

CSceneFormatWriter::CSceneFormatWriter( const ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
    : m_scene( scene )
    , m_report( report )
    , m_itemMeshes()
    , m_excluded()
    , m_sceneExcluded()
    , m_environment()
    , m_hasEnvironment( false )
    , m_lights()
    , m_referencedMeshes( false )
    , m_resourcePath()
    , m_notMeshAssets()
    , m_materialNames()
    , m_prefab( GUCEF_NULL )
    , m_writingScene( false )
    , m_sceneNodes()
    , m_items()
    , m_lightEntries()
    , m_decalEntries()
    , m_references()
    , m_names()
    , m_skinNodeNames()
    , m_decalNames()
    , m_decals()
    , m_decalArrays( GUCEF_NULL )
    , m_sceneNodeOfNode()
    , m_usedNames()
    , m_instances()
    , m_prefabInstanceBatches()
    , m_prefabInstanceNodes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CSceneFormatWriter::FormatFloat( Float32 value )
{GUCEF_TRACE;

    if ( value != value )
        return "\"nan\"";
    if ( value - value != 0.0f )
        return value > 0.0f ? "\"inf\"" : "\"-inf\"";
    CORE::CString text = ASSETCONVERTER::CCanonicalJson::FormatFloat32( value );
    if ( text.HasChar( '.' ) < 0 && text.HasChar( 'e' ) < 0 )
        text += ".0";
    return text;
}

/*-------------------------------------------------------------------------*/

void
CSceneFormatWriter::SetItem( UInt32 node, const CORE::CString& meshName, bool skinned )
{GUCEF_TRACE;

    SItem& item = m_itemMeshes[ node ];
    item.mesh = meshName;
    item.skinned = skinned;
}

/*-------------------------------------------------------------------------*/

void
CSceneFormatWriter::Exclude( UInt32 node )
{GUCEF_TRACE;

    m_excluded.insert( node );
}

/*-------------------------------------------------------------------------*/

void
CSceneFormatWriter::ExcludeFromScene( UInt32 node )
{GUCEF_TRACE;

    m_sceneExcluded.insert( node );
}

/*-------------------------------------------------------------------------*/

void
CSceneFormatWriter::SetEnvironment( const ASSETCONVERTER::CAssetEnvironment& environment )
{GUCEF_TRACE;

    m_environment = environment;
    m_hasEnvironment = !environment.IsEmpty();
}

/*-------------------------------------------------------------------------*/

void
CSceneFormatWriter::SetLights( const GUCEF::vector< ASSETCONVERTER::CAssetLight >& lights )
{GUCEF_TRACE;

    m_lights = lights;
}

/*-------------------------------------------------------------------------*/

void
CSceneFormatWriter::SetReferencedMeshes( const CORE::CString& resourcePath, const CORE::CString::StringVector& notMeshAssets )
{GUCEF_TRACE;

    m_referencedMeshes = true;
    m_resourcePath = resourcePath;
    m_notMeshAssets = notMeshAssets;
}

/*-------------------------------------------------------------------------*/

void
CSceneFormatWriter::SetMaterialNames( const CORE::CString::StringVector& materialNames )
{GUCEF_TRACE;

    m_materialNames = materialNames;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CSceneFormatWriter::GetReferences( void ) const
{GUCEF_TRACE;

    return m_references;
}

/*-------------------------------------------------------------------------*/

const CSceneFormatWriter::TNameMap&
CSceneFormatWriter::GetNodeNames( void ) const
{GUCEF_TRACE;

    return m_names;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSceneFormatWriter::GetSkinNodeName( UInt32 node ) const
{GUCEF_TRACE;

    TNameMap::const_iterator i = m_skinNodeNames.find( node );
    return i != m_skinNodeNames.end() ? (*i).second : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSceneFormatWriter::GetReferencedMeshAsset( UInt32 node ) const
{GUCEF_TRACE;

    if ( !m_referencedMeshes || node >= m_scene.m_nodes.size() )
        return CORE::CString::Empty;
    const ASSETCONVERTER::CAssetNode& source = m_scene.m_nodes[ node ];
    if ( source.prefabInstance.IsNULLOrEmpty() || source.mesh >= 0 || m_itemMeshes.find( node ) != m_itemMeshes.end() )
        return CORE::CString::Empty;
    for ( size_t i=0; i<m_notMeshAssets.size(); ++i )
        if ( m_notMeshAssets[ i ] == source.prefabInstance )
            return CORE::CString::Empty;
    return source.prefabInstance;
}

/*-------------------------------------------------------------------------*/

void
CSceneFormatWriter::SetDecals( const ASSETCONVERTER::CAssetDecal::TDecalVector& decals, const CDecalArrayCook& arrays )
{GUCEF_TRACE;

    m_decals = decals;
    m_decalArrays = &arrays;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSceneFormatWriter::GetDecalName( UInt32 node ) const
{GUCEF_TRACE;

    TNameMap::const_iterator i = m_decalNames.find( node );
    return i != m_decalNames.end() ? (*i).second : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CSceneFormatWriter::AddInstances( const CInstances& instances )
{GUCEF_TRACE;

    m_instances.push_back( instances );
}

/*-------------------------------------------------------------------------*/

void
CSceneFormatWriter::GetPrefabInstances( TInstancesVector& batches, GUCEF::vector< CORE::CString::StringVector >& nodeNames ) const
{GUCEF_TRACE;

    batches.clear();
    for ( size_t i=0; i<m_prefabInstanceBatches.size(); ++i )
        batches.push_back( m_instances[ m_prefabInstanceBatches[ i ] ] );
    nodeNames = m_prefabInstanceNodes;
}

/*-------------------------------------------------------------------------*/

void
CSceneFormatWriter::WriteInstances( UInt32 node, UInt32 sceneNode )
{GUCEF_TRACE;

    static const UInt32 FloatsPerInstance = ASSETCONVERTER::CAssetInstanceBatch::FloatsPerInstance;
    for ( size_t b=0; b<m_instances.size(); ++b )
    {
        const CInstances& batch = m_instances[ b ];
        if ( batch.node != node )
            continue;
        CORE::CString::StringVector nodeNames;
        const size_t count = batch.transforms.size() / FloatsPerInstance;
        for ( size_t i=0; i<count; ++i )
        {
            const Float32* values = &batch.transforms[ i * FloatsPerInstance ];
            MATH::TFloat32Transform3D transform;
            transform.position = MATH::TFloat32Vector3D( values[ 0 ], values[ 1 ], values[ 2 ] );
            transform.rotation.x = values[ 3 ];
            transform.rotation.y = values[ 4 ];
            transform.rotation.z = values[ 5 ];
            transform.rotation.w = values[ 6 ];
            transform.scale = MATH::TFloat32Vector3D( values[ 7 ], values[ 8 ], values[ 9 ] );
            const CORE::CString name = OGRECOMMON::COutputNames::MakeUnique( batch.namePrefix + CORE::UInt32ToString( (UInt32) i ), CORE::CString::Empty, m_usedNames );
            const UInt32 instanceNode = AddSceneNode( name, sceneNode, transform );
            nodeNames.push_back( name );
            if ( batch.meshName.IsNULLOrEmpty() )
                continue;

            CORE::CString text = "{\"mesh\": " + ASSETCONVERTER::CCanonicalJson::QuoteString( batch.meshName ) +
                                 ", \"movable_object\": {\"name\": " + ASSETCONVERTER::CCanonicalJson::QuoteString( name ) + ", \"parent_node_id\": " + CORE::UInt32ToString( instanceNode );
            if ( batch.renderingDistance > 0.0f )
                text += ", \"rendering_distance\": " + FormatFloat( batch.renderingDistance );
            if ( !batch.castShadows )
                text += ", \"visibility_flags\": " + CORE::UInt32ToString( Ogre::VisibilityFlags::RESERVED_VISIBILITY_FLAGS | Ogre::VisibilityFlags::LAYER_VISIBILITY );
            text += "}";
            if ( !batch.datablocks.empty() )
            {
                // the importer takes the entries of the submeshes the item has; an entry without members changes nothing
                text += ", \"sub_items\": [";
                for ( size_t d=0; d<batch.datablocks.size(); ++d )
                {
                    text += 0 == d ? "" : ", ";
                    text += batch.datablocks[ d ].IsNULLOrEmpty() ? CORE::CString( "{}" ) : "{\"renderable\": {\"datablock\": " + ASSETCONVERTER::CCanonicalJson::QuoteString( batch.datablocks[ d ] ) + "}}";
                }
                text += "]";
            }
            m_items.push_back( text + "}" );
            AddReference( batch.meshName );
        }
        if ( !batch.prefabScene.IsNULLOrEmpty() )
        {
            m_prefabInstanceBatches.push_back( b );
            m_prefabInstanceNodes.push_back( nodeNames );
        }
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSceneFormatWriter::GetName( UInt32 node )
{GUCEF_TRACE;

    TNameMap::const_iterator known = m_names.find( node );
    if ( known != m_names.end() )
        return (*known).second;
    const CORE::CString base = m_scene.m_nodes[ node ].name.IsNULLOrEmpty() ? "node" + CORE::UInt32ToString( node ) : m_scene.m_nodes[ node ].name;
    const CORE::CString name = OGRECOMMON::COutputNames::MakeUnique( base, CORE::CString::Empty, m_usedNames );
    m_names[ node ] = name;
    return name;
}

/*-------------------------------------------------------------------------*/

void
CSceneFormatWriter::AddReference( const CORE::CString& meshName )
{GUCEF_TRACE;

    if ( std::find( m_references.begin(), m_references.end(), meshName ) == m_references.end() )
        m_references.push_back( meshName );
}

/*-------------------------------------------------------------------------*/

UInt32
CSceneFormatWriter::AddSceneNode( const CORE::CString& name, UInt32 parentIndex, const MATH::TFloat32Transform3D& transform )
{GUCEF_TRACE;

    const Float32 position[ 3 ] = { transform.position.x, transform.position.y, transform.position.z };
    const Float32 rotation[ 4 ] = { transform.rotation.w, transform.rotation.x, transform.rotation.y, transform.rotation.z };
    const Float32 scale[ 3 ] = { transform.scale.x, transform.scale.y, transform.scale.z };
    m_sceneNodes.push_back( "{\"node\": {\"parent_id\": " + CORE::UInt32ToString( parentIndex ) + ", \"name\": " + ASSETCONVERTER::CCanonicalJson::QuoteString( name ) +
                            ", \"position\": " + FloatList( position, 3 ) + ", \"rotation\": " + FloatList( rotation, 4 ) + ", \"scale\": " + FloatList( scale, 3 ) + "}}" );
    return (UInt32) m_sceneNodes.size() - 1;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSceneFormatWriter::MovableObjectText( const CORE::CString& name, UInt32 sceneNode, UInt32 node, const CORE::CString& members ) const
{GUCEF_TRACE;

    CORE::CString text = "\"movable_object\": {\"name\": " + ASSETCONVERTER::CCanonicalJson::QuoteString( name ) + ", \"parent_node_id\": " + CORE::UInt32ToString( sceneNode );
    const CORE::CDataNode& extras = m_scene.m_nodes[ node ].extras;
    const bool castShadows = !extras.IsAttribute( "castShadows" ) || extras.GetAttributeValue( "castShadows" ).AsBool( true );
    const bool visible = !extras.IsAttribute( "visible" ) || extras.GetAttributeValue( "visible" ).AsBool( true );
    if ( !castShadows || !visible )
    {
        // the importer takes the flags as they are
        const UInt32 flags = Ogre::VisibilityFlags::RESERVED_VISIBILITY_FLAGS |
                             ( visible ? Ogre::VisibilityFlags::LAYER_VISIBILITY : 0 ) | ( castShadows ? Ogre::VisibilityFlags::LAYER_SHADOW_CASTER : 0 );
        text += ", \"visibility_flags\": " + CORE::UInt32ToString( flags );
    }
    return text + members + "}";
}

/*-------------------------------------------------------------------------*/

void
CSceneFormatWriter::WriteItem( UInt32 node, UInt32 sceneNode, const CORE::CString& meshName )
{GUCEF_TRACE;

    CORE::CString text = "{\"mesh\": " + ASSETCONVERTER::CCanonicalJson::QuoteString( meshName ) + ", " + MovableObjectText( GetName( node ), sceneNode, node );

    // the material overrides of a prefab instance on this node, one per submesh
    CORE::CString::StringVector overrides;
    if ( GUCEF_NULL != m_prefab )
    {
        for ( size_t i=0; i<m_prefab->instances.size(); ++i )
        {
            if ( m_prefab->instances[ i ].node != node )
                continue;
            CORE::CString::StringVector names;
            m_prefab->instances[ i ].overrides.GetValuesOfChildByName( "materials", names );
            for ( size_t n=0; n<names.size(); ++n )
            {
                CORE::CString datablockName = names[ n ];
                for ( size_t m=0; m<m_scene.m_materials.size() && m<m_materialNames.size(); ++m )
                    if ( m_scene.m_materials[ m ].m_name == names[ n ] )
                        datablockName = m_materialNames[ m ];
                overrides.push_back( datablockName );
            }
        }
    }
    if ( !overrides.empty() )
    {
        text += ", \"sub_items\": [";
        for ( size_t i=0; i<overrides.size(); ++i )
            text += ( 0 == i ? "" : ", " ) + CORE::CString( "{\"renderable\": {\"datablock\": " ) + ASSETCONVERTER::CCanonicalJson::QuoteString( overrides[ i ] ) + "}}";
        text += "]";
    }
    m_items.push_back( text + "}" );
    AddReference( meshName );
}

/*-------------------------------------------------------------------------*/

void
CSceneFormatWriter::WriteLight( UInt32 node, UInt32 sceneNode )
{GUCEF_TRACE;

    const Int32 index = m_scene.m_nodes[ node ].light;
    if ( index < 0 || (size_t) index >= m_scene.m_lights.size() )
        return;
    const ASSETCONVERTER::CAssetLight& light = m_lights.size() == m_scene.m_lights.size() ? m_lights[ index ] : m_scene.m_lights[ index ];

    const bool relative = m_hasEnvironment && m_environment.lightingUnits.Equals( "relative", false );
    Float32 power = relative ? light.intensity * MATH::CTMathConstants< Float32 >::Pi() : light.intensity;
    const Float32 colour[ 4 ] = { light.colour[ 0 ], light.colour[ 1 ], light.colour[ 2 ], 1.0f };

    const char* type = "point";
    if ( ASSETCONVERTER::LIGHTTYPE_DIRECTIONAL == light.type )
        type = "directional";
    else
    if ( ASSETCONVERTER::LIGHTTYPE_SPOT == light.type )
        type = "spotlight";
    else
    if ( ASSETCONVERTER::LIGHTTYPE_RECT == light.type )
        type = "area_ltc";

    CORE::CString attenuation;
    if ( ASSETCONVERTER::LIGHTTYPE_DIRECTIONAL != light.type )
    {
        Float32 range = light.range;
        if ( !( range > 0.0f ) )
        {
            const Float32 brightest = std::max( colour[ 0 ], std::max( colour[ 1 ], colour[ 2 ] ) ) * power;
            range = brightest > 0.0f ? (Float32) sqrt( brightest / NegligibleIlluminance ) : 1.0f;
            range = std::min( std::max( range, 1.0f ), LongestLightRange );
        }
        const Float32 values[ 4 ] = { range, 1.0f, 0.0f, InverseSquareScale };
        attenuation = ", \"attenuation\": " + FloatList( values, 4 );
        power *= InverseSquareScale;
    }

    CORE::CString text = "{" + MovableObjectText( GetName( node ), sceneNode, node ) + ", \"type\": \"" + type + "\", \"diffuse\": " + FloatList( colour, 4 ) +
                         ", \"specular\": " + FloatList( colour, 4 ) + ", \"power\": " + FormatFloat( power ) + attenuation;
    if ( ASSETCONVERTER::LIGHTTYPE_SPOT == light.type )
    {
        // full angles, the falloff between them and the near clip of its shadow
        const Float32 spot[ 4 ] = { 2.0f * light.innerConeAngle, 2.0f * light.outerConeAngle, 1.0f, 0.1f };
        text += ", \"spot\": " + FloatList( spot, 4 );
    }
    if ( ASSETCONVERTER::LIGHTTYPE_RECT == light.type )
    {
        const Float32 size[ 2 ] = { light.sourceWidth, light.sourceHeight };
        text += ", \"rect_size\": " + FloatList( size, 2 );
    }
    m_lightEntries.push_back( text + "}" );
}

/*-------------------------------------------------------------------------*/

void
CSceneFormatWriter::WriteDecal( UInt32 node, UInt32 sceneNode )
{GUCEF_TRACE;

    const Int32 index = m_scene.m_nodes[ node ].decal;
    if ( GUCEF_NULL == m_decalArrays || index < 0 || (size_t) index >= m_decals.size() )
        return;
    const CDecalArrayCook::CPlacement* placement = m_decalArrays->GetPlacement( (size_t) index, node );
    if ( GUCEF_NULL == placement )
        return;

    // the decal shines down its Y axis with the texture along X and Z, that of the asset along -Z with the texture along X and -Y
    const ASSETCONVERTER::CAssetDecal& decal = m_decals[ (size_t) index ];
    static const Float32 HalfRoot = 0.70710678f;
    MATH::TFloat32Transform3D transform;
    transform.position = MATH::TFloat32Vector3D( decal.offset[ 0 ], decal.offset[ 1 ], -decal.offset[ 2 ] );
    transform.rotation.w = HalfRoot;
    transform.rotation.x = HalfRoot;
    transform.rotation.y = 0.0f;
    transform.rotation.z = 0.0f;
    transform.scale = MATH::TFloat32Vector3D( decal.size[ 0 ], decal.size[ 2 ], decal.size[ 1 ] );
    const CORE::CString name = OGRECOMMON::COutputNames::MakeUnique( GetName( node ) + ".decal", CORE::CString::Empty, m_usedNames );
    m_decalNames[ node ] = name;

    CORE::CString members = ", \"render_queue\": " + CORE::UInt32ToString( placement->GetOrder() );
    if ( decal.drawDistance > 0.0f )
        members += ", \"rendering_distance\": " + FormatFloat( decal.drawDistance );
    CORE::CString text = "{" + MovableObjectText( name, AddSceneNode( name, sceneNode, transform ), node, members );
    static const char* const slots[ CDecalArrayCook::ARRAY_COUNT ] = { "diffuse_raw", "normal_raw", "emissive_raw" };
    for ( UInt32 k=0; k<CDecalArrayCook::ARRAY_COUNT; ++k )
    {
        const CDecalArrayCook::EArray kind = (CDecalArrayCook::EArray) k;
        if ( !m_decalArrays->GetFile( kind ).IsNULLOrEmpty() )
            text += CORE::CString( ", \"" ) + slots[ k ] + "\": [" + ASSETCONVERTER::CCanonicalJson::QuoteString( m_decalArrays->GetFile( kind ) ) + ", " + CORE::UInt32ToString( placement->GetSlice( kind ) ) + "]";
    }
    m_decalEntries.push_back( text + "}" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSceneFormatWriter::SceneSettingsText( void ) const
{GUCEF_TRACE;

    CORE::CString text;
    if ( m_writingScene && m_hasEnvironment && m_environment.hasAmbient )
    {
        // the same light from above and below, then the up axis and the scale of the environment map. The PBS divides an ambient
        // light of one colour by pi: a white surface shows the ambient colour of the environment
        const Float32 pi = MATH::CTMathConstants< Float32 >::Pi();
        const Float32 ambient[ 4 ] = { m_environment.ambientColour[ 0 ] * pi, m_environment.ambientColour[ 1 ] * pi, m_environment.ambientColour[ 2 ] * pi, 1.0f };
        const Float32 up[ 3 ] = { 0.0f, 1.0f, 0.0f };
        text = "\"ambient\": [" + FloatList( ambient, 4 ) + ", " + FloatList( ambient, 4 ) + ", " + FloatList( up, 3 ) + ", 1.0]";
    }
    if ( !m_decalEntries.empty() )
    {
        static const char* const slots[ CDecalArrayCook::ARRAY_COUNT ] = { "decals_diffuse_raw", "decals_normals_raw", "decals_emissive_raw" };
        for ( UInt32 k=0; k<CDecalArrayCook::ARRAY_COUNT; ++k )
        {
            const CORE::CString& file = m_decalArrays->GetFile( (CDecalArrayCook::EArray) k );
            if ( !file.IsNULLOrEmpty() )
                text += CORE::CString( text.IsNULLOrEmpty() ? "\"" : ", \"" ) + slots[ k ] + "\": " + ASSETCONVERTER::CCanonicalJson::QuoteString( file );
        }
    }
    return text;
}

/*-------------------------------------------------------------------------*/

void
CSceneFormatWriter::WriteNode( UInt32 node, UInt32 parentIndex )
{GUCEF_TRACE;

    if ( node >= m_scene.m_nodes.size() || m_excluded.find( node ) != m_excluded.end() )
        return;
    if ( m_writingScene && m_sceneExcluded.find( node ) != m_sceneExcluded.end() )
        return;
    const ASSETCONVERTER::CAssetNode& source = m_scene.m_nodes[ node ];
    const UInt32 sceneNode = AddSceneNode( GetName( node ), parentIndex, source.transform );
    m_sceneNodeOfNode[ node ] = sceneNode;

    TItemMap::const_iterator item = m_itemMeshes.find( node );
    if ( item != m_itemMeshes.end() && !(*item).second.skinned )
    {
        WriteItem( node, sceneNode, (*item).second.mesh );
    }
    else
    if ( item == m_itemMeshes.end() )
    {
        const CORE::CString asset = GetReferencedMeshAsset( node );
        if ( !asset.IsNULLOrEmpty() )
        {
            const CORE::CString meshName = OGRECOMMON::CCookedAssetNames::MeshOf( m_resourcePath, asset, CORE::CString::Empty );
            if ( !meshName.IsNULLOrEmpty() )
                WriteItem( node, sceneNode, meshName );
        }
    }
    WriteLight( node, sceneNode );
    WriteDecal( node, sceneNode );
    WriteInstances( node, sceneNode );
    for ( size_t c=0; c<source.children.size(); ++c )
        WriteNode( source.children[ c ], sceneNode );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSceneFormatWriter::Write( const TUInt32Vector& roots, const ASSETCONVERTER::CAssetPrefab* prefab, Int32 spaceRoot )
{GUCEF_TRACE;

    m_prefab = prefab;
    m_writingScene = spaceRoot < 0;
    m_sceneNodes.clear();
    m_items.clear();
    m_lightEntries.clear();
    m_decalEntries.clear();
    m_references.clear();
    m_names.clear();
    m_skinNodeNames.clear();
    m_decalNames.clear();
    m_sceneNodeOfNode.clear();
    m_usedNames.clear();
    m_prefabInstanceBatches.clear();
    m_prefabInstanceNodes.clear();

    m_sceneNodes.push_back( "{\"is_root_node\": true, \"node\": {}}" );
    for ( size_t r=0; r<roots.size(); ++r )
        WriteNode( roots[ r ], 0 );

    // skinned meshes are drawn in the space of the scene: their items hang below a node that undoes the space of the root
    MATH::TFloat32Matrix4D space;
    if ( spaceRoot >= 0 && (size_t) spaceRoot < m_scene.m_nodes.size() )
        space = ASSETCONVERTER::CSceneMath::Inverse( ASSETCONVERTER::CSceneMath::GetWorld( m_scene, m_scene.m_nodes[ spaceRoot ].parent ) );
    const MATH::TFloat32Transform3D spaceTransform = ASSETCONVERTER::CSceneMath::Decompose( space );
    for ( TItemMap::const_iterator i = m_itemMeshes.begin(); i != m_itemMeshes.end(); ++i )
    {
        if ( !(*i).second.skinned || m_sceneNodeOfNode.find( (*i).first ) == m_sceneNodeOfNode.end() )
            continue;
        const CORE::CString holder = OGRECOMMON::COutputNames::MakeUnique( GetName( (*i).first ) + ".skin", CORE::CString::Empty, m_usedNames );
        m_skinNodeNames[ (*i).first ] = holder;
        WriteItem( (*i).first, AddSceneNode( holder, 0, spaceTransform ), (*i).second.mesh );
    }

    CORE::CString text = "{\n    \"version\": 1,\n    \"use_binary_floating_point\": false,\n    \"scene_nodes\": " + JoinEntries( m_sceneNodes );
    if ( !m_items.empty() )
        text += ",\n    \"items\": " + JoinEntries( m_items );
    if ( !m_lightEntries.empty() )
        text += ",\n    \"lights\": " + JoinEntries( m_lightEntries );
    if ( !m_decalEntries.empty() )
        text += ",\n    \"decals\": " + JoinEntries( m_decalEntries );
    const CORE::CString settings = SceneSettingsText();
    if ( !settings.IsNULLOrEmpty() )
        text += ",\n    \"scene\": {" + settings + "}";
    text += "\n}\n";
    m_prefab = GUCEF_NULL;
    m_writingScene = false;
    return text;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

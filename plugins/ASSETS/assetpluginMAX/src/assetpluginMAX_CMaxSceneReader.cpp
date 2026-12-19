/*
 *  assetpluginMAX: the scene of a 3ds Max file read into the intermediate model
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

#ifndef GUCEF_MATH_CCOORDINATESYSTEM_H
#include "gucefMATH_CCoordinateSystem.h"
#define GUCEF_MATH_CCOORDINATESYSTEM_H
#endif /* GUCEF_MATH_CCOORDINATESYSTEM_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXPOLYREADER_H
#include "assetpluginMAX_CMaxPolyReader.h"
#define GUCEF_ASSETPLUGIN_MAX_CMAXPOLYREADER_H
#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXPOLYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXMESHBUILDER_H
#include "assetpluginMAX_CMaxMeshBuilder.h"
#define GUCEF_ASSETPLUGIN_MAX_CMAXMESHBUILDER_H
#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXMESHBUILDER_H ? */

#include "assetpluginMAX_Ids.h"

#include "assetpluginMAX_CMaxSceneReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "max";

/** The system unit of 3ds Max when the file does not say otherwise: one inch */
static const Float64 InchesPerMetre = 39.37007874015748;

static const UInt32 MaxDerivedObjectDepth = 8;

}

/*-------------------------------------------------------------------------*/

CMaxSceneReader::CMaxSceneReader( const CORE::CString& vfsPath                  ,
                                  ASSETCONVERTER::CAssetPackContext& context    ,
                                  ASSETCONVERTER::CAssetScene& scene            ,
                                  ASSETCONVERTER::CConversionReport& report     )
    : m_vfsPath( vfsPath )
    , m_context( context )
    , m_scene( scene )
    , m_report( report )
    , m_file()
    , m_model()
    , m_assets()
    , m_meshes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMaxSceneReader::~CMaxSceneReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMaxSceneReader::Read( void )
{GUCEF_TRACE;

    CORE::CString error;
    if ( !m_file.Open( m_vfsPath, error ) )
    {
        m_report.AddError( SourceName, m_vfsPath, error );
        return false;
    }
    CORE::CDynamicBuffer sceneStream;
    CORE::CDynamicBuffer classStream;
    if ( !m_file.LoadStream( CMaxFile::StreamScene, sceneStream ) || !m_file.LoadStream( CMaxFile::StreamClassDirectory, classStream ) )
    {
        m_report.AddError( SourceName, m_vfsPath, "the compound file has no Scene and ClassDirectory3 stream: it is not a 3ds Max scene" );
        return false;
    }
    if ( !m_model.Load( classStream, sceneStream, error ) )
    {
        m_report.AddError( SourceName, m_vfsPath, error );
        return false;
    }
    CORE::CDynamicBuffer assetStream;
    if ( m_file.LoadStream( CMaxFile::StreamAssetMetaData, assetStream ) )
    {
        if ( !m_assets.Load( assetStream ) )
            m_report.AddWarning( SourceName, m_vfsPath, "the stream FileAssetMetaData3 ends inside a record: the textures of the records after it are not found" );
    }
    else
    {
        m_report.AddWarning( SourceName, m_vfsPath, "the file has no FileAssetMetaData3 stream: its bitmaps have no file" );
    }

    ReadFacts();
    ReadNodes();

    m_report.AddInfo( SourceName, m_vfsPath, "read " + CORE::UInt32ToString( (UInt32) m_scene.nodes.size() ) + " nodes, " + CORE::UInt32ToString( (UInt32) m_scene.meshes.size() ) + " meshes, " +
                      CORE::UInt32ToString( (UInt32) m_scene.materials.size() ) + " materials, " + CORE::UInt32ToString( (UInt32) m_scene.textures.size() ) + " textures" );
    m_report.AddSkipped( SourceName, m_vfsPath, "the streams Config, VideoPostQueue, SaveConfigData, ClassData, DllDirectory, ScriptedCustAttribDefs and the summaries hold render, viewport and plug-in settings: they are not part of the model" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMaxSceneReader::ReadFacts( void )
{GUCEF_TRACE;

    if ( m_scene.provenance.sourceFormat.IsNULLOrEmpty() )
        m_scene.provenance.sourceFormat = "max";
    if ( m_scene.name.IsNULLOrEmpty() )
        m_scene.name = ASSETCONVERTER::CVfsPaths::StemOf( m_vfsPath );

    // right is +X, up is +Z and forward is +Y; the unit is an inch unless the file says otherwise, which is not read
    m_scene.coordinateSystem = MATH::CCoordinateSystem( MATH::SIGNEDAXIS_POSITIVE_X, MATH::SIGNEDAXIS_POSITIVE_Z, MATH::SIGNEDAXIS_POSITIVE_Y, InchesPerMetre );
    m_report.AddApproximation( SourceName, m_vfsPath, "the system unit of the scene is not read from the file: one unit is taken as one inch, the default of 3ds Max" );

    CORE::CDataNode* facts = m_scene.extras.AddChild( "max", GUCEF_DATATYPE_OBJECT );
    facts->SetAttribute( "objects", m_model.GetObjectCount() );
    facts->SetAttribute( "classes", m_model.GetClassCount() );
    facts->SetAttribute( "assetRecords", m_assets.GetRecordCount() );
}

/*-------------------------------------------------------------------------*/

bool
CMaxSceneReader::IsNode( Int32 object ) const
{GUCEF_TRACE;

    return m_model.IsObjectOfFamily( object, SuperClassNode, ClassNodeA );
}

/*-------------------------------------------------------------------------*/

void
CMaxSceneReader::ReadNodes( void )
{GUCEF_TRACE;

    // the parent of a node is the object index in the chunk 0x0960; the root of the scene is not a node
    const UInt32 count = m_model.GetObjectCount();
    TChildMap children;
    TObjectVector roots;
    for ( UInt32 o=0; o<count; ++o )
    {
        if ( !IsNode( (Int32) o ) )
            continue;
        UInt32 parent = 0xFFFFFFFF;
        const Int32 chunk = m_model.FindObjectChunk( o, ChunkNodeParent );
        if ( chunk >= 0 )
            m_model.GetTree().ReadUInt32( (UInt32) chunk, 0, parent );
        if ( parent < count && parent != o && IsNode( (Int32) parent ) )
            children[ parent ].push_back( o );
        else
            roots.push_back( o );
    }

    CMaxControllerReader controllers( m_model, m_report );
    CMaxMaterialReader materials( m_model, m_assets, m_vfsPath, m_context, m_scene, m_report );
    GUCEF::vector< bool > visited( count, false );
    for ( size_t r=0; r<roots.size(); ++r )
        ReadNode( roots[ r ], -1, children, controllers, materials, visited );

    for ( UInt32 o=0; o<count; ++o )
        if ( IsNode( (Int32) o ) && !visited[ o ] )
            m_report.AddWarning( SourceName, m_vfsPath, "the node object " + CORE::UInt32ToString( o ) + " is not reachable from the root of the scene (its parents form a loop): it is left out" );
}

/*-------------------------------------------------------------------------*/

void
CMaxSceneReader::ReadNode( UInt32 object, Int32 parent, const TChildMap& children, CMaxControllerReader& controllers, CMaxMaterialReader& materials, GUCEF::vector< bool >& visited )
{GUCEF_TRACE;

    if ( visited[ object ] )
        return;
    visited[ object ] = true;

    CORE::CString name;
    const Int32 nameChunk = m_model.FindObjectChunk( object, ChunkNodeName );
    if ( nameChunk >= 0 )
        name = m_model.GetTree().ReadUtf16String( (UInt32) nameChunk );
    if ( name.IsNULLOrEmpty() )
        name = "node" + CORE::UInt32ToString( object );

    const UInt32 index = m_scene.AddNode( name, parent );
    MATH::TFloat32Transform3D transform;
    controllers.ReadNodeTransform( object, name, transform );
    m_scene.nodes[ index ].transform = transform;
    ReadGeometry( object, (Int32) index, name, controllers, materials );

    TChildMap::const_iterator found = children.find( object );
    if ( found != children.end() )
        for ( size_t c=0; c<(*found).second.size(); ++c )
            ReadNode( (*found).second[ c ], (Int32) index, children, controllers, materials, visited );
}

/*-------------------------------------------------------------------------*/

Int32
CMaxSceneReader::FindEditablePoly( Int32 object, UInt32 depth, CORE::CString::StringVector& skipped ) const
{GUCEF_TRACE;

    if ( object < 0 || depth > MaxDerivedObjectDepth )
        return -1;
    const CMaxClass* objectClass = m_model.GetObjectClass( (UInt32) object );
    if ( GUCEF_NULL == objectClass )
        return -1;
    if ( objectClass->Is( SuperClassGeometry, ClassEditablePolyA, ClassEditablePolyB ) )
        return object;

    // a derived object: the base object and the modifiers on it are among its references
    CMaxScene::TReferenceVector references;
    m_model.GetReferences( (UInt32) object, references );
    Int32 found = -1;
    for ( size_t r=0; r<references.size() && found < 0; ++r )
        found = FindEditablePoly( references[ r ], depth + 1, skipped );
    if ( found >= 0 )
    {
        for ( size_t r=0; r<references.size(); ++r )
        {
            const CMaxClass* referenced = references[ r ] >= 0 ? m_model.GetObjectClass( (UInt32) references[ r ] ) : GUCEF_NULL;
            if ( GUCEF_NULL != referenced && SuperClassModifier == referenced->superClassId )
                skipped.push_back( referenced->name );
        }
    }
    return found;
}

/*-------------------------------------------------------------------------*/

void
CMaxSceneReader::ReadGeometry( UInt32 object, Int32 assetNode, const CORE::CString& nodeName, CMaxControllerReader& controllers, CMaxMaterialReader& materials )
{GUCEF_TRACE;

    const Int32 geometryObject = m_model.GetReference( object, NodeSlotObject );
    if ( geometryObject < 0 )
        return;
    const CMaxClass* geometryClass = m_model.GetObjectClass( (UInt32) geometryObject );
    const CORE::CString className = GUCEF_NULL != geometryClass ? geometryClass->name : CORE::CString( "unknown" );

    CORE::CString::StringVector modifiers;
    const Int32 poly = FindEditablePoly( geometryObject, 0, modifiers );
    if ( poly < 0 )
    {
        const UInt32 superClass = GUCEF_NULL != geometryClass ? geometryClass->superClassId : 0;
        if ( GUCEF_NULL != geometryClass && geometryClass->IsOfFamily( SuperClassGeometry, ClassEditableMeshA ) )
            m_report.AddSkipped( SourceName, nodeName, "the Editable Mesh is not converted: the chunk layout of its mesh is not verified against a file" );
        else if ( SuperClassGeometry == superClass )
            m_report.AddSkipped( SourceName, nodeName, "the geometry of the class \"" + className + "\" is not converted: only the Editable Poly is" );
        else if ( SuperClassCamera == superClass || SuperClassLight == superClass || SuperClassShape == superClass )
            m_report.AddSkipped( SourceName, nodeName, "the object of the class \"" + className + "\" (a camera, a light or a shape) is not converted" );
        else if ( SuperClassHelper != superClass )
            m_report.AddSkipped( SourceName, nodeName, "the object of the class \"" + className + "\" is not converted" );
        return;
    }
    for ( size_t m=0; m<modifiers.size(); ++m )
        m_report.AddSkipped( SourceName, nodeName, "the modifier \"" + modifiers[ m ] + "\" is not evaluated: the base object is converted" );

    // the material and the object offset decide the mesh: a mesh is shared by the nodes that have the same object and material
    const Int32 materialObject = m_model.GetReference( object, NodeSlotMaterial );
    MATH::TFloat32Transform3D offset;
    const bool hasOffset = controllers.ReadObjectOffset( object, nodeName, offset );
    const CORE::CString key = CORE::Int32ToString( poly ) + "|" + CORE::Int32ToString( materialObject ) + ( hasOffset ? "|" + CORE::UInt32ToString( object ) : CORE::CString::Empty );
    TMeshMap::const_iterator known = m_meshes.find( key );
    if ( known != m_meshes.end() )
    {
        m_scene.nodes[ assetNode ].mesh = (*known).second;
        return;
    }

    CMaxGeometry geometry;
    CORE::CString problem;
    CORE::CString::StringVector notes;
    CMaxPolyReader reader( m_model );
    if ( !reader.Read( (UInt32) poly, geometry, problem, notes ) )
    {
        m_report.AddWarning( SourceName, nodeName, "the geometry is not converted: " + problem );
        return;
    }
    for ( size_t n=0; n<notes.size(); ++n )
        m_report.AddWarning( SourceName, nodeName, notes[ n ] );

    CMaxMeshBuilder::TInt32Vector materialIds;
    CMaxMeshBuilder::TInt32Vector materialIndices;
    materials.ReadNodeMaterial( materialObject, materialIds, materialIndices );

    CMaxMeshBuilder builder( m_report );
    ASSETCONVERTER::CAssetMesh mesh;
    if ( !builder.Build( geometry, materialIds, materialIndices, hasOffset ? &offset : GUCEF_NULL, nodeName, mesh ) )
    {
        m_report.AddWarning( SourceName, nodeName, "the geometry has no triangles: it is left out" );
        return;
    }
    m_scene.meshes.push_back( mesh );
    const Int32 meshIndex = (Int32) m_scene.meshes.size() - 1;
    m_meshes[ key ] = meshIndex;
    m_scene.nodes[ assetNode ].mesh = meshIndex;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAX */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

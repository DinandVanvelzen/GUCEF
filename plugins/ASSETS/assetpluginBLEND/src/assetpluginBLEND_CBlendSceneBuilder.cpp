/*
 *  assetpluginBLEND: The scene of a Blender file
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

#include <float.h>

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETREFERENCE_H
#include "AssetConverterLib_CAssetReference.h"
#define ASSETCONVERTERLIB_CASSETREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETREFERENCE_H ? */

#ifndef GUCEF_MATH_CCOORDINATESYSTEM_H
#include "gucefMATH_CCoordinateSystem.h"
#define GUCEF_MATH_CCOORDINATESYSTEM_H
#endif /* GUCEF_MATH_CCOORDINATESYSTEM_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDFILE_H
#include "assetpluginBLEND_CBlendFile.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDFILE_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDFILE_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDPATHRESOLVER_H
#include "assetpluginBLEND_CBlendPathResolver.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDPATHRESOLVER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDIMAGEREADER_H
#include "assetpluginBLEND_CBlendImageReader.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDIMAGEREADER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDIMAGEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMATERIALREADER_H
#include "assetpluginBLEND_CBlendMaterialReader.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMATERIALREADER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMATERIALREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHREADER_H
#include "assetpluginBLEND_CBlendMeshReader.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHREADER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDOBJECTREADER_H
#include "assetpluginBLEND_CBlendObjectReader.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDOBJECTREADER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDOBJECTREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDCURVEREADER_H
#include "assetpluginBLEND_CBlendCurveReader.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDCURVEREADER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDCURVEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDTEXTMESHER_H
#include "assetpluginBLEND_CBlendTextMesher.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDTEXTMESHER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDTEXTMESHER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDVERTEXGROUPS_H
#include "assetpluginBLEND_CBlendVertexGroups.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDVERTEXGROUPS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDVERTEXGROUPS_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSIDENAME_H
#include "assetpluginBLEND_CBlendSideName.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSIDENAME_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSIDENAME_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSHAPEKEYREADER_H
#include "assetpluginBLEND_CBlendShapeKeyReader.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSHAPEKEYREADER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSHAPEKEYREADER_H ? */

#include "assetpluginBLEND_CBlendSceneBuilder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "blend";

/** LayerCollection.flag: the collection is excluded from the view layer */
static const Int64 LayerCollectionExclude = 1 << 4;

/** Collection.flag: the objects of the collection are not rendered */
static const Int64 CollectionHideRender = 1 << 2;

/** ModifierData.type of the armature modifier */
static const Int64 ModifierTypeArmature = 8;


/** The deepest level of collection instances that are expanded in a collection instance */
static const UInt32 MaxInstanceDepth = 8;

/** Object.partype: the object is the child of a bone, and the child that an armature deforms */
static const Int64 ParentTypeArmature = 4;
static const Int64 ParentTypeBone = 7;

/** The type of a modifier: the block of a modifier is the struct of its kind, which has the ModifierData as its first member */
Int64
ModifierTypeOf( const CBlendStructView& modifier )
{
    return CBlendModifierStack::TypeOf( modifier );
}

}

/*-------------------------------------------------------------------------*/

CBlendSceneBuilder::CBlendSceneBuilder( const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& context, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
    : m_vfsPath( vfsPath )
    , m_context( context )
    , m_scene( scene )
    , m_report( report )
    , m_resolver( GUCEF_NULL )
    , m_images( GUCEF_NULL )
    , m_materials( GUCEF_NULL )
    , m_files()
    , m_filePaths()
    , m_nodes()
    , m_boneShapes()
    , m_meshes()
    , m_readMeshes()
    , m_slotMeshes()
    , m_slotMeshOk()
    , m_slotSourceVertices()
    , m_slotFaces()
    , m_slotTopologies()
    , m_instanceFlags( GUCEF_NULL )
    , m_isInstanceTableReported( false )
    , m_modifiers( GUCEF_NULL )
    , m_evalSlot( -1 )
    , m_evalArmature( -1 )
    , m_evalGroups()
    , m_lightsCameras( GUCEF_NULL )
    , m_exportHiddenObjects( false )
    , m_unevaluatedModifiers( 0 )
    , m_armatures( GUCEF_NULL )
    , m_actions( GUCEF_NULL )
    , m_frameRate( 24.0f )
    , m_skinNodes()
    , m_skinArmatures()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBlendSceneBuilder::~CBlendSceneBuilder()
{GUCEF_TRACE;

    delete m_instanceFlags;
    delete m_lightsCameras;
    delete m_modifiers;
    delete m_actions;
    delete m_armatures;
    delete m_materials;
    delete m_images;
    delete m_resolver;
    for ( size_t f=0; f<m_files.size(); ++f )
        delete m_files[ f ];
}

/*-------------------------------------------------------------------------*/

const char*
CBlendSceneBuilder::GetSettingsName( void )
{GUCEF_TRACE;

    return "blend";
}

/*-------------------------------------------------------------------------*/

void
CBlendSceneBuilder::ReadSettings( void )
{GUCEF_TRACE;

    const CORE::CDataNode* settings = m_scene.m_settings.FindChild( GetSettingsName() );
    if ( GUCEF_NULL == settings )
        return;
    const CORE::CVariant& hidden = settings->GetAttributeValueOrChildValueByName( "exportHiddenObjects" );
    m_exportHiddenObjects = hidden.IsNULLOrEmpty() ? false : hidden.AsBool( false, true );
    const CORE::CVariant& evaluate = settings->GetAttributeValueOrChildValueByName( "evaluateModifiers" );
    m_modifiers->SetEvaluateModifiers( evaluate.IsNULLOrEmpty() ? true : evaluate.AsBool( true, true ) );
    const CORE::CVariant& cap = settings->GetAttributeValueOrChildValueByName( "subdivisionLevelsCap" );
    const Int32 levels = cap.IsNULLOrEmpty() ? 0 : cap.AsInt32( 0, true );
    m_modifiers->SetSubdivisionLevelsCap( levels > 0 ? (UInt32) levels : 0 );
}

/*-------------------------------------------------------------------------*/

bool
CBlendSceneBuilder::IsHidden( const CBlendStructView& object ) const
{GUCEF_TRACE;

    return !m_exportHiddenObjects && CBlendObjectReader::IsHiddenForRender( object );
}

/*-------------------------------------------------------------------------*/

UInt64
CBlendSceneBuilder::KeyOf( const CBlendStructView& view ) const
{GUCEF_TRACE;

    for ( size_t f=0; f<m_files.size(); ++f )
        if ( m_files[ f ] == view.GetFile() )
            return ( (UInt64) f << 48 ) | view.GetOffset();
    return view.GetOffset();
}

/*-------------------------------------------------------------------------*/

CBlendFile*
CBlendSceneBuilder::LoadLibrary( const CBlendStructView& library )
{GUCEF_TRACE;

    // the path of the library as the user gave it, relative to the file that links it
    const CORE::CString text = library.Has( "name" ) && !library.GetString( "name" ).IsNULLOrEmpty() ? library.GetString( "name" ) : library.GetString( "filepath" );
    CBlendPathResolver resolver( m_filePaths[ 0 ], m_context );
    const CORE::CString path = resolver.Resolve( text );
    if ( path.IsNULLOrEmpty() )
    {
        m_report.AddWarning( SourceName, text, "the library file is not in the pack: what it provides is left out" );
        m_scene.AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindUsesMesh, text );
        return GUCEF_NULL;
    }
    for ( size_t f=0; f<m_files.size(); ++f )
        if ( m_filePaths[ f ] == path )
            return m_files[ f ];

    CBlendFile* file = GUCEF_NEW CBlendFile();
    CORE::CString error;
    if ( !file->Load( path, error ) )
    {
        m_report.AddWarning( SourceName, path, "the library file cannot be read: " + error );
        delete file;
        return GUCEF_NULL;
    }
    m_files.push_back( file );
    m_filePaths.push_back( path );
    m_scene.AddDependency( path );
    m_scene.AddReference( ASSETCONVERTER::CAssetReference::KindUsesMesh, path, text );
    return file;
}

/*-------------------------------------------------------------------------*/

CBlendStructView
CBlendSceneBuilder::ResolveLinked( const CBlendStructView& view )
{GUCEF_TRACE;

    // a linked item is a block with only the ID header; the item itself is in the file of the library
    if ( !view.IsValid() || "ID" != view.GetStructName() )
        return view;
    const CBlendStructView library = view.Deref( "lib" );
    if ( !library.IsValid() )
        return view;
    CBlendFile* file = LoadLibrary( library );
    if ( GUCEF_NULL == file )
        return CBlendStructView();

    const CORE::CString full = view.GetString( "name" );
    GUCEF::vector< UInt32 > blocks;
    file->FindBlocksByCode( full.Length() >= 2 ? CORE::CString( full.C_String(), 2 ).C_String() : "", blocks );
    for ( size_t b=0; b<blocks.size(); ++b )
    {
        const CBlendStructView candidate = CBlendStructView::OfBlock( *file, blocks[ b ] );
        if ( candidate.IsValid() && candidate.GetString( "id.name" ) == full )
            return candidate;
    }
    m_report.AddWarning( SourceName, full, "the library " + library.GetString( "name" ) + " does not hold the linked item" );
    return CBlendStructView();
}

/*-------------------------------------------------------------------------*/

void
CBlendSceneBuilder::CollectFromCollection( const CBlendStructView& collectionView, CBlendStructView::TViewVector& objects, TKeyMap& seen )
{GUCEF_TRACE;

    const CBlendStructView collection = ResolveLinked( collectionView );
    if ( !collection.IsValid() || ( !m_exportHiddenObjects && 0 != ( collection.GetInt( "flag" ) & CollectionHideRender ) ) )
        return;
    CBlendStructView::TViewVector entries;
    collection.GetList( "gobject", entries );
    for ( size_t i=0; i<entries.size(); ++i )
    {
        const CBlendStructView object = ResolveLinked( entries[ i ].Deref( "ob" ) );
        if ( object.IsValid() && seen.find( KeyOf( object ) ) == seen.end() )
        {
            seen[ KeyOf( object ) ] = 1;
            objects.push_back( object );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CBlendSceneBuilder::CollectFromLayerCollection( const CBlendStructView& layerCollection, CBlendStructView::TViewVector& objects, TKeyMap& seen )
{GUCEF_TRACE;

    if ( 0 != ( layerCollection.GetInt( "flag" ) & LayerCollectionExclude ) )
        return;
    const CBlendStructView collection = layerCollection.Deref( "collection" );
    if ( !m_exportHiddenObjects && collection.IsValid() && 0 != ( ResolveLinked( collection ).GetInt( "flag" ) & CollectionHideRender ) )
        return;                                 // a collection that is not rendered hides its children too
    if ( collection.IsValid() )
        CollectFromCollection( collection, objects, seen );
    CBlendStructView::TViewVector children;
    layerCollection.GetList( "layer_collections", children );
    for ( size_t c=0; c<children.size(); ++c )
        CollectFromLayerCollection( children[ c ], objects, seen );
}

/*-------------------------------------------------------------------------*/

void
CBlendSceneBuilder::CollectFromBaseList( const CBlendStructView& blendScene, CBlendStructView::TViewVector& objects, TKeyMap& seen )
{GUCEF_TRACE;

    // before 2.80 the objects of a scene are in the list of Base links of the scene; a base is visible when it is on
    // a layer that the scene shows (Scene.lay and Base.lay are layer bit masks)
    const bool hasSceneLayers = blendScene.Has( "lay" );
    const Int64 sceneLayers = blendScene.GetInt( "lay", 0 );
    CBlendStructView::TViewVector bases;
    blendScene.GetList( "base", bases );
    for ( size_t b=0; b<bases.size(); ++b )
    {
        const CBlendStructView object = ResolveLinked( bases[ b ].Deref( "object" ) );
        if ( !object.IsValid() || seen.find( KeyOf( object ) ) != seen.end() )
            continue;
        if ( !m_exportHiddenObjects && hasSceneLayers )
        {
            const Int64 layers = bases[ b ].Has( "lay" ) ? bases[ b ].GetInt( "lay", 0 ) : object.GetInt( "lay", 0 );
            if ( 0 == ( layers & sceneLayers ) )
                continue;                       // on a layer that the scene does not show
        }
        seen[ KeyOf( object ) ] = 1;
        objects.push_back( object );
    }
}

/*-------------------------------------------------------------------------*/

void
CBlendSceneBuilder::CollectFromScene( const CBlendStructView& blendScene, CBlendStructView::TViewVector& objects, TKeyMap& seen )
{GUCEF_TRACE;

    CBlendStructView::TViewVector layers;
    if ( blendScene.GetList( "view_layers", layers ) && !layers.empty() )
    {
        CBlendStructView::TViewVector top;
        layers.front().GetList( "layer_collections", top );
        for ( size_t t=0; t<top.size(); ++t )
            CollectFromLayerCollection( top[ t ], objects, seen );
        return;
    }

    // a file without view layers: the collection tree of the scene
    const CBlendStructView master = blendScene.Deref( "master_collection" );
    if ( master.IsValid() )
    {
        GUCEF::vector< CBlendStructView > pending;
        pending.push_back( master );
        for ( size_t p=0; p<pending.size(); ++p )
        {
            CollectFromCollection( pending[ p ], objects, seen );
            CBlendStructView::TViewVector children;
            pending[ p ].GetList( "children", children );
            for ( size_t c=0; c<children.size(); ++c )
                pending.push_back( children[ c ].Deref( "collection" ) );
        }
        return;
    }

    // a file from before collections: the base list of the scene
    CollectFromBaseList( blendScene, objects, seen );
}

/*-------------------------------------------------------------------------*/

void
CBlendSceneBuilder::CollectObjects( const CBlendStructView& blendScene, CBlendStructView::TViewVector& objects )
{GUCEF_TRACE;

    // the scene and the chain of background sets behind it (a set is a scene whose objects are shown in the scene)
    TKeyMap seen;
    TKeyMap scenes;
    CBlendStructView current = blendScene;
    while ( current.IsValid() && scenes.find( KeyOf( current ) ) == scenes.end() )
    {
        scenes[ KeyOf( current ) ] = 1;
        CollectFromScene( current, objects, seen );
        current = ResolveLinked( current.Deref( "set" ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CBlendSceneBuilder::FindBoneShapes( TKeyMap& shapes )
{GUCEF_TRACE;

    for ( size_t f=0; f<m_files.size(); ++f )
    {
        GUCEF::vector< UInt32 > blocks;
        m_files[ f ]->FindBlocksByCode( "OB", blocks );
        for ( size_t b=0; b<blocks.size(); ++b )
        {
            const CBlendStructView object = CBlendStructView::OfBlock( *m_files[ f ], blocks[ b ] );
            const CBlendStructView pose = object.Deref( "pose" );
            if ( !pose.IsValid() )
                continue;
            CBlendStructView::TViewVector channels;
            pose.GetList( "chanbase", channels );
            for ( size_t c=0; c<channels.size(); ++c )
            {
                const CBlendStructView shape = ResolveLinked( channels[ c ].Deref( "custom" ) );
                if ( shape.IsValid() )
                    shapes[ KeyOf( shape ) ] = 1;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CBlendSceneBuilder::ReportContent( const CBlendStructView& object, const CORE::CString& name )
{GUCEF_TRACE;

    const Int64 type = object.GetInt( "type" );
    if ( CBlendObjectReader::OBJECTTYPE_MESH != type && CBlendObjectReader::OBJECTTYPE_EMPTY != type && CBlendObjectReader::OBJECTTYPE_ARMATURE != type &&
         CBlendObjectReader::OBJECTTYPE_LIGHT != type && CBlendObjectReader::OBJECTTYPE_CAMERA != type &&
         CBlendObjectReader::OBJECTTYPE_CURVE != type && CBlendObjectReader::OBJECTTYPE_SURFACE != type && CBlendObjectReader::OBJECTTYPE_METABALL != type )
    {
        const CORE::CString typeName = CBlendObjectReader::GetTypeName( type );
        m_report.AddSkipped( SourceName, name, "the " + typeName + " object is exported as an empty node: objects of this type are not read" );
    }
}

/*-------------------------------------------------------------------------*/

void
CBlendSceneBuilder::ReadSlotMaterials( const CBlendStructView& object, const CBlendStructView& data, GUCEF::vector< Int32 >& slotMaterials )
{GUCEF_TRACE;

    const Int64 slotCount = data.GetInt( "totcol" );
    CBlendStructView::TViewVector meshMaterials, objectMaterials;
    data.GetPointerArray( "mat", (UInt32) ( slotCount > 0 ? slotCount : 0 ), meshMaterials );
    const Int64 objectSlots = object.GetInt( "totcol" );
    object.GetPointerArray( "mat", (UInt32) ( objectSlots > 0 ? objectSlots : 0 ), objectMaterials );
    UInt64 flagsOffset = 0, flagsAvailable = 0;
    const bool hasFlags = object.GetData( "matbits", flagsOffset, flagsAvailable );
    // only the slots that have an entry in the arrays of the mesh or of the object can have a material (the counts of a damaged file can be anything)
    const Int64 slots = (Int64) ( meshMaterials.size() > objectMaterials.size() ? meshMaterials.size() : objectMaterials.size() );
    for ( Int64 s=0; s<slots; ++s )
    {
        const bool isObjectOwned = hasFlags && (UInt64) s < flagsAvailable && 0 != object.GetFile()->ReadUnsigned( flagsOffset + (UInt64) s, 1 );
        CBlendStructView material;
        if ( isObjectOwned && (size_t) s < objectMaterials.size() )
            material = objectMaterials[ (size_t) s ];
        else
        if ( (size_t) s < meshMaterials.size() )
            material = meshMaterials[ (size_t) s ];
        material = ResolveLinked( material );
        slotMaterials.push_back( material.IsValid() ? m_materials->Read( material ) : -1 );
    }
}

/*-------------------------------------------------------------------------*/

void
CBlendSceneBuilder::AddCurve( const CBlendStructView& object, UInt32 node, const CORE::CString& name )
{GUCEF_TRACE;

    const CBlendStructView curve = ResolveLinked( object.Deref( "data" ) );
    if ( !curve.IsValid() )
    {
        m_report.AddSkipped( SourceName, name, "the curve object has no readable curve data: it is exported as an empty node" );
        return;
    }
    CBlendCurveReader reader( m_report );
    CBlendCurveReader::TPathVector paths;
    reader.ReadPaths( curve, name, paths );
    reader.WriteExtras( curve, name, paths, m_scene.m_nodes[ node ].extras );
    if ( !reader.HasGeometry( curve ) )
        return;
    ASSETCONVERTER::CAssetMesh mesh;
    if ( !reader.BuildMesh( curve, name, mesh ) )
        return;
    GUCEF::vector< Int32 > slotMaterials;
    ReadSlotMaterials( object, curve, slotMaterials );
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const Int32 slot = mesh.subMeshes[ s ].m_materialIndex;
        mesh.subMeshes[ s ].m_materialIndex = slot >= 0 && (size_t) slot < slotMaterials.size() ? slotMaterials[ (size_t) slot ] : -1;
    }
    if ( GUCEF_NULL != m_modifiers )
    {
        CBlendMeshEditor::TFaceMaps faces;
        CBlendMeshEditor::FitFaceMaps( mesh, faces );
        m_evalSlot = -1;
        m_evalArmature = -1;
        m_unevaluatedModifiers += m_modifiers->Evaluate( object, name, mesh, faces, this );
    }
    m_scene.m_meshes.push_back( mesh );
    m_scene.m_nodes[ node ].mesh = (Int32) m_scene.m_meshes.size() - 1;
}

/*-------------------------------------------------------------------------*/

void
CBlendSceneBuilder::AddText( const CBlendStructView& object, UInt32 node, const CORE::CString& name )
{GUCEF_TRACE;

    const CBlendStructView curve = ResolveLinked( object.Deref( "data" ) );
    if ( !curve.IsValid() || !CBlendTextMesher::IsText( curve ) )
    {
        m_report.AddSkipped( SourceName, name, "the text object has no readable text: it is exported as an empty node" );
        return;
    }
    CBlendTextMesher mesher( m_report, *m_resolver );
    ASSETCONVERTER::CAssetMesh mesh;
    if ( !mesher.BuildMesh( curve, name, mesh ) )
        return;
    GUCEF::vector< Int32 > slotMaterials;
    ReadSlotMaterials( object, curve, slotMaterials );
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const Int32 slot = mesh.subMeshes[ s ].m_materialIndex;
        mesh.subMeshes[ s ].m_materialIndex = slot >= 0 && (size_t) slot < slotMaterials.size() ? slotMaterials[ (size_t) slot ] : -1;
    }
    if ( GUCEF_NULL != m_modifiers )
    {
        CBlendMeshEditor::TFaceMaps faces;
        CBlendMeshEditor::FitFaceMaps( mesh, faces );
        m_evalSlot = -1;
        m_evalArmature = -1;
        m_unevaluatedModifiers += m_modifiers->Evaluate( object, name, mesh, faces, this );
    }
    m_scene.m_meshes.push_back( mesh );
    m_scene.m_nodes[ node ].mesh = (Int32) m_scene.m_meshes.size() - 1;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Matrix4D
CBlendSceneBuilder::GetWorldMatrix( const CBlendStructView& object )
{GUCEF_TRACE;

    MATH::TFloat32Matrix4D world = CBlendObjectReader::ReadMatrix( object );
    CBlendStructView current = ResolveLinked( object.Deref( "parent" ) );
    for ( UInt32 depth=0; current.IsValid() && depth<64; ++depth )
    {
        world = CBlendObjectReader::ReadMatrix( current ) * world;
        current = ResolveLinked( current.Deref( "parent" ) );
    }
    return world;
}

/*-------------------------------------------------------------------------*/

void
CBlendSceneBuilder::AddMetaball( const CBlendStructView& object, UInt32 node, const CORE::CString& name )
{GUCEF_TRACE;

    const CBlendStructView metaBall = ResolveLinked( object.Deref( "data" ) );
    if ( !metaBall.IsValid() || metaBall.GetStructName() != "MetaBall" )
    {
        m_report.AddSkipped( SourceName, name, "the metaball object has no readable metaball data: it is exported as an empty node" );
        return;
    }
    if ( !CBlendMetaballMesher::IsBasis( name ) )
    {
        m_report.AddInfo( SourceName, name, "the metaball is not the basis of its family (" + CBlendMetaballMesher::GetFamilyName( name ) + "): its elements are part of the surface of the basis, this node has no mesh" );
        return;
    }

    // the elements of the basis and of the members of the family, in the space of the basis
    CBlendMetaballMesher mesher( m_report );
    CBlendMetaballMesher::TElementVector elements;
    mesher.ReadElements( metaBall, MATH::TFloat32Matrix4D::Identity(), name, elements );
    const MATH::TFloat32Matrix4D toBasisSpace = GetWorldMatrix( object ).InverseAffine();
    const CORE::CString family = CBlendMetaballMesher::GetFamilyName( name );
    for ( size_t o=0; o<m_sceneObjects.size(); ++o )
    {
        const CBlendStructView& other = m_sceneObjects[ o ];
        if ( CBlendObjectReader::OBJECTTYPE_METABALL != other.GetInt( "type" ) || KeyOf( other ) == KeyOf( object ) || CBlendMetaballMesher::GetFamilyName( other.GetIdName() ) != family )
            continue;
        const CBlendStructView otherData = ResolveLinked( other.Deref( "data" ) );
        if ( otherData.IsValid() && otherData.GetStructName() == "MetaBall" )
            mesher.ReadElements( otherData, toBasisSpace * GetWorldMatrix( other ), other.GetIdName(), elements );
    }

    ASSETCONVERTER::CAssetMesh mesh;
    if ( !mesher.BuildMesh( metaBall, elements, name, mesh ) )
        return;
    GUCEF::vector< Int32 > slotMaterials;
    ReadSlotMaterials( object, metaBall, slotMaterials );
    mesh.subMeshes[ 0 ].m_materialIndex = slotMaterials.empty() ? -1 : slotMaterials[ 0 ];
    m_scene.m_meshes.push_back( mesh );
    m_scene.m_nodes[ node ].mesh = (Int32) m_scene.m_meshes.size() - 1;
}

/*-------------------------------------------------------------------------*/

CBlendStructView
CBlendSceneBuilder::ResolveObject( const CBlendStructView& pointer )
{GUCEF_TRACE;

    return ResolveLinked( pointer );
}

/*-------------------------------------------------------------------------*/

bool
CBlendSceneBuilder::GetObjectMatrix( const CBlendStructView& object, MATH::TFloat32Matrix4D& matrix )
{GUCEF_TRACE;

    if ( !object.IsValid() )
        return false;
    matrix = GetWorldMatrix( object );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlendSceneBuilder::GetCurvePaths( const CBlendStructView& curveObject, TPathVector& paths )
{GUCEF_TRACE;

    const Int64 type = curveObject.GetInt( "type" );
    if ( CBlendObjectReader::OBJECTTYPE_CURVE != type && CBlendObjectReader::OBJECTTYPE_SURFACE != type )
        return false;
    const CBlendStructView curve = ResolveLinked( curveObject.Deref( "data" ) );
    if ( !curve.IsValid() )
        return false;
    CBlendCurveReader reader( m_report );
    reader.ReadPaths( curve, curveObject.GetIdName(), paths );
    return !paths.empty();
}

/*-------------------------------------------------------------------------*/

bool
CBlendSceneBuilder::GetImagePath( const CBlendStructView& image, CORE::CString& vfsPath )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_images )
        return false;
    vfsPath = m_images->Resolve( image );
    return !vfsPath.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CBlendSceneBuilder::GetVertexGroupWeight( const CBlendStructView& object, const CORE::CString& group, UInt32 subMesh, UInt32 vertex, Float32& weight )
{GUCEF_TRACE;

    (void) object;
    // only the groups of the mesh that is being evaluated for the object
    if ( m_evalSlot < 0 || (size_t) m_evalSlot >= m_slotSourceVertices.size() )
        return false;
    const GUCEF::vector< CBlendMeshReader::TUInt32Vector >& sources = m_slotSourceVertices[ (size_t) m_evalSlot ];
    if ( subMesh >= sources.size() || vertex >= sources[ subMesh ].size() )
        return false;
    UInt32 groupIndex = m_evalGroups.GetGroupCount();
    for ( UInt32 g=0; g<m_evalGroups.GetGroupCount(); ++g )
        if ( m_evalGroups.GetGroupName( g ) == group )
            groupIndex = g;
    if ( groupIndex >= m_evalGroups.GetGroupCount() )
        return false;
    const UInt32 source = sources[ subMesh ][ vertex ];
    weight = 0.0f;
    for ( UInt32 i=0; i<m_evalGroups.GetInfluenceCount( source ); ++i )
        if ( m_evalGroups.GetGroupOf( source, i ) == groupIndex )
            weight = m_evalGroups.GetWeightOf( source, i );
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CBlendSceneBuilder::GetFlippedJoint( const CBlendStructView& object, UInt32 joint )
{GUCEF_TRACE;

    (void) object;
    if ( m_evalArmature < 0 || GUCEF_NULL == m_armatures )
        return -1;
    const CBlendArmatureReader::CArmature& armature = m_armatures->GetArmature( (UInt32) m_evalArmature );
    const Int32 bone = armature.GetBoneOfJoint( joint );
    if ( bone < 0 )
        return -1;
    CORE::CString other;
    if ( !CBlendSideName::Flip( armature.GetBone( (UInt32) bone ).GetName(), other ) )
        return -1;
    const Int32 otherBone = armature.FindBone( other );
    return otherBone >= 0 ? armature.GetJointOfBone( (UInt32) otherBone ) : -1;
}

/*-------------------------------------------------------------------------*/

Int32
CBlendSceneBuilder::AddMesh( const CBlendStructView& object, const CBlendStructView& meshData, Int32 armature )
{GUCEF_TRACE;

    // the material of every slot: owned by the object when its slot says so, else by the mesh
    CORE::CString key = CORE::UInt64ToString( KeyOf( meshData ) );
    GUCEF::vector< Int32 > slotMaterials;
    ReadSlotMaterials( object, meshData, slotMaterials );
    for ( size_t s=0; s<slotMaterials.size(); ++s )
        key += "|" + CORE::Int32ToString( slotMaterials[ s ] );

    // the weights depend on the armature that deforms the mesh
    key += "|a" + CORE::Int32ToString( armature );

    // the modifiers that change the mesh belong to the object
    const bool hasModifiers = GUCEF_NULL != m_modifiers && m_modifiers->ChangesMesh( object );
    if ( hasModifiers )
        key += "|o" + CORE::UInt64ToString( KeyOf( object ) );

    TNameMap::const_iterator known = m_meshes.find( key );
    if ( known != m_meshes.end() )
    {
        // a mesh that was made for another object: this object still has to name the modifiers that are not evaluated
        if ( !hasModifiers && GUCEF_NULL != m_modifiers )
            m_unevaluatedModifiers += m_modifiers->ReportUnevaluated( object, object.GetIdName() );
        return (*known).second;
    }

    // the mesh data is read once, whatever the slot materials of the objects that use it
    TKeyMap::const_iterator read = m_readMeshes.find( KeyOf( meshData ) );
    if ( read == m_readMeshes.end() )
    {
        CBlendMeshReader reader( m_report );
        ASSETCONVERTER::CAssetMesh mesh;
        GUCEF::vector< CBlendMeshReader::TUInt32Vector > sourceVertices;
        CBlendMeshEditor::TFaceMaps faces;
        CBlendMeshTopology topology;
        const bool isOk = reader.Read( meshData, mesh, &sourceVertices, &faces, &topology );
        if ( isOk )
        {
            CBlendVertexGroups groups;
            groups.Read( meshData, object );
            CBlendShapeKeyReader shapeKeys( m_report );
            shapeKeys.Read( meshData, groups, sourceVertices, mesh );
        }
        m_slotMeshes.push_back( mesh );
        m_slotMeshOk.push_back( isOk ? 1 : 0 );
        m_slotSourceVertices.push_back( sourceVertices );
        m_slotFaces.push_back( faces );
        m_slotTopologies.push_back( topology );
        m_readMeshes[ KeyOf( meshData ) ] = (Int32) m_slotMeshes.size() - 1;
        read = m_readMeshes.find( KeyOf( meshData ) );
    }
    const size_t index = (size_t) (*read).second;
    if ( 0 == m_slotMeshOk[ index ] )
    {
        m_meshes[ key ] = -1;
        return -1;
    }

    ASSETCONVERTER::CAssetMesh mesh = m_slotMeshes[ index ];
    if ( armature >= 0 )
    {
        CBlendVertexGroups groups;
        groups.Read( meshData, object );
        const UInt32 unweighted = m_armatures->ApplyWeights( (UInt32) armature, groups, m_slotSourceVertices[ index ], mesh );
        if ( unweighted > 0 )
            m_report.AddApproximation( SourceName, meshData.GetIdName(), CORE::UInt32ToString( unweighted ) + " vertex(es) have no weight on a deform bone: their joint weights are 0" );
    }
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const Int32 slot = mesh.subMeshes[ s ].m_materialIndex;
        mesh.subMeshes[ s ].m_materialIndex = slot >= 0 && (size_t) slot < slotMaterials.size() ? slotMaterials[ (size_t) slot ] : -1;
    }
    if ( GUCEF_NULL != m_modifiers )
    {
        CBlendMeshEditor::TFaceMaps faces = m_slotFaces[ index ];
        m_evalSlot = (Int32) index;
        m_evalArmature = armature;
        m_evalGroups.Read( meshData, object );
        m_unevaluatedModifiers += m_modifiers->Evaluate( object, object.GetIdName(), mesh, faces, this );
        m_evalSlot = -1;
        m_evalArmature = -1;
    }
    m_scene.m_meshes.push_back( mesh );
    m_meshes[ key ] = (Int32) m_scene.m_meshes.size() - 1;
    return (Int32) m_scene.m_meshes.size() - 1;
}

/*-------------------------------------------------------------------------*/

Int32
CBlendSceneBuilder::FindArmature( const CBlendStructView& object )
{GUCEF_TRACE;

    // the armature of an armature modifier, else the armature that is the parent with the armature (deform) parent type
    CBlendStructView armature;
    CBlendStructView::TViewVector modifiers;
    if ( object.GetList( "modifiers", modifiers ) )
        for ( size_t m=0; m<modifiers.size() && !armature.IsValid(); ++m )
            if ( ModifierTypeArmature == ModifierTypeOf( modifiers[ m ] ) )
                armature = ResolveLinked( modifiers[ m ].Deref( "object" ) );
    if ( !armature.IsValid() && ParentTypeArmature == object.GetInt( "partype" ) )
        armature = ResolveLinked( object.Deref( "parent" ) );
    if ( !armature.IsValid() || CBlendObjectReader::OBJECTTYPE_ARMATURE != armature.GetInt( "type" ) )
        return -1;
    AddObject( armature, false );
    return m_armatures->Find( KeyOf( armature ) );
}

/*-------------------------------------------------------------------------*/

void
CBlendSceneBuilder::AssignMesh( const CBlendStructView& object, UInt32 node, const CBlendStructView& meshData )
{GUCEF_TRACE;

    const Int32 armature = FindArmature( object );
    const Int32 mesh = AddMesh( object, meshData, armature );
    m_scene.m_nodes[ node ].mesh = mesh;
    if ( mesh < 0 )
        return;
    CBlendShapeKeyReader::WriteExtras( meshData, m_scene.m_nodes[ node ].extras );
    if ( armature >= 0 )
    {
        m_skinNodes.push_back( node );
        m_skinArmatures.push_back( armature );
    }
}

/*-------------------------------------------------------------------------*/

void
CBlendSceneBuilder::AddPendingSkins( void )
{GUCEF_TRACE;

    for ( size_t s=0; s<m_skinNodes.size(); ++s )
        m_armatures->AddSkin( (UInt32) m_skinArmatures[ s ], m_skinNodes[ s ], m_scene.m_nodes[ m_skinNodes[ s ] ].name );
    m_skinNodes.clear();
    m_skinArmatures.clear();
}

/*-------------------------------------------------------------------------*/

Int32
CBlendSceneBuilder::AddObject( const CBlendStructView& object, bool isContentExported )
{GUCEF_TRACE;

    const UInt64 key = KeyOf( object );
    TKeyMap::const_iterator known = m_nodes.find( key );
    if ( known != m_nodes.end() )
        return (*known).second;

    // the parent first, so that it is a node when the object is added
    // a child of a bone hangs below the node of the bone, at the tail of the bone
    Int32 parentNode = -1;
    Float32 boneLength = 0.0f;
    bool isBoneChild = false;
    const CBlendStructView parent = ResolveLinked( object.Deref( "parent" ) );
    if ( parent.IsValid() )
    {
        parentNode = AddObject( parent, false );
        const Int32 parentArmature = ParentTypeBone == object.GetInt( "partype" ) ? m_armatures->Find( KeyOf( parent ) ) : -1;
        if ( parentArmature >= 0 )
        {
            const CBlendArmatureReader::CArmature& armature = m_armatures->GetArmature( (UInt32) parentArmature );
            const Int32 bone = armature.FindBone( object.GetString( "parsubstr" ) );
            if ( bone >= 0 && armature.GetBone( (UInt32) bone ).GetNode() >= 0 )
            {
                parentNode = armature.GetBone( (UInt32) bone ).GetNode();
                boneLength = armature.GetBone( (UInt32) bone ).GetLength();
                isBoneChild = true;
            }
        }
    }

    const CORE::CString name = object.GetIdName();
    const UInt32 node = m_scene.AddNode( name, parentNode );
    m_nodes[ key ] = (Int32) node;

    bool isApproximate = false;
    if ( isBoneChild )
    {
        const MATH::TFloat32Matrix4D toTail = MATH::TFloat32Matrix4D::FromTRS( MATH::TFloat32Vector3D( 0.0f, boneLength, 0.0f ), MATH::TFloat32Quaternion(), MATH::TFloat32Vector3D::One() );
        isApproximate = !MATH::TFloat32Transform3D::FromMatrix( toTail * CBlendObjectReader::ReadMatrix( object ), m_scene.m_nodes[ node ].transform );
        if ( isApproximate )
            m_scene.m_nodes[ node ].transform = MATH::TFloat32Transform3D();
    }
    else
        CBlendObjectReader::ReadTransform( object, m_scene.m_nodes[ node ].transform, isApproximate );
    if ( isApproximate )
        m_report.AddApproximation( SourceName, name, "the transform of the object has a shear (a rotated child of a scaled parent): the shear is left out" );

    const Int64 partype = object.GetInt( "partype" );
    if ( parent.IsValid() && 0 != partype && 4 != partype && !isBoneChild )
        m_report.AddApproximation( SourceName, name, "the object is parented to a bone or a vertex: it is placed relative to the parent object" );

    // the bones of an armature are nodes below its node
    const Int64 type = object.GetInt( "type" );
    Int32 armatureIndex = -1;
    if ( CBlendObjectReader::OBJECTTYPE_ARMATURE == type )
    {
        armatureIndex = m_armatures->Describe( key, object );
        if ( armatureIndex >= 0 )
            m_armatures->AddNodes( (UInt32) armatureIndex, node );
    }
    const CBlendStructView meshData = CBlendObjectReader::OBJECTTYPE_MESH == type ? ResolveLinked( object.Deref( "data" ) ) : CBlendStructView();
    m_actions->AddObject( object, node, armatureIndex, meshData );

    if ( !isContentExported )
        return (Int32) node;

    ReportContent( object, name );
    if ( meshData.IsValid() )
    {
        AssignMesh( object, node, meshData );
        AddPointInstances( object, node, meshData );
    }
    AddObjectContent( object, node, name );
    ReportInstancing( object, name );
    return (Int32) node;
}

/*-------------------------------------------------------------------------*/

void
CBlendSceneBuilder::AddObjectContent( const CBlendStructView& object, UInt32 node, const CORE::CString& name )
{GUCEF_TRACE;

    // a light, a camera or the instance of a collection
    const Int64 type = object.GetInt( "type" );
    if ( CBlendObjectReader::OBJECTTYPE_LIGHT == type )
    {
        if ( !m_lightsCameras->AddLight( ResolveLinked( object.Deref( "data" ) ), node, name ) )
            m_report.AddSkipped( SourceName, name, "the light object has no readable light data: it is exported as an empty node" );
    }
    else
    if ( CBlendObjectReader::OBJECTTYPE_CAMERA == type )
    {
        if ( !m_lightsCameras->AddCamera( ResolveLinked( object.Deref( "data" ) ), node, name ) )
            m_report.AddSkipped( SourceName, name, "the camera object has no readable camera data: it is exported as an empty node" );
    }
    else
    if ( CBlendObjectReader::OBJECTTYPE_CURVE == type || CBlendObjectReader::OBJECTTYPE_SURFACE == type )
        AddCurve( object, node, name );
    else
    if ( CBlendObjectReader::OBJECTTYPE_FONT == type )
        AddText( object, node, name );
    else
    if ( CBlendObjectReader::OBJECTTYPE_METABALL == type )
        AddMetaball( object, node, name );
    else
    if ( CBlendObjectReader::OBJECTTYPE_EMPTY == type && GUCEF_NULL != m_instanceFlags && CBlendInstanceFlags::KIND_COLLECTION == m_instanceFlags->GetKind( object.GetInt( "transflag" ) ) )
        ExpandCollectionInstance( object, node, 0 );
}

/*-------------------------------------------------------------------------*/

void
CBlendSceneBuilder::CollectInstanceObjects( const CBlendStructView& collectionView, CBlendStructView::TViewVector& objects, TKeyMap& seen, UInt32 depth )
{GUCEF_TRACE;

    const CBlendStructView collection = ResolveLinked( collectionView );
    if ( !collection.IsValid() || depth > MaxInstanceDepth || seen.find( KeyOf( collection ) ) != seen.end() )
        return;
    seen[ KeyOf( collection ) ] = 1;
    CBlendStructView::TViewVector entries;
    collection.GetList( "gobject", entries );
    for ( size_t i=0; i<entries.size(); ++i )
    {
        const CBlendStructView object = ResolveLinked( entries[ i ].Deref( "ob" ) );
        if ( object.IsValid() && seen.find( KeyOf( object ) ) == seen.end() )
        {
            seen[ KeyOf( object ) ] = 1;
            if ( !IsHidden( object ) )
                objects.push_back( object );
        }
    }
    CBlendStructView::TViewVector children;
    collection.GetList( "children", children );
    for ( size_t c=0; c<children.size(); ++c )
        CollectInstanceObjects( children[ c ].Deref( "collection" ), objects, seen, depth + 1 );
}

/*-------------------------------------------------------------------------*/

Int32
CBlendSceneBuilder::AddInstanceMember( const CBlendStructView& object, UInt32 rootNode, UInt32 depth, const TKeyMap& members, TKeyMap& created )
{GUCEF_TRACE;

    const UInt64 key = KeyOf( object );
    TKeyMap::const_iterator known = created.find( key );
    if ( known != created.end() )
        return (*known).second;

    // a parent that is a member of the instanced collection is the parent in the instance too
    Int32 parentNode = (Int32) rootNode;
    const CBlendStructView parent = ResolveLinked( object.Deref( "parent" ) );
    if ( parent.IsValid() && members.find( KeyOf( parent ) ) != members.end() )
        parentNode = AddInstanceMember( parent, rootNode, depth, members, created );
    else
    if ( parent.IsValid() )
        m_report.AddApproximation( SourceName, object.GetIdName(), "the parent of an object in an instanced collection is not in the collection: the object is placed relative to the instance" );

    const CORE::CString name = object.GetIdName();
    const UInt32 node = m_scene.AddNode( name, parentNode );
    created[ key ] = (Int32) node;
    bool isApproximate = false;
    CBlendObjectReader::ReadTransform( object, m_scene.m_nodes[ node ].transform, isApproximate );
    if ( isApproximate )
        m_report.AddApproximation( SourceName, name, "the transform of the object has a shear (a rotated child of a scaled parent): the shear is left out" );

    ReportContent( object, name );
    const Int64 type = object.GetInt( "type" );
    if ( CBlendObjectReader::OBJECTTYPE_MESH == type )
    {
        const CBlendStructView meshData = ResolveLinked( object.Deref( "data" ) );
        if ( meshData.IsValid() )
            m_scene.m_nodes[ node ].mesh = AddMesh( object, meshData, -1 );
    }
    else
    if ( CBlendObjectReader::OBJECTTYPE_ARMATURE == type )
        m_report.AddSkipped( SourceName, name, "an armature in an instanced collection is exported as an empty node" );
    else
    if ( depth + 1 <= MaxInstanceDepth )
        AddObjectContent( object, node, name );
    return (Int32) node;
}

/*-------------------------------------------------------------------------*/

void
CBlendSceneBuilder::ExpandCollectionInstance( const CBlendStructView& object, UInt32 node, UInt32 depth )
{GUCEF_TRACE;

    const CORE::CString name = object.GetIdName();
    const CBlendStructView collection = ResolveLinked( object.Deref( object.Has( "instance_collection" ) ? "instance_collection" : "dup_group" ) );
    if ( !collection.IsValid() )
    {
        m_report.AddSkipped( SourceName, name, "the collection instance has no collection that can be read: it is exported as an empty node" );
        return;
    }
    if ( depth >= MaxInstanceDepth )
    {
        m_report.AddSkipped( SourceName, name, "the collection instances are nested deeper than " + CORE::UInt32ToString( MaxInstanceDepth ) + " levels: the content is left out" );
        return;
    }

    // the node of the collection: the instance offset of the collection is the point of the collection that is placed at the instance
    const UInt32 root = m_scene.AddNode( collection.GetIdName(), (Int32) node );
    Float32 offset[ 3 ] = { 0.0f, 0.0f, 0.0f };
    collection.GetFloats( collection.Has( "instance_offset" ) ? "instance_offset" : "dupli_ofs", offset, 3 );
    m_scene.m_nodes[ root ].transform.position = MATH::TFloat32Transform3D::TPositionVector( -offset[ 0 ], -offset[ 1 ], -offset[ 2 ] );
    if ( m_prefabCollections.insert( TKeyMap::value_type( KeyOf( collection ), (Int32) root ) ).second )
    {
        // the first expansion of a collection is its prefab: the collection has no asset path, so the other instances stay expanded in place
        ASSETCONVERTER::CAssetPrefab prefab;
        prefab.name = collection.GetIdName();
        prefab.rootNode = root;
        m_scene.m_prefabs.push_back( prefab );
    }
    CORE::CDataNode* instance = m_scene.m_nodes[ root ].extras.AddChild( "collectionInstance", GUCEF_DATATYPE_OBJECT );
    instance->SetAttribute( "collection", collection.GetIdName() );
    instance->SetAttribute( "object", name );

    CBlendStructView::TViewVector objects;
    TKeyMap seen;
    CollectInstanceObjects( collection, objects, seen, depth );
    TKeyMap members;
    for ( size_t o=0; o<objects.size(); ++o )
        members[ KeyOf( objects[ o ] ) ] = 1;
    TKeyMap created;
    for ( size_t o=0; o<objects.size(); ++o )
        AddInstanceMember( objects[ o ], root, depth + 1, members, created );
}

/*-------------------------------------------------------------------------*/

bool
CBlendSceneBuilder::IsInstanceChild( const CBlendStructView& object )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_instanceFlags )
        return false;
    const CBlendStructView parent = ResolveLinked( object.Deref( "parent" ) );
    if ( !parent.IsValid() || CBlendObjectReader::OBJECTTYPE_MESH != parent.GetInt( "type" ) )
        return false;
    const CBlendInstanceFlags::EKind kind = m_instanceFlags->GetKind( parent.GetInt( "transflag" ) );
    return CBlendInstanceFlags::KIND_VERTICES == kind || CBlendInstanceFlags::KIND_FACES == kind;
}

/*-------------------------------------------------------------------------*/

bool
CBlendSceneBuilder::AddPointInstances( const CBlendStructView& object, UInt32 node, const CBlendStructView& meshData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_instanceFlags )
        return false;
    const Int64 transflag = object.GetInt( "transflag" );
    const CBlendInstanceFlags::EKind kind = m_instanceFlags->GetKind( transflag );
    if ( CBlendInstanceFlags::KIND_VERTICES != kind && CBlendInstanceFlags::KIND_FACES != kind )
        return false;
    const CORE::CString name = object.GetIdName();
    TKeyMap::const_iterator read = m_readMeshes.find( KeyOf( meshData ) );
    if ( read == m_readMeshes.end() || m_slotTopologies[ (size_t) (*read).second ].IsEmpty() )
    {
        m_report.AddSkipped( SourceName, name, "the mesh has no vertices and faces that can be read: its children are not instanced" );
        return false;
    }
    if ( !m_isInstanceTableReported )
    {
        m_isInstanceTableReported = true;
        m_report.AddWarning( SourceName, m_vfsPath, CORE::CString( "the instancing bits of Object.transflag for Blender " ) + m_instanceFlags->GetGenerationName() + " (vertices, faces, rotation, face scale) and the orientation of the instances are taken from the DNA headers of Blender and are not verified by a file" );
    }

    // the children of the object that a render shows
    CBlendPointInstancer::TChildVector children;
    const MATH::TFloat32Matrix4D toParentSpace = GetWorldMatrix( object ).InverseAffine();
    for ( size_t f=0; f<m_files.size(); ++f )
    {
        GUCEF::vector< UInt32 > blocks;
        m_files[ f ]->FindBlocksByCode( "OB", blocks );
        for ( size_t b=0; b<blocks.size(); ++b )
        {
            const CBlendStructView child = CBlendStructView::OfBlock( *m_files[ f ], blocks[ b ] );
            const CBlendStructView parent = ResolveLinked( child.Deref( "parent" ) );
            if ( !parent.IsValid() || KeyOf( parent ) != KeyOf( object ) )
                continue;
            if ( IsHidden( child ) )
            {
                m_report.AddInfo( SourceName, child.GetIdName(), "the child is hidden for renders: it is not instanced at the " + CORE::CString( CBlendInstanceFlags::KIND_VERTICES == kind ? "vertices" : "faces" ) + " of " + name );
                continue;
            }
            const CBlendStructView childData = ResolveLinked( child.Deref( "data" ) );
            if ( CBlendObjectReader::OBJECTTYPE_MESH != child.GetInt( "type" ) || !childData.IsValid() )
            {
                m_report.AddSkipped( SourceName, child.GetIdName(), "only mesh children are instanced at the vertices and faces of " + name + ": this child is left out" );
                continue;
            }
            CBlendInstanceChild instanceChild;
            instanceChild.SetName( child.GetIdName() );
            instanceChild.SetMesh( AddMesh( child, childData, -1 ) );
            instanceChild.SetRelativeMatrix( toParentSpace * GetWorldMatrix( child ) );
            if ( child.Has( "trackflag" ) )
                instanceChild.SetTrackAxis( child.GetInt( "trackflag" ) );
            if ( child.Has( "upflag" ) )
                instanceChild.SetUpAxis( child.GetInt( "upflag" ) );
            children.push_back( instanceChild );
        }
    }
    if ( children.empty() )
    {
        m_report.AddInfo( SourceName, name, "the object instances its children at its vertices or faces and has no child that a render shows" );
        return false;
    }
    Float32 faceScale = 1.0f;
    if ( object.Has( "instance_faces_scale" ) )
        faceScale = (Float32) object.GetFloat( "instance_faces_scale", 1.0 );
    else
    if ( object.Has( "dupfacesca" ) )
        faceScale = (Float32) object.GetFloat( "dupfacesca", 1.0 );
    if ( m_modifiers != GUCEF_NULL && m_modifiers->ChangesMesh( object ) )
        m_report.AddApproximation( SourceName, name, "the modifiers of the object change its mesh: the children are instanced at the vertices and faces of the mesh as it is in the file" );
    CBlendPointInstancer instancer( m_scene, m_report );
    instancer.Build( name, node, kind, transflag, faceScale, *m_instanceFlags, m_slotTopologies[ (size_t) (*read).second ], children );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBlendSceneBuilder::ReportInstancing( const CBlendStructView& object, const CORE::CString& name )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_instanceFlags )
        return;
    const Int64 transflag = object.GetInt( "transflag" );
    const Int64 type = object.GetInt( "type" );
    const CBlendInstanceFlags::EKind kind = m_instanceFlags->GetKind( transflag );
    const Int64 unknown = m_instanceFlags->GetUnknownBits( transflag );
    if ( 0 != unknown )
        m_report.AddWarning( SourceName, name, "Object.transflag has the bits 0x" + CORE::UInt64ToString( (UInt64) unknown ) + " that the table of Blender " + m_instanceFlags->GetGenerationName() + " does not know: instancing may be misread" );
    if ( CBlendInstanceFlags::KIND_FRAMES == kind )
        m_report.AddSkipped( SourceName, name, "the object is copied for every frame (instancing: frames): the copies are not converted" );
    if ( ( CBlendInstanceFlags::KIND_VERTICES == kind || CBlendInstanceFlags::KIND_FACES == kind ) && CBlendObjectReader::OBJECTTYPE_MESH != type )
        m_report.AddSkipped( SourceName, name, "the object instances its children at vertices or faces and is not a mesh: not converted" );
    if ( CBlendInstanceFlags::KIND_COLLECTION == kind && CBlendObjectReader::OBJECTTYPE_EMPTY != type )
        m_report.AddSkipped( SourceName, name, "an object that is not an empty instances a collection: not converted" );
    if ( m_instanceFlags->IsParticleInstancing( transflag ) )
        m_report.AddSkipped( SourceName, name, "the object instances through its particles: particles are simulated at render time and are not stored in a .blend file" );
    CBlendStructView::TViewVector systems;
    if ( object.GetList( "particlesystem", systems ) && !systems.empty() )
        m_report.AddSkipped( SourceName, name, CORE::UInt32ToString( (UInt32) systems.size() ) + " particle system(s): emitted and hair particles and the objects or collections they instance are simulated at render time and are not stored in a .blend file" );
}

/*-------------------------------------------------------------------------*/

void
CBlendSceneBuilder::ReadFacts( const CBlendFile& file, const CBlendStructView& blendScene )
{GUCEF_TRACE;

    const UInt32 version = file.GetVersion();
    m_scene.m_provenance.sourceFormat = "blend";
    m_scene.m_provenance.sourceFormatVersion = CORE::UInt32ToString( version / 100 ) + "." + CORE::UInt32ToString( version % 100 );
    m_scene.m_provenance.sourceEngine = "Blender";
    m_scene.m_normalMapConvention = ASSETCONVERTER::NORMALMAPCONVENTION_OPENGL;

    // 1 Blender unit is "scale_length" metres; an unset scale (0) is 1
    Float64 scaleLength = blendScene.GetFloat( "unit.scale_length", 1.0 );
    const Float64 unitsPerMetre = scaleLength > 0.0 ? 1.0 / scaleLength : 0.0;
    if ( !( unitsPerMetre > 0.0 && unitsPerMetre <= DBL_MAX ) )
    {
        if ( 0.0 != scaleLength )
            m_report.AddWarning( SourceName, m_vfsPath, "the unit scale of the scene is not a usable number: 1 unit is taken as 1 metre" );
        scaleLength = 1.0;
    }
    m_scene.m_coordinateSystem = MATH::CCoordinateSystem( MATH::SIGNEDAXIS_POSITIVE_X, MATH::SIGNEDAXIS_POSITIVE_Z, MATH::SIGNEDAXIS_POSITIVE_Y, 1.0 / scaleLength );

    CORE::CDataNode* facts = m_scene.m_extras.AddChild( "blend", GUCEF_DATATYPE_OBJECT );
    facts->SetAttribute( "version", version );
    facts->SetAttribute( "scene", blendScene.GetIdName() );
    facts->SetAttribute( "unitScaleLength", (Float32) scaleLength );
    if ( !file.GetWrapping().IsNULLOrEmpty() )
        facts->SetAttribute( "wrapping", file.GetWrapping() );
}

/*-------------------------------------------------------------------------*/

bool
CBlendSceneBuilder::Build( void )
{GUCEF_TRACE;

    CBlendFile* file = GUCEF_NEW CBlendFile();
    m_files.push_back( file );
    m_filePaths.push_back( m_vfsPath );
    CORE::CString error;
    if ( !file->Load( m_vfsPath, error ) )
    {
        m_report.AddError( SourceName, m_vfsPath, error );
        return false;
    }

    GUCEF::vector< UInt32 > sceneBlocks;
    file->FindBlocksByCode( "SC", sceneBlocks );
    if ( sceneBlocks.empty() )
    {
        m_report.AddError( SourceName, m_vfsPath, "the file has no scene" );
        return false;
    }
    const CBlendStructView blendScene = CBlendStructView::OfBlock( *file, sceneBlocks.front() );
    if ( !blendScene.IsValid() )
    {
        m_report.AddError( SourceName, m_vfsPath, "the scene of the file cannot be read: its struct is not in the SDNA of the file" );
        return false;
    }
    if ( sceneBlocks.size() > 1 )
        m_report.AddInfo( SourceName, m_vfsPath, "the file has " + CORE::UInt32ToString( (UInt32) sceneBlocks.size() ) + " scenes: the first one, " + blendScene.GetIdName() + ", is read" );

    ReadFacts( *file, blendScene );

    delete m_materials;
    delete m_images;
    delete m_resolver;
    m_resolver = GUCEF_NEW CBlendPathResolver( m_vfsPath, m_context );
    m_images = GUCEF_NEW CBlendImageReader( *m_resolver, m_context, m_scene, m_report );
    m_materials = GUCEF_NEW CBlendMaterialReader( *m_images, m_scene, m_report );

    // the frame rate of the scene: frames per second divided by its base
    const Float64 rate = blendScene.GetFloat( "r.frs_sec", 24.0 );
    const Float64 base = blendScene.GetFloat( "r.frs_sec_base", 1.0 );
    const Float64 fps = base > 0.0 ? rate / base : rate;
    m_frameRate = fps > 0.0 && fps < 1.0e6 ? (Float32) fps : 24.0f;
    delete m_actions;
    delete m_armatures;
    m_armatures = GUCEF_NEW CBlendArmatureReader( m_scene, m_report );
    m_actions = GUCEF_NEW CBlendActionReader( m_scene, m_report, *m_armatures, m_frameRate );
    delete m_modifiers;
    delete m_lightsCameras;
    delete m_instanceFlags;
    m_instanceFlags = GUCEF_NEW CBlendInstanceFlags( file->GetVersion() );
    m_modifiers = GUCEF_NEW CBlendModifierStack( m_report );
    m_lightsCameras = GUCEF_NEW CBlendLightCameraReader( m_scene, m_report, CBlendLightCameraReader::GetAspect( blendScene ) );
    ReadSettings();

    CBlendStructView::TViewVector objects;
    CollectObjects( blendScene, objects );
    m_sceneObjects = objects;
    FindBoneShapes( m_boneShapes );

    UInt32 hidden = 0;
    for ( size_t o=0; o<objects.size(); ++o )
    {
        if ( m_boneShapes.find( KeyOf( objects[ o ] ) ) != m_boneShapes.end() || IsHidden( objects[ o ] ) || IsInstanceChild( objects[ o ] ) )
        {
            ++hidden;
            continue;
        }
        AddObject( objects[ o ], true );
    }
    // an object that an exported object has as its parent is a node only: when it was exported on its own, its content has to be there too
    for ( size_t o=0; o<objects.size(); ++o )
    {
        const TKeyMap::const_iterator node = m_nodes.find( KeyOf( objects[ o ] ) );
        if ( node != m_nodes.end() && m_boneShapes.find( KeyOf( objects[ o ] ) ) == m_boneShapes.end() && !IsHidden( objects[ o ] ) && !IsInstanceChild( objects[ o ] ) )
        {
            const Int32 index = (*node).second;
            if ( m_scene.m_nodes[ index ].mesh < 0 && CBlendObjectReader::OBJECTTYPE_MESH == objects[ o ].GetInt( "type" ) )
            {
                const CBlendStructView meshData = ResolveLinked( objects[ o ].Deref( "data" ) );
                if ( meshData.IsValid() )
                    AssignMesh( objects[ o ], (UInt32) index, meshData );
                ReportContent( objects[ o ], objects[ o ].GetIdName() );
            }
        }
    }

    AddPendingSkins();
    const UInt32 clips = m_actions->Read( m_files );

    // the generation of the file: the layout of the data that the version of Blender wrote
    const UInt32 version = m_files.front()->GetVersion();
    const char* generation = version < 280 ? "up to 2.7x" : ( version < 300 ? "2.8x and 2.9x" : ( version < 400 ? "3.x" : ( version < 500 ? "4.x" : "5.x and later" ) ) );
    m_report.AddInfo( SourceName, m_vfsPath, "Blender " + m_scene.m_provenance.sourceFormatVersion + " (generation " + generation + "): read " + CORE::UInt32ToString( (UInt32) m_scene.m_nodes.size() ) + " nodes, " +
                      CORE::UInt32ToString( (UInt32) m_scene.m_meshes.size() ) + " meshes, " + CORE::UInt32ToString( (UInt32) m_scene.m_materials.size() ) + " materials, " +
                      CORE::UInt32ToString( (UInt32) m_scene.m_textures.size() ) + " textures, " + CORE::UInt32ToString( (UInt32) m_scene.m_skins.size() ) + " skins, " +
                      CORE::UInt32ToString( (UInt32) m_scene.m_lights.size() ) + " lights, " + CORE::UInt32ToString( (UInt32) m_scene.m_cameras.size() ) + " cameras, " +
                      CORE::UInt32ToString( clips ) + " animation clips; " + CORE::UInt32ToString( m_unevaluatedModifiers ) + " modifier(s) not evaluated; " +
                      CORE::UInt32ToString( hidden ) + " object(s) are not exported (hidden, excluded or bone shapes)" );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
